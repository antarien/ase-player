/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_gear_syn_sys.cpp
 * @brief       PlayerCtlgGearSynSystem - copies the gears, the gait scale and the combat speed factors onto the manager
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @parity      server_only
 * @schedule    Ingestion
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [PlayerCtlgJdgSystem laid the rows, PlayerCtlgIdxSystem filed them under their places]
 *          │
 *          ▼
 *   ┌───────────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtlgGearSynSystem                         │
 *   │                                                               │
 *   │  READS:  PlayerCtlgIdxResourceManager (ctx), the rows of      │
 *   │          movement_gears, gait_scale, combat_restriction       │
 *   │  WRITES: PlayerInpCtlgGearComponent, PlayerInpCtlgGait-       │
 *   │          Component, PlayerInpCtlgScalComponent on every       │
 *   │          manager row                                          │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerCtrlMovSystem, PlayerStaGaitSystem, PlayerSimStndSystem, PlayerCtrlTurnSystem, PlayerCtrlInpSystem,
 *   PlayerLifeRoamIniSystem
 *
 * HUB Pattern (ARCH_ASE_HUB_HS)
 *
 * READS (from Hub):  (none; the source is the catalog index)
 * WRITES (to Hub):   (none)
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
#include <ase/player/systems/sync/player_ctlg_gear_syn_sys.hpp>
// Components from same module
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_gear_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_gait_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_scal_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_band_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
// The catalog index (Flyweight in ctx), owned by PlayerCtlgIdxSystem
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// ase-types (Layer 0) for InvalidEntityId
#include <ase/types/types.hpp>
// Logging
#include <ase/log/log.hpp>

#include <entt/core/hashed_string.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (catalog places)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

/** The row entity of a catalog place, or the invalid entity when the index is missing or no row stands there. */
ecs::Entity place(const PlayerCtlgIdxResourceManager* index, uint32_t table, uint32_t key) {
    return static_cast<ecs::Entity>(index != nullptr ? index->get_row(table, key) : ase::types::InvalidEntityId);
}

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgGearSynSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgGearSynSystem] Started");
}

void PlayerCtlgGearSynSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: Find the rows by their places, one lookup per named key.
     */
    auto managers = registry.view<PlayerMgrTag>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    const ecs::Entity walk_at = place(index, "movement_gears"_hs, "walk_mps"_hs);
    const ecs::Entity run_at = place(index, "movement_gears"_hs, "run_mps"_hs);
    const ecs::Entity rush_at = place(index, "movement_gears"_hs, "rush_mps"_hs);
    const ecs::Entity turn_at = place(index, "movement_gears"_hs, "turn_rate"_hs);
    const ecs::Entity eps_at = place(index, "movement_gears"_hs, "vel_epsilon"_hs);
    const ecs::Entity stand_pt_at = place(index, "gait_scale"_hs, "stand"_hs);
    const ecs::Entity walk_pt_at = place(index, "gait_scale"_hs, "walk"_hs);
    const ecs::Entity run_pt_at = place(index, "gait_scale"_hs, "run"_hs);
    const ecs::Entity rush_pt_at = place(index, "gait_scale"_hs, "rush"_hs);
    const ecs::Entity full_at = place(index, "combat_restriction"_hs, "scale_full"_hs);
    const ecs::Entity held_at = place(index, "combat_restriction"_hs, "scale_held"_hs);
    const auto* walk = registry.valid(walk_at) ? registry.try_get<PlayerDatNumComponent>(walk_at) : nullptr;
    const auto* run = registry.valid(run_at) ? registry.try_get<PlayerDatNumComponent>(run_at) : nullptr;
    const auto* rush = registry.valid(rush_at) ? registry.try_get<PlayerDatNumComponent>(rush_at) : nullptr;
    const auto* turn = registry.valid(turn_at) ? registry.try_get<PlayerDatNumComponent>(turn_at) : nullptr;
    const auto* eps = registry.valid(eps_at) ? registry.try_get<PlayerDatNumComponent>(eps_at) : nullptr;
    const auto* stand_pt = registry.valid(stand_pt_at) ? registry.try_get<PlayerDatNumComponent>(stand_pt_at) : nullptr;
    const auto* walk_pt = registry.valid(walk_pt_at) ? registry.try_get<PlayerDatNumComponent>(walk_pt_at) : nullptr;
    const auto* run_pt = registry.valid(run_pt_at) ? registry.try_get<PlayerDatNumComponent>(run_pt_at) : nullptr;
    const auto* rush_pt = registry.valid(rush_pt_at) ? registry.try_get<PlayerDatNumComponent>(rush_pt_at) : nullptr;
    const auto* full = registry.valid(full_at) ? registry.try_get<PlayerDatNumComponent>(full_at) : nullptr;
    const auto* held = registry.valid(held_at) ? registry.try_get<PlayerDatNumComponent>(held_at) : nullptr;

    const bool gear_rows = walk != nullptr && run != nullptr && rush != nullptr && turn != nullptr && eps != nullptr;
    const bool gait_rows = stand_pt != nullptr && walk_pt != nullptr && run_pt != nullptr && rush_pt != nullptr;
    const bool scal_rows = full != nullptr && held != nullptr;
    const ecs::Entity stand_at = place(index, "movement_gears"_hs, "min_speed"_hs);
    const ecs::Entity share_at = place(index, "gait_scale"_hs, "gear_midpoint"_hs);
    const auto* stand_max = registry.valid(stand_at) ? registry.try_get<PlayerDatNumComponent>(stand_at) : nullptr;
    const auto* walk_share = registry.valid(share_at) ? registry.try_get<PlayerDatNumComponent>(share_at) : nullptr;
    const bool band_rows = stand_max != nullptr && walk_share != nullptr;

    /**
     * STEP 2: Lay the numbers on every manager row, each component only with all of its rows; a component with a
     * missing row leaves the manager, and the miss is said once by its table.
     */
    uint32_t taken = 0u;
    for (auto entity : managers) {
        if (gear_rows) {
            auto& gear = registry.get_or_emplace<PlayerInpCtlgGearComponent>(entity);
            gear.walk_mps = walk->value;
            gear.run_mps = run->value;
            gear.rush_mps = rush->value;
            gear.turn_rate = turn->value;
            gear.vel_epsilon = eps->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgGearComponent>(entity));
        }
        if (gait_rows) {
            auto& gait = registry.get_or_emplace<PlayerInpCtlgGaitComponent>(entity);
            gait.stand = stand_pt->value;
            gait.walk = walk_pt->value;
            gait.run = run_pt->value;
            gait.rush = rush_pt->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgGaitComponent>(entity));
        }
        if (scal_rows) {
            auto& scal = registry.get_or_emplace<PlayerInpCtlgScalComponent>(entity);
            scal.scale_full = full->value;
            scal.scale_held = held->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgScalComponent>(entity));
        }
        if (band_rows) {
            auto& band = registry.get_or_emplace<PlayerInpCtlgBandComponent>(entity);
            band.stand_max = stand_max->value;
            band.walk_share = walk_share->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgBandComponent>(entity));
        }
    }
    if (taken > 0u) {
        const char* missing = !gear_rows ? "movement_gears" : !gait_rows ? "gait_scale" : "combat_restriction";
        log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgGearSynSystem", missing);
    }
}

void PlayerCtlgGearSynSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgGearSynSystem] Stopped");
}

}  // namespace ase::player
