/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_sync_inp_sys.cpp
 * @brief       PlayerSyncInpSystem - Sync Hub input values to Input Component
 * @description SYN PATTERN: Reads Hub values and writes to PlayerInpExtComponent.
 *              Calculation systems read from PlayerInpExtComponent (no Hub access).
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @schedule    Integration
 * @usecase     usecase:101554 - receive player input
 * @actor       Player Input Warden (PLAYINPWAR)
 * @created     2026-01-22
 * @modified    2026-12-10
 * @version     00.01.43.00095 [refine]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (CAUSA_PLR_SYNC_INP: Player Input Synchronization)
 *
 *   [Hub Values from ase-input]
 *          │
 *          │ external input data
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerSyncInpSystem           │
 *   │  (SERVER-ONLY - Hub access)                 │
 *   │                                             │
 *   │  READS (from Hub):                          │
 *   │    → "PLR_INP_FWD"_hs (forward input)       │
 *   │    → "PLR_INP_STR"_hs (strafe input)        │
 *   │    → "PLR_INP_SPRINT"_hs (sprint level)     │
 *   │    → "PLR_INP_RUSH"_hs (rush level)         │
 *   │    → "PLR_INP_JUMP"_hs (jump flag)          │
 *   │    → "PLR_CAM_YAW"_hs (camera yaw)          │
 *   │    → "PLR_CAM_ORB"_hs (orbit mode)          │
 *   │                                             │
 *   │  WRITES (to Components):                    │
 *   │    → PlayerInpExtComponent (input axes)     │
 *   │    → PlayerInpCamComponent (camera values)  │
 *   └─────────────────────────────────────────────┘
 *          │
 *          │ input data in Component
 *          ▼
 *   PlayerCtrlInputCalcSystem (SHARED - no Hub!)
 *
 * HUB Pattern (MIG_ASE_HUB_API O(1))
 *
 * READS (from Hub - ALL input values):
 *   "PLR_INP_FWD"_hs    → PlayerInpExtComponent.inp_fwd
 *   "PLR_INP_STR"_hs    → PlayerInpExtComponent.inp_str
 *   "PLR_INP_SPRINT"_hs → PlayerInpExtComponent.inp_sprint
 *   "PLR_INP_RUSH"_hs   → PlayerInpExtComponent.inp_rush
 *   "PLR_INP_JUMP"_hs   → PlayerInpExtComponent.inp_jump
 *   "PLR_CAM_YAW"_hs    → PlayerInpCamComponent.cam_yaw
 *   "PLR_CAM_ORB"_hs    → PlayerInpCamComponent.cam_orb
 *   "HUB_CONST_SHARE_MIN"_hs, "HUB_CONST_SHARE_MAX"_hs (GLOBAL) → the span of the sprint level
 *
 * WRITES (to Components only - no Hub writes):
 *   (none)
 *
 * THE SPRINT IS A LEVEL (register B0943). PLR_INP_SPRINT carries the share of the way from walk to run,
 * and PlayerCtrlMovSystem lays the pace along it without a step. A share has the star's span,
 * HUB_CONST_SHARE_MIN to HUB_CONST_SHARE_MAX, the same PlayerCmbSynSystem judges slow and frost by: a level
 * outside it is reported and taken as the walk, so no writer can ask a pace past the run. Without the span
 * no level can be judged, and every figure walks while the error stands.
 *
 * THE RUSH IS A LEVEL OF ITS OWN ABOVE THE SPRINT (PLAN_ASE_VIVARIUM_LANDSCAPE step 3: rush 6 to 7 m/s as a
 * gait of its own). PLR_INP_RUSH carries the share of the way from run to rush and is judged by the same
 * span; outside it, it is reported and taken as no rush, so the figure runs at most.
 *
 * ABSENCE IS NO ERROR HERE, IT IS THE NORMAL CASE.
 *
 * A hub value nobody has written yet comes back as a not-found mark. For the input that simply
 * means: this figure does not move in this tick - so a rest position takes the place of the value
 * and NO error is reported. The test runs through types::is_not_found
 * (foundation/ase-types/include/ase/types/types.hpp:65) instead of a comparison by hand: the
 * not-found mark is a range (v <= FloatNotFound), not a single value, and an equality test on
 * floating point would let a not-found mark that lies just beside it through as a valid input -
 * the figure would charge off with the sentinel at its back instead of standing still.
 *
 * ECS SYSTEM IMPLEMENTATION COMPLIANCE
 *
 * [ ] Layer dependencies checked (only depend on lower layers)
 * [ ] Existing functions checked (ase-math, ase-utils, ase-containers)
 * [ ] Abbreviations defined in types.hpp or documentation
 * [ ] types.hpp created with all constants and enums
 * [ ] STATELESS? No member variables?
 * [ ] Views created on demand, not stored?
 * [ ] NO direct calls to other systems?
 * [ ] Communication only via Components?
 * [ ] Helpers in anonymous namespace (NOT static!)?
 * [ ] Math functions from ase-math (Layer 0)?
 * [ ] NO file-level static/constexpr?
 * [ ] Registered in Module with correct Schedule?
 * [ ] Filename matches convention?
 * [ ] Class name derived correctly from filename?
 * [ ] Using Deferred Deletion Pattern? (Tag + Batch Destroy)
 * [ ] NO destroy() on other entities during iteration?
 * [ ] Cleanup System in Schedule::Conclusion?
 * [ ] NO local arrays/vectors for collection?
 * [ ] 1 File = 1 System?
 * [ ] Folder structure matches convention?
 * [ ] components/, systems/, src/ have IDENTICAL subfolder structure?
 * [ ] Layer dependencies respected (no upward dependencies)?
 * [ ] NO inline nlohmann::json + .dump() in broadcast systems?
 * [ ] Serializer functions in anonymous namespace?
 * [ ] *NetBctReqSystem + *NetBctSndSystem pattern?
 * [ ] Math functions from ase-math? (lerp, clamp, noise)
 * [ ] Containers from ase-containers? (RingBuffer)
 * [ ] Types from ase-types? (Result, Option)
 * [ ] Utils from ase-utils? (UUID, hash)
 * [ ] No duplicate functionality across modules?
 * [ ] ONLY primitive types: int, float, uint32_t, bool, etc.
 * [ ] ONLY ase-math for math (NO std::min, std::max, std::clamp!)
 * [ ] ONLY ase-containers for containers (NO std::vector, std::map, std::unordered_map!)
 * [ ] ONLY ase-types for Result/Option (NO std::optional, std::expected!)
 * [ ] std:: FORBIDDEN except: <cstdint>, <cmath> basics, <cassert>
 * [ ] CAUSAL CHAIN documented (Input → Processing → Output)
 * [ ] HUB Pattern documented (READS/WRITES)
 * [ ] hub::get() for reads
 * [ ] hub::set() for writes
 * [ ] Method order: on_start → tick → on_stop
 * [ ] ALL THREE METHODS implemented
 * [ ] on_start/on_stop: log::debug with system name
 * [ ] log::warn() if value EXISTS but invalid (e.g., health < 0, temp > 1000)
 * [ ] log::error() for EVERY NOT_FOUND check (see ase-log/log.hpp ERR::CAT::*)
 * [ ] Unused params: (void)dt; or commented parameter name
 * [ ] NO switch/case statements? (use Tag-filtered Views (separate View per type)!)
 * [ ] NO if-else chains for type dispatch? (use separate Systems per type!)
 * [ ] NO instanceof/dynamic_cast checks? (use Tags for entity classification!)
 * [ ] NO factory patterns with type enums? (use Component composition!)
 * [ ] NO inheritance hierarchies? (use Component composition!)
 * [ ] NO virtual dispatch for game logic? (only ecs::System base class allowed!)
 * [ ] NO singleton patterns? (use Manager Tags on entities!)
 * [ ] NO state machines with switch? (use Tag-based state + separate Systems!)
 * [ ] ALL behavior driven by Component DATA, not hardcoded logic?
 * [ ] NO hardcoded entity types? (types defined by Component composition!)
 * [ ] NO hardcoded processing order? (order via Schedule + run_after!)
 * [ ] NO hardcoded value ranges? (ranges in types.hpp constants!)
 * [ ] NO hardcoded special cases? (special cases = Tags + dedicated Systems!)
 * [ ] Formulas use Component fields, not magic numbers?
 * [ ] New behavior = new Component + new System, NOT if-else in existing code?
 * [ ] NO `find_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO `check_*()`/`has_*()`/`is_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO `get_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO struct in namespace {}? (use Component)
 * [ ] NO collect-then-process? (use single-pass)
 * [ ] NO View/Query in Helper? (only pure math)
 * [ ] NO `bool has_*` for type categories in Components? (use Tags!)
 * [ ] NO `bool is_*` for type categories in Components? (use Tags!)
 * [ ] NO `uint8_t *_type` field with if-chain dispatch? (use Tag-filtered Views!)
 * [ ] Type determined by Tag composition, not boolean field?
 * [ ] N-item support via Entity-per-Item + Tags, not type booleans?
 * [ ] Tag-filtered Views per type, not if-chain in single loop?
 * [ ] NO Entity-per-Character pattern when loading strings?
 * [ ] String loading uses char[N] fixed arrays or Pointer Pattern?
 * [ ] String hashing via entt::hashed_string for lookup keys?
 * [ ] String data stored as single attribute, not per-character entities?
 * [ ] NO std::shared_ptr in Components? (use Flyweight Pattern!)
 * [ ] NO void* in Components? (use Flyweight Pattern!)
 * [ ] NO static std::unordered_map for resource storage? (use ResourceManager via ctx!)
 * [ ] External resources (shared_ptr, handles) accessed via registry.ctx().get<ResourceManager&>()?
 * [ ] ResourceManager registered in on_start() via registry.ctx().emplace<ResourceManager&>()?
 * [ ] Components store ONLY uint32_t IDs referencing external resources?
 */

// INCLUDES - ONLY THESE ARE ALLOWED!
// FORBIDDEN: <vector>, <map>, <unordered_map>, <optional>, <algorithm>
// ALLOWED:   <cstdint>, <cmath>, <cassert>, ase-* headers

// Own header FIRST
#include <ase/player/systems/sync/player_sync_inp_sys.hpp>
// Components from same module
#include <ase/player/components/input/player_inp_ext_comp.hpp>
#include <ase/player/components/input/player_inp_cam_comp.hpp>
#include <ase/player/components/state/player_sta_pos_comp.hpp>
#include <ase/player/components/state/player_sta_yaw_comp.hpp>
// types.hpp for constants
#include <ase/player/types.hpp>
// Foundation types for the NOT_FOUND predicate (SSOT)
#include <ase/types/types.hpp>
// Hub for HUB Pattern (SERVER-ONLY sync system)
#include <ase/hub/api.hpp>
// Logging
#include <ase/log/log.hpp>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (Hub)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * IMPORTANT: Use anonymous namespace, NOT static keyword!
 *   namespace { void helper() {...} }   // CORRECT
 *   static void helper() {...}          // WRONG!
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

// No helper functions needed - all logic inlined in tick()

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerSyncInpSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSyncInpSystem] Started");
}

void PlayerSyncInpSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 0: The span of the sprint level is the star's share range on GLOBAL. Missing, the level of every
     * figure is taken as the walk and the error names the constant; the other inputs flow on.
     */
    const float share_min = hub::get(registry, hub::GLOBAL, "HUB_CONST_SHARE_MIN"_hs);
    if (types::is_not_found(share_min)) {
        log::error(log::ERR::CAT::HUB_GLOBAL_MISSING, "PlayerSyncInpSystem", "HUB_CONST_SHARE_MIN");
    }
    const float share_max = hub::get(registry, hub::GLOBAL, "HUB_CONST_SHARE_MAX"_hs);
    if (types::is_not_found(share_max)) {
        log::error(log::ERR::CAT::HUB_GLOBAL_MISSING, "PlayerSyncInpSystem", "HUB_CONST_SHARE_MAX");
    }
    const bool span_found = !types::is_not_found(share_min) && !types::is_not_found(share_max);

    /**
     * STEP 1: Process each player entity with position (all players)
     * Sync Hub input values to PlayerInpExtComponent
     */
    auto view = registry.view<PlayerStaPosComponent, PlayerStaYawComponent>();

    for (auto [entity, pos, yaw] : view.each()) {
        // Selection only: a placed figure is one that receives input.
        (void)pos;
        uint32_t owner = static_cast<uint32_t>(entity);

        /**
         * STEP 2: Read all input values from Hub (HUB Pattern - READS)
         * A missing value means the figure asks for nothing this tick, so it rests.
         */
        float inp_fwd = hub::get(registry, owner, "PLR_INP_FWD"_hs);
        if (types::is_not_found(inp_fwd)) {
            inp_fwd = 0.0f;
        }

        float inp_str = hub::get(registry, owner, "PLR_INP_STR"_hs);
        if (types::is_not_found(inp_str)) {
            inp_str = 0.0f;
        }

        float inp_sprint = hub::get(registry, owner, "PLR_INP_SPRINT"_hs);
        if (types::is_not_found(inp_sprint)) {
            inp_sprint = 0.0f;
        }
        // The sprint level counts only inside the star's share span; outside it is reported and walks.
        const bool sprint_in_span = span_found && types::is_in_rng_f(inp_sprint, share_min, share_max);
        if (span_found && !sprint_in_span) {
            log::warn(log::WRN::CAT::VALUE_OUT_OF_RANGE, "PlayerSyncInpSystem", owner, "PLR_INP_SPRINT",
                      inp_sprint, share_min, share_max);
        }
        inp_sprint = sprint_in_span ? inp_sprint : 0.0f;

        float inp_rush = hub::get(registry, owner, "PLR_INP_RUSH"_hs);
        if (types::is_not_found(inp_rush)) {
            inp_rush = 0.0f;
        }
        // The rush level counts only inside the same share span; outside it is reported and the figure runs at most.
        const bool rush_in_span = span_found && types::is_in_rng_f(inp_rush, share_min, share_max);
        if (span_found && !rush_in_span) {
            log::warn(log::WRN::CAT::VALUE_OUT_OF_RANGE, "PlayerSyncInpSystem", owner, "PLR_INP_RUSH",
                      inp_rush, share_min, share_max);
        }
        inp_rush = rush_in_span ? inp_rush : 0.0f;

        float inp_jump = hub::get(registry, owner, "PLR_INP_JUMP"_hs);
        if (types::is_not_found(inp_jump)) {
            inp_jump = 0.0f;
        }

        /**
         * Without a camera value the figure keeps looking where it already looked - a missing
         * value must never snap the view to zero.
         */
        float cam_yaw = hub::get(registry, owner, "PLR_CAM_YAW"_hs);
        if (types::is_not_found(cam_yaw)) {
            cam_yaw = yaw.yaw;
        }

        float cam_orb = hub::get(registry, owner, "PLR_CAM_ORB"_hs);
        if (types::is_not_found(cam_orb)) {
            cam_orb = 0.0f;
        }

        /**
         * STEP 3: Write the two bridge components (bridge to calc systems).
         *
         * The split follows the CONSUMPTION, not the field order: the four input axes share
         * their readers, the two camera values share theirs. Both are written here, in the same
         * pass, from the same hub reads. The ground under the figure is not read here: ase-physics
         * stands the walking body on it and answers with HUB_PHYS_STAND.
         */
        auto& inp = registry.get_or_emplace<PlayerInpExtComponent>(entity);
        inp.inp_fwd = inp_fwd;
        inp.inp_str = inp_str;
        inp.inp_sprint = inp_sprint;
        inp.inp_rush = inp_rush;
        inp.inp_jump = inp_jump;

        auto& cam = registry.get_or_emplace<PlayerInpCamComponent>(entity);
        cam.cam_yaw = cam_yaw;
        cam.cam_orb = cam_orb;
    }
}

void PlayerSyncInpSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSyncInpSystem] Stopped");
}

}  // namespace ase::player
