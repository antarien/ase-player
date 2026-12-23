/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_hub_life_ask_sys.cpp
 * @brief       PlayerHubLifeAskSystem - files the life ask HUB_LIFE_ALIV_PLR for every figure born in this pass
 * @description Files one ask row HUB_LIFE_ALIV_PLR per figure that carries PlayerLifeAskTag and takes the mark off.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @category    hub
 * @schedule    Dynamics
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (CAUSA_PLR_HUB_LIFE_ASK: a born figure asks for its life)
 *
 *   [PlayerLifeAskTag - set by PlayerLifeSpwnSystem on the figure it creates]
 *          │
 *          │ the figure was born in this pass
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerHubLifeAskSystem        │
 *   │                                             │
 *   │  READS:                                     │
 *   │    → PlayerLifeAskTag (the born figures)    │
 *   │                                             │
 *   │  WRITES:                                    │
 *   │    → hub row HUB_LIFE_ALIV_PLR (create)     │
 *   │    → field HUB_LIFE_ALIV_PLR_BODY (figure)  │
 *   └─────────────────────────────────────────────┘
 *          │
 *          │ the ask is a row of the star
 *          ▼
 *   LifecycleHubAlivPlyrRcvSystem (ase-lifecycle, Ingestion of the next tick) adopts the figure into
 *   HUB_LIFE_ALIV; the observers (TerrainStrmObsSyncSystem PASS 2) see it one tick after the spawn.
 *
 * WHY A SYSTEM OF ITS OWN. The spawn computes the figure - its chunk address, its local metres - and a hub write
 * in the same file is hub I/O beside calculation (HUB_IO_MIXED_WITH_MATH, WRFL_ASE_SYN_PATTERN). The spawn states
 * the birth on PlayerLifeAskTag; this system carries it to the star and computes nothing.
 *
 * ONE ASK PER FIGURE. HUB_LIFE_ALIV has one writer, ase-lifecycle; a second ask for a figure that already lives
 * would file a second adoption. The mark is taken off in the pass that files the ask, so a figure asks once.
 *
 * HUB Pattern (ARCH_ASE_HUB_API, Typisierte Zeilen):
 *
 * READS (from player module via Components):
 *   PlayerLifeAskTag → the figures born in this pass
 *
 * WRITES (to Hub for other modules):
 *   row HUB_LIFE_ALIV_PLR → hub::row_create, one per figure
 *   field HUB_LIFE_ALIV_PLR_BODY → hub::set_u32, the entity of the figure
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
#include <ase/player/systems/hub/player_hub_life_ask_sys.hpp>
// Components from same module
#include <ase/player/components/tag/player_life_ask_tag.hpp>
// Hub for the row API
#include <ase/hub/api.hpp>
// Logging
#include <ase/log/log.hpp>

#include <cstdint>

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

// No helper functions needed - one ask per figure

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerHubLifeAskSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerHubLifeAskSystem] Started");
}

void PlayerHubLifeAskSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: One ask per born figure. Creating a hub row creates an entity of the star's own kind and never
     * changes the set of PlayerLifeAskTag this view walks.
     */
    for (auto figure : registry.view<PlayerLifeAskTag>()) {
        const ecs::Entity life_ask = hub::row_create(registry, "HUB_LIFE_ALIV_PLR"_hs);
        hub::set_u32(registry, static_cast<uint32_t>(life_ask), "HUB_LIFE_ALIV_PLR_BODY"_hs,
                     static_cast<uint32_t>(figure));
    }

    /**
     * STEP 2: The asks are filed; the marks go in one batch after the walk, so no figure asks twice and the
     * walk above never loses a row under its feet.
     */
    registry.clear<PlayerLifeAskTag>();
}

void PlayerHubLifeAskSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerHubLifeAskSystem] Stopped");
}

}  // namespace ase::player
