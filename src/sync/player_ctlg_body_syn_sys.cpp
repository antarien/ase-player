/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_body_syn_sys.cpp
 * @brief       PlayerCtlgBodySynSystem - copies the body, area and state rows of the catalog onto the manager row
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @parity      server_only
 * @schedule    Ingestion
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-26
 * @version     00.00.01.00003 [feat]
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
 *   │  THIS SYSTEM: PlayerCtlgBodySynSystem                         │
 *   │                                                               │
 *   │  READS:  PlayerCtlgIdxResourceManager (ctx), the rows of      │
 *   │          figure_body, area_and_water, state_values,           │
 *   │          movement_gears.jump_impulse, wire_names.figure_make  │
 *   │  WRITES: PlayerInpCtlgBodyComponent, PlayerInpCtlgArea-       │
 *   │          Component, PlayerInpCtlgStsComponent, PlayerInp-     │
 *   │          CtlgSwimComponent on every manager row               │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerHubWalkSystem (body, jump), PlayerSimBndySystem and PlayerSimWalkSystem (area), PlayerHubWatrSyncSystem
 *   (depth range), PlayerStaStsSystem, PlayerLifeSpwnSystem, PlayerLogObsvSystem (state numbers, dry depth)
 *
 * THROUGH THE LANE JOURNAL (register P2023, ARCH_ASE_SCHEDULE 6.1a). An input that stands is written in place; one that
 * is new or leaves is laid or taken through the lane journal and lands at the end of the level. get_or_emplace and
 * remove on the registry inside the level were a structural write beside the lanes, and the adapter run 1798315709
 * named this system with 13618 us in one late step of AC-AVT-ADP-GODOT-0004.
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
#include <ase/player/systems/sync/player_ctlg_body_syn_sys.hpp>
// Components from same module
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_body_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_area_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_sts_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_swim_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
// The catalog index (Flyweight in ctx), owned by PlayerCtlgIdxSystem
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// ase-types (Layer 0) for InvalidEntityId
#include <ase/types/types.hpp>
// a catalogue input is laid or taken through the lane journal of the level (register P2023, ARCH_ASE_SCHEDULE 6.1a)
#include <ase/ecs/journal.hpp>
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

void PlayerCtlgBodySynSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgBodySynSystem] Started");
}

void PlayerCtlgBodySynSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: Find the rows by their places, one lookup per named key.
     */
    auto managers = registry.view<PlayerMgrTag>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    const ecs::Entity mass_at = place(index, "figure_body"_hs, "mass_kg"_hs);
    const ecs::Entity fall_at = place(index, "figure_body"_hs, "fall_mps"_hs);
    const ecs::Entity rough_at = place(index, "figure_body"_hs, "rough_m"_hs);
    const ecs::Entity make_at = place(index, "wire_names"_hs, "figure_make"_hs);
    const ecs::Entity jump_at = place(index, "movement_gears"_hs, "jump_impulse"_hs);
    const ecs::Entity edge_at = place(index, "area_and_water"_hs, "area_edge_m"_hs);
    const ecs::Entity rim_at = place(index, "area_and_water"_hs, "area_rim_m"_hs);
    const ecs::Entity reach_at = place(index, "area_and_water"_hs, "frame_reach_chunks"_hs);
    const ecs::Entity depth_min_at = place(index, "area_and_water"_hs, "water_depth_min"_hs);
    const ecs::Entity depth_max_at = place(index, "area_and_water"_hs, "water_depth_max"_hs);
    const ecs::Entity dry_at = place(index, "area_and_water"_hs, "water_dry"_hs);
    const ecs::Entity ground_at = place(index, "state_values"_hs, "ground"_hs);
    const ecs::Entity jumping_at = place(index, "state_values"_hs, "jumping"_hs);
    const ecs::Entity falling_at = place(index, "state_values"_hs, "falling"_hs);
    const ecs::Entity swimming_at = place(index, "state_values"_hs, "swimming"_hs);
    const ecs::Entity eye_at = place(index, "movement_gears"_hs, "eye_height"_hs);
    const auto* mass = registry.valid(mass_at) ? registry.try_get<PlayerDatNumComponent>(mass_at) : nullptr;
    const auto* fall = registry.valid(fall_at) ? registry.try_get<PlayerDatNumComponent>(fall_at) : nullptr;
    const auto* rough = registry.valid(rough_at) ? registry.try_get<PlayerDatNumComponent>(rough_at) : nullptr;
    const auto* make = registry.valid(make_at) ? registry.try_get<PlayerDatTxtComponent>(make_at) : nullptr;
    const auto* jump = registry.valid(jump_at) ? registry.try_get<PlayerDatNumComponent>(jump_at) : nullptr;
    const auto* edge = registry.valid(edge_at) ? registry.try_get<PlayerDatNumComponent>(edge_at) : nullptr;
    const auto* rim = registry.valid(rim_at) ? registry.try_get<PlayerDatNumComponent>(rim_at) : nullptr;
    const auto* reach = registry.valid(reach_at) ? registry.try_get<PlayerDatNumComponent>(reach_at) : nullptr;
    const auto* depth_min =
        registry.valid(depth_min_at) ? registry.try_get<PlayerDatNumComponent>(depth_min_at) : nullptr;
    const auto* depth_max =
        registry.valid(depth_max_at) ? registry.try_get<PlayerDatNumComponent>(depth_max_at) : nullptr;
    const auto* dry = registry.valid(dry_at) ? registry.try_get<PlayerDatNumComponent>(dry_at) : nullptr;
    const auto* ground = registry.valid(ground_at) ? registry.try_get<PlayerDatNumComponent>(ground_at) : nullptr;
    const auto* jumping = registry.valid(jumping_at) ? registry.try_get<PlayerDatNumComponent>(jumping_at) : nullptr;
    const auto* falling = registry.valid(falling_at) ? registry.try_get<PlayerDatNumComponent>(falling_at) : nullptr;
    const auto* swimming =
        registry.valid(swimming_at) ? registry.try_get<PlayerDatNumComponent>(swimming_at) : nullptr;
    const auto* eye = registry.valid(eye_at) ? registry.try_get<PlayerDatNumComponent>(eye_at) : nullptr;

    const bool body_rows = mass != nullptr && fall != nullptr && rough != nullptr && make != nullptr && jump != nullptr;
    const bool area_rows = edge != nullptr && rim != nullptr && reach != nullptr && depth_min != nullptr &&
                           depth_max != nullptr;
    const bool sts_rows = ground != nullptr && jumping != nullptr && falling != nullptr && dry != nullptr;
    const bool swim_rows = swimming != nullptr && eye != nullptr;

    /**
     * STEP 2: Lay the numbers on every manager row, each component only with all of its rows; a component with a
     * missing row leaves the manager, and the miss is said once by its table. A component that stands is written in
     * place; one that is new or leaves goes through the lane journal and lands at the end of the level (P2023).
     */
    auto journal = ecs::journal(registry);
    auto& body_pool = registry.storage<PlayerInpCtlgBodyComponent>();
    auto& area_pool = registry.storage<PlayerInpCtlgAreaComponent>();
    auto& sts_pool = registry.storage<PlayerInpCtlgStsComponent>();
    auto& swim_pool = registry.storage<PlayerInpCtlgSwimComponent>();
    uint32_t taken = 0u;
    for (auto entity : managers) {
        if (body_rows) {
            PlayerInpCtlgBodyComponent body{};
            body.mass_kg = mass->value;
            body.fall_mps = fall->value;
            body.rough_m = rough->value;
            body.make_hash = make->text_hash;
            body.jump_impulse = jump->value;
            if (body_pool.contains(entity)) {
                body_pool.get(entity) = body;
            } else {
                journal.emplace<PlayerInpCtlgBodyComponent>(entity, body);
            }
        } else if (body_pool.contains(entity)) {
            journal.remove<PlayerInpCtlgBodyComponent>(entity);
            ++taken;
        }
        if (area_rows) {
            PlayerInpCtlgAreaComponent area{};
            area.edge_m = edge->value;
            area.rim_m = rim->value;
            area.reach_chunks = static_cast<int32_t>(reach->value);
            area.depth_min = depth_min->value;
            area.depth_max = depth_max->value;
            if (area_pool.contains(entity)) {
                area_pool.get(entity) = area;
            } else {
                journal.emplace<PlayerInpCtlgAreaComponent>(entity, area);
            }
        } else if (area_pool.contains(entity)) {
            journal.remove<PlayerInpCtlgAreaComponent>(entity);
            ++taken;
        }
        if (sts_rows) {
            PlayerInpCtlgStsComponent sts{};
            sts.ground = static_cast<uint32_t>(ground->value);
            sts.jumping = static_cast<uint32_t>(jumping->value);
            sts.falling = static_cast<uint32_t>(falling->value);
            sts.dry_m = dry->value;
            if (sts_pool.contains(entity)) {
                sts_pool.get(entity) = sts;
            } else {
                journal.emplace<PlayerInpCtlgStsComponent>(entity, sts);
            }
        } else if (sts_pool.contains(entity)) {
            journal.remove<PlayerInpCtlgStsComponent>(entity);
            ++taken;
        }
        if (swim_rows) {
            PlayerInpCtlgSwimComponent swim{};
            swim.swimming = static_cast<uint32_t>(swimming->value);
            swim.eye_m = eye->value;
            if (swim_pool.contains(entity)) {
                swim_pool.get(entity) = swim;
            } else {
                journal.emplace<PlayerInpCtlgSwimComponent>(entity, swim);
            }
        } else if (swim_pool.contains(entity)) {
            journal.remove<PlayerInpCtlgSwimComponent>(entity);
            ++taken;
        }
    }
    if (taken > 0u) {
        const char* missing = !body_rows ? "figure_body"
                            : !area_rows ? "area_and_water"
                            : !sts_rows  ? "state_values"
                                         : "state_values.swimming or movement_gears.eye_height";
        log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgBodySynSystem", missing);
    }
}

void PlayerCtlgBodySynSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgBodySynSystem] Stopped");
}

}  // namespace ase::player
