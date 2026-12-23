/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_idx_sys.cpp
 * @brief       PlayerCtlgIdxSystem - files every catalog row entity under its place in the catalog index
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state/lifecycle/initialization
 * @parity      server_only
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.02.00003 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [PlayerIniSystem laid the rows of a sound data/player_catalog.json]
 *          │
 *          ▼
 *   ┌───────────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtlgIdxSystem                             │
 *   │                                                               │
 *   │  READS:  PlayerDatNumComponent, PlayerDatTxtComponent         │
 *   │  WRITES: PlayerCtlgIdxResourceManager (table, row → entity)   │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          │ the catalog sync systems look up the named rows of their table
 *          ▼
 *   PlayerCtlgCmbSynSystem → PlayerInpCtlgCmbComponent on the manager → PlayerCtrlCmbSystem
 *
 * HUB Pattern (ARCH_ASE_HUB_HS)
 *
 * READS (from Hub):  (none)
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
#include <ase/player/systems/initialization/player_ctlg_idx_sys.hpp>
// The catalog rows (data/player_catalog.json)
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
// The catalog index (Flyweight in ctx), owned by this system
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// Logging
#include <ase/log/log.hpp>

#include <entt/core/hashed_string.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // Required in every system implementation; this system hashes no literal

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 * NO Views/Queries in helpers! Only pure math computation!
 */
namespace {

/**
 * The id a row entity is filed under: the index carries plain uint32_t ids, as every component of the house does.
 */
uint32_t row_id(ecs::Entity entity) {
    return static_cast<uint32_t>(entity);
}

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgIdxSystem::on_start(ecs::Registry& registry) {
    log::debug("[PlayerCtlgIdxSystem] Started");

    // The index stands from the start on: a sync system that finds it empty says the catalog is missing
    auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    index = index != nullptr ? index : &registry.ctx().emplace<PlayerCtlgIdxResourceManager>();
    // Filed already, or no rows yet (a faulty catalog, or PlayerIniSystem still waits for living room)
    if (index->get_count() != 0u) {
        return;
    }
    auto numbers = registry.view<PlayerDatNumComponent>();
    auto texts = registry.view<PlayerDatTxtComponent>();
    if (numbers.empty() && texts.empty()) {
        return;
    }

    // One pass per row kind, each row filed under its table and its name, in room counted from the laid rows
    index->reserve(static_cast<uint32_t>(numbers.size() + texts.size()));
    for (auto [entity, row] : numbers.each()) {
        index->store_row(row.table_hash, row.key_hash, row_id(entity));
    }
    for (auto [entity, row] : texts.each()) {
        index->store_row(row.table_hash, row.key_hash, row_id(entity));
    }
    // Every row of the file stands once under its place: a name twice in one table would leave the index short
    const auto rows = static_cast<uint32_t>(numbers.size() + texts.size());
    if (index->get_count() != rows) {
        log::warn(log::WRN::CAT::VALUE_INVALID, "PlayerCtlgIdxSystem", "catalog_places",
                  static_cast<float>(index->get_count()), static_cast<float>(rows));
    }
    log::info("[PlayerCtlgIdxSystem] {} catalog rows filed in the catalog index", index->get_count());
}

void PlayerCtlgIdxSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    // Rows PlayerIniSystem laid after the start, once it found living room, are filed in the same pass; a filled
    // index costs one lookup of the context
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    if (index == nullptr || index->get_count() == 0u) {
        on_start(registry);
    }
}

void PlayerCtlgIdxSystem::on_stop(ecs::Registry& registry) {
    log::debug("[PlayerCtlgIdxSystem] Stopped");

    // The index names the rows of this start; PlayerIniSystem destroys the rows, the index goes with them
    if (auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>(); index != nullptr) {
        index->clear_all();
        registry.ctx().erase<PlayerCtlgIdxResourceManager>();
    }
}

}  // namespace ase::player
