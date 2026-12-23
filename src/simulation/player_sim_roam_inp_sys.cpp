/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_sim_roam_inp_sys.cpp
 * @brief       PlayerSimRoamInpSystem - settles the input reading of every backend-driven walker from its phase and gear
 * @description SYN PATTERN, calc half of the walker input: gives each walker its forward magnitude and its sprint
 *              reading from the phase tags, the gear tag and the catalog rows roam_journey.input_still and
 *              input_engaged, and lays them on PlayerBufRoamComponent. No Hub access.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    process/simulation
 * @parity      server_only
 * @schedule    Dynamics
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (phase and gear → walker input)
 *
 *   [PlayerSimWandSystem and PlayerSimRestSystem decided the phase, the course and the gear of this pass]
 *   [PlayerInpCtlgKeyComponent on the manager — PlayerCtlgRoamSynSystem, catalog table roam_journey]
 *          │
 *          ▼
 *   ┌──────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerSimRoamInpSystem                     │
 *   │                                                          │
 *   │  READS:                                                  │
 *   │    → PlayerStaRoamComponent (forward)                    │
 *   │    → PlayerRoamWandTag / PlayerRoamRestTag (the phase)   │
 *   │    → PlayerRoamRunTag (the gear)                         │
 *   │    → still, engaged (manager)                            │
 *   │                                                          │
 *   │  WRITES:                                                 │
 *   │    → PlayerBufRoamComponent (forward, sprint)            │
 *   └──────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerHubRoamSystem writes PLR_INP_FWD and PLR_INP_SPRINT under the walker
 *
 * WHY EVERY BRANCH HERE IS A VIEW: the two phases and the two gears stand as tags; four tag-filtered views state the
 * readings without a single comparison. A walker always carries one phase tag (PlayerLifeRoamIniSystem lays the rest,
 * the phase systems swap them), so both fields of its buffer are set in every pass.
 *
 * WITHOUT THE CATALOG ROWS NO READING IS SETTLED: the sync that lays them reports the miss, and the buffers of the
 * last pass stand.
 *
 * HUB Pattern (MIG_ASE_HUB_API O(1)):
 *
 * READS (from Hub): none
 * WRITES (to Hub): none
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
// FORBIDDEN: <vector>, <map>, <unordered_map>, <optional>, <algorithm>, <chrono>
// ALLOWED:   <cstdint>, <cmath>, <cassert>, ase-* headers

// Own header FIRST
#include <ase/player/systems/simulation/player_sim_roam_inp_sys.hpp>
// Components from same module ONLY
#include <ase/player/components/buffer/player_buf_roam_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_key_comp.hpp>
#include <ase/player/components/state/player_sta_roam_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/components/tag/player_roam_rest_tag.hpp>
#include <ase/player/components/tag/player_roam_run_tag.hpp>
#include <ase/player/components/tag/player_roam_wand_tag.hpp>
// Logging
#include <ase/log/log.hpp>
// Hashed strings for the literal namespace every system file carries
#include <entt/core/hashed_string.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (Hub)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

// No helper functions: every reading is one tag-filtered view.

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerSimRoamInpSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSimRoamInpSystem] Started");
}

void PlayerSimRoamInpSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    /* The readings of a still and an engaged key are the catalog rows roam_journey.input_still and input_engaged on
       the manager (PlayerCtlgRoamSynSystem); without them no walker reading is settled in this pass. */
    auto managers = registry.view<PlayerMgrTag, PlayerInpCtlgKeyComponent>();
    if (managers.begin() == managers.end()) {
        return;
    }
    const auto& key = managers.get<PlayerInpCtlgKeyComponent>(*managers.begin());

    /**
     * MAGNITUDE - the errand's own while a leg is walked, the still reading while it rests.
     */
    for (auto [entity, roam] : registry.view<PlayerStaRoamComponent, PlayerRoamWandTag>().each()) {
        registry.get_or_emplace<PlayerBufRoamComponent>(entity).forward = roam.forward;
    }
    for (auto [entity, roam] : registry.view<PlayerStaRoamComponent, PlayerRoamRestTag>().each()) {
        (void)roam;
        registry.get_or_emplace<PlayerBufRoamComponent>(entity).forward = key.still;
    }

    /**
     * GEAR - the engaged reading in the running gear, the still reading in the walking gear. The excluding view is
     * what keeps the walking gear from needing a tag of its own.
     */
    for (auto [entity, roam] : registry.view<PlayerStaRoamComponent, PlayerRoamRunTag>().each()) {
        (void)roam;
        registry.get_or_emplace<PlayerBufRoamComponent>(entity).sprint = key.engaged;
    }
    for (auto [entity, roam] :
         registry.view<PlayerStaRoamComponent>(entt::exclude<PlayerRoamRunTag>).each()) {
        (void)roam;
        registry.get_or_emplace<PlayerBufRoamComponent>(entity).sprint = key.still;
    }
}

void PlayerSimRoamInpSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSimRoamInpSystem] Stopped");
}

}  // namespace ase::player
