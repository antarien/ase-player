/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_roam_syn_sys.cpp
 * @brief       PlayerCtlgRoamSynSystem - copies the journey rows and the mixer words of the catalog onto the manager row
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
 *   │  THIS SYSTEM: PlayerCtlgRoamSynSystem                         │
 *   │                                                               │
 *   │  READS:  PlayerCtlgIdxResourceManager (ctx), the rows of      │
 *   │          roam_journey and the words of roam_mix_words         │
 *   │  WRITES: PlayerInpCtlgSpanComponent, PlayerInpCtlgDrw-        │
 *   │          Component, PlayerInpCtlgMixComponent, PlayerInp-     │
 *   │          CtlgKeyComponent on every manager row                │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerSimRestSystem, PlayerSimWandSystem, PlayerLifeRoamIniSystem, PlayerHubRoamSystem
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
#include <ase/player/systems/sync/player_ctlg_roam_syn_sys.hpp>
// Components from same module
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_span_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_drw_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_mix_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_key_comp.hpp>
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

void PlayerCtlgRoamSynSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgRoamSynSystem] Started");
}

void PlayerCtlgRoamSynSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: Find the rows by their places, one lookup per named key.
     */
    auto managers = registry.view<PlayerMgrTag>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    const ecs::Entity leg_min_at = place(index, "roam_journey"_hs, "leg_min"_hs);
    const ecs::Entity leg_max_at = place(index, "roam_journey"_hs, "leg_max"_hs);
    const ecs::Entity rest_min_at = place(index, "roam_journey"_hs, "rest_min"_hs);
    const ecs::Entity rest_max_at = place(index, "roam_journey"_hs, "rest_max"_hs);
    const ecs::Entity turn_min_at = place(index, "roam_journey"_hs, "turn_min"_hs);
    const ecs::Entity turn_max_at = place(index, "roam_journey"_hs, "turn_max"_hs);
    const ecs::Entity split_at = place(index, "roam_journey"_hs, "side_split"_hs);
    const ecs::Entity resolution_at = place(index, "roam_journey"_hs, "draw_resolution"_hs);
    const ecs::Entity batch_at = place(index, "roam_journey"_hs, "defer_batch_max"_hs);
    const ecs::Entity still_at = place(index, "roam_journey"_hs, "input_still"_hs);
    const ecs::Entity engaged_at = place(index, "roam_journey"_hs, "input_engaged"_hs);
    const ecs::Entity seed_at = place(index, "roam_mix_words"_hs, "seed"_hs);
    const ecs::Entity mix_leg_at = place(index, "roam_mix_words"_hs, "mix_leg"_hs);
    const ecs::Entity mix_rest_at = place(index, "roam_mix_words"_hs, "mix_rest"_hs);
    const ecs::Entity mix_turn_at = place(index, "roam_mix_words"_hs, "mix_turn"_hs);
    const ecs::Entity mix_side_at = place(index, "roam_mix_words"_hs, "mix_side"_hs);
    const auto* leg_min = registry.valid(leg_min_at) ? registry.try_get<PlayerDatNumComponent>(leg_min_at) : nullptr;
    const auto* leg_max = registry.valid(leg_max_at) ? registry.try_get<PlayerDatNumComponent>(leg_max_at) : nullptr;
    const auto* rest_min = registry.valid(rest_min_at) ? registry.try_get<PlayerDatNumComponent>(rest_min_at) : nullptr;
    const auto* rest_max = registry.valid(rest_max_at) ? registry.try_get<PlayerDatNumComponent>(rest_max_at) : nullptr;
    const auto* turn_min = registry.valid(turn_min_at) ? registry.try_get<PlayerDatNumComponent>(turn_min_at) : nullptr;
    const auto* turn_max = registry.valid(turn_max_at) ? registry.try_get<PlayerDatNumComponent>(turn_max_at) : nullptr;
    const auto* split = registry.valid(split_at) ? registry.try_get<PlayerDatNumComponent>(split_at) : nullptr;
    const auto* resolution =
        registry.valid(resolution_at) ? registry.try_get<PlayerDatNumComponent>(resolution_at) : nullptr;
    const auto* batch = registry.valid(batch_at) ? registry.try_get<PlayerDatNumComponent>(batch_at) : nullptr;
    const auto* still = registry.valid(still_at) ? registry.try_get<PlayerDatNumComponent>(still_at) : nullptr;
    const auto* engaged = registry.valid(engaged_at) ? registry.try_get<PlayerDatNumComponent>(engaged_at) : nullptr;
    const auto* seed = registry.valid(seed_at) ? registry.try_get<PlayerDatTxtComponent>(seed_at) : nullptr;
    const auto* mix_leg = registry.valid(mix_leg_at) ? registry.try_get<PlayerDatTxtComponent>(mix_leg_at) : nullptr;
    const auto* mix_rest = registry.valid(mix_rest_at) ? registry.try_get<PlayerDatTxtComponent>(mix_rest_at) : nullptr;
    const auto* mix_turn = registry.valid(mix_turn_at) ? registry.try_get<PlayerDatTxtComponent>(mix_turn_at) : nullptr;
    const auto* mix_side = registry.valid(mix_side_at) ? registry.try_get<PlayerDatTxtComponent>(mix_side_at) : nullptr;

    const bool span_rows = leg_min != nullptr && leg_max != nullptr && rest_min != nullptr && rest_max != nullptr;
    const bool drw_rows = turn_min != nullptr && turn_max != nullptr && split != nullptr && resolution != nullptr &&
                          batch != nullptr;
    const bool key_rows = still != nullptr && engaged != nullptr;
    const bool mix_rows = seed != nullptr && mix_leg != nullptr && mix_rest != nullptr && mix_turn != nullptr &&
                          mix_side != nullptr;

    /**
     * STEP 2: Lay the numbers on every manager row, each component only with all of its rows; a component with a
     * missing row leaves the manager, and the miss is said once by its table.
     */
    uint32_t taken = 0u;
    for (auto entity : managers) {
        if (span_rows) {
            auto& span = registry.get_or_emplace<PlayerInpCtlgSpanComponent>(entity);
            span.leg_min = leg_min->value;
            span.leg_max = leg_max->value;
            span.rest_min = rest_min->value;
            span.rest_max = rest_max->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgSpanComponent>(entity));
        }
        if (drw_rows) {
            auto& drw = registry.get_or_emplace<PlayerInpCtlgDrwComponent>(entity);
            drw.turn_min = turn_min->value;
            drw.turn_max = turn_max->value;
            drw.side_split = split->value;
            drw.resolution = static_cast<uint32_t>(resolution->value);
            drw.batch_max = static_cast<uint32_t>(batch->value);
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgDrwComponent>(entity));
        }
        if (key_rows) {
            auto& key = registry.get_or_emplace<PlayerInpCtlgKeyComponent>(entity);
            key.still = still->value;
            key.engaged = engaged->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgKeyComponent>(entity));
        }
        if (mix_rows) {
            auto& mix = registry.get_or_emplace<PlayerInpCtlgMixComponent>(entity);
            mix.seed = seed->word;
            mix.mix_leg = mix_leg->word;
            mix.mix_rest = mix_rest->word;
            mix.mix_turn = mix_turn->word;
            mix.mix_side = mix_side->word;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgMixComponent>(entity));
        }
    }
    if (taken > 0u) {
        log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgRoamSynSystem", mix_rows ? "roam_journey" : "roam_mix_words");
    }
}

void PlayerCtlgRoamSynSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgRoamSynSystem] Stopped");
}

}  // namespace ase::player
