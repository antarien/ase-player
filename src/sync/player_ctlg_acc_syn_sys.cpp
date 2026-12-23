/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_acc_syn_sys.cpp
 * @brief       PlayerCtlgAccSynSystem - copies the rate bounds of the catalog table anticheat onto the manager row
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @parity      server_only
 * @schedule    Ingestion
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-13
 * @version     00.00.01.00002 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [PlayerIniSystem laid the rows, PlayerCtlgIdxSystem filed them under their places]
 *          │
 *          ▼
 *   ┌───────────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtlgAccSynSystem                          │
 *   │                                                               │
 *   │  READS:  PlayerCtlgIdxResourceManager (ctx),                  │
 *   │          PlayerDatNumComponent of anticheat.max_action_rate,  │
 *   │          max_combat_rate, max_message_rate,                   │
 *   │          max_transaction_rate, max_inventory_rate,            │
 *   │          speed_margin                                         │
 *   │  WRITES: PlayerInpCtlgAccComponent, PlayerInpCtlgMrgnComponent│
 *   │          on every manager row                                 │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          │ the five rate detectors judge the realised rates of a player with these bounds,
 *          │ the movement detector its speed and step with the margin over the rush gear
 *          ▼
 *   PlayerAccActSystem, PlayerAccCmbSystem, PlayerAccComSystem, PlayerAccEcoSystem, PlayerAccInvSystem,
 *   PlayerAccMovSystem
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
#include <ase/player/systems/sync/player_ctlg_acc_syn_sys.hpp>
// Components from same module
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_acc_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_mrgn_comp.hpp>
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
ecs::Entity row_entity(const PlayerCtlgIdxResourceManager* index, uint32_t key_hash) {
    return static_cast<ecs::Entity>(index != nullptr ? index->get_row("anticheat"_hs, key_hash)
                                                     : ase::types::InvalidEntityId);
}

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgAccSynSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgAccSynSystem] Started");
}

void PlayerCtlgAccSynSystem::tick(ecs::Registry& registry, float /*dt*/) {
    auto managers = registry.view<PlayerMgrTag>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();

    /**
     * STEP 1: The speed margin, a row of its own for the movement detector. Without it the margin component leaves
     * every manager row, said once at the pass that takes it off; the rate bounds below do not hang on it.
     */
    const ecs::Entity margin_row = row_entity(index, "speed_margin"_hs);
    const auto* margin = registry.valid(margin_row) ? registry.try_get<PlayerDatNumComponent>(margin_row) : nullptr;
    if (margin == nullptr) {
        uint32_t taken = 0u;
        for (auto entity : managers) {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgMrgnComponent>(entity));
        }
        if (taken > 0u) {
            log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgAccSynSystem", "anticheat.speed_margin");
        }
    } else {
        for (auto entity : managers) {
            registry.get_or_emplace<PlayerInpCtlgMrgnComponent>(entity).speed_margin = margin->value;
        }
    }

    /**
     * STEP 2: Find the five rate rows of the table by their places, one lookup per named key. Without the index or
     * without a row the component leaves every manager row; the miss is said once, at the pass that takes it off.
     */
    const ecs::Entity action_row = row_entity(index, "max_action_rate"_hs);
    const ecs::Entity combat_row = row_entity(index, "max_combat_rate"_hs);
    const ecs::Entity message_row = row_entity(index, "max_message_rate"_hs);
    const ecs::Entity transaction_row = row_entity(index, "max_transaction_rate"_hs);
    const ecs::Entity inventory_row = row_entity(index, "max_inventory_rate"_hs);
    const auto* action = registry.valid(action_row) ? registry.try_get<PlayerDatNumComponent>(action_row) : nullptr;
    const auto* combat = registry.valid(combat_row) ? registry.try_get<PlayerDatNumComponent>(combat_row) : nullptr;
    const auto* message = registry.valid(message_row) ? registry.try_get<PlayerDatNumComponent>(message_row) : nullptr;
    const auto* transaction =
        registry.valid(transaction_row) ? registry.try_get<PlayerDatNumComponent>(transaction_row) : nullptr;
    const auto* inventory =
        registry.valid(inventory_row) ? registry.try_get<PlayerDatNumComponent>(inventory_row) : nullptr;
    if (action == nullptr || combat == nullptr || message == nullptr || transaction == nullptr ||
        inventory == nullptr) {
        uint32_t taken = 0u;
        for (auto entity : managers) {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgAccComponent>(entity));
        }
        if (taken > 0u) {
            const char* missing = action == nullptr        ? "anticheat.max_action_rate"
                                  : combat == nullptr      ? "anticheat.max_combat_rate"
                                  : message == nullptr     ? "anticheat.max_message_rate"
                                  : transaction == nullptr ? "anticheat.max_transaction_rate"
                                                           : "anticheat.max_inventory_rate";
            log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgAccSynSystem", missing);
        }
        return;
    }

    /**
     * STEP 3: Lay the five numbers on every manager row.
     */
    for (auto entity : managers) {
        auto& acc = registry.get_or_emplace<PlayerInpCtlgAccComponent>(entity);
        acc.action_rate = action->value;
        acc.combat_rate = combat->value;
        acc.message_rate = message->value;
        acc.transaction_rate = transaction->value;
        acc.inventory_rate = inventory->value;
    }
}

void PlayerCtlgAccSynSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgAccSynSystem] Stopped");
}

}  // namespace ase::player
