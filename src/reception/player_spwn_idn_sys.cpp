/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_spwn_idn_sys.cpp
 * @brief       PlayerSpwnIdnSystem - builds the player id of every host spawn request from the seat prefix and the seat
 * @description SYN PATTERN, calc half of the host spawn: writes the player id of every open host request, the text
 *              of the catalog row wire_names.seat_prefix followed by the seat the request carries. No Hub access.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    action/transfer/receive
 * @parity      server_only
 * @schedule    Reception
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (host spawn row → named spawn request)
 *
 *   [PlayerHubSpwnSystem filed the request of each host spawn row: place, seat (PlayerReqSlotComponent), the host
 *    mark PlayerSpwnHubTag]
 *   [PlayerInpCtlgIdntComponent on the manager — PlayerCtlgFrmSynSystem, catalog row wire_names.seat_prefix]
 *          │
 *          ▼
 *   ┌──────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerSpwnIdnSystem                        │
 *   │                                                          │
 *   │  READS:                                                  │
 *   │    → PlayerReqSlotComponent (seat)                       │
 *   │    → prefix_hash (manager), its text in the index        │
 *   │                                                          │
 *   │  WRITES:                                                 │
 *   │    → PlayerReqSpwnComponent.player_id                    │
 *   └──────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerLifeSpwnSystem (Dynamics) spawns the figure under that id
 *
 * AN ANSWERED REQUEST IS NOT TOUCHED: it carries PlayerReqSpwnResComponent and only waits for PlayerHubSpwnSystem to
 * take it away. The id is written again in every pass the request stays open; the same prefix and seat give the same
 * id.
 *
 * WITHOUT THE CATALOG ROW NO REQUEST IS FILED: PlayerHubSpwnSystem takes host rows only while the manager carries
 * PlayerInpCtlgIdntComponent and the index stands, so a request here always finds both; a text the index does not
 * hold is a broken index and is reported.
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
#include <ase/player/systems/reception/player_spwn_idn_sys.hpp>
// Components from same module ONLY
#include <ase/player/components/input/player_inp_ctlg_idnt_comp.hpp>
#include <ase/player/components/request/player_req_slot_comp.hpp>
#include <ase/player/components/request/player_req_spwn_comp.hpp>
#include <ase/player/components/request/player_req_spwn_res_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/components/tag/player_spwn_hub_tag.hpp>
// The catalog index that holds the text of the seat prefix row
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// String assembly without std::string
#include <ase/utils/strops.hpp>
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

// No helper functions: the id is the prefix text followed by the seat number.

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerSpwnIdnSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSpwnIdnSystem] Started");
}

void PlayerSpwnIdnSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    auto open = registry.view<PlayerReqSpwnComponent, PlayerReqSlotComponent, PlayerSpwnHubTag>(
        entt::exclude<PlayerReqSpwnResComponent>);
    if (open.begin() == open.end()) {
        return;
    }

    /* The start of the player id is the catalog row wire_names.seat_prefix on the manager (PlayerCtlgFrmSynSystem),
       its text held by the catalog index; PlayerHubSpwnSystem files host requests only while both stand. */
    auto managers = registry.view<PlayerMgrTag, PlayerInpCtlgIdntComponent>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    if (managers.begin() == managers.end() || index == nullptr) {
        log::error(log::ERR::CAT::RESOURCE_UNAVAIL, "PlayerSpwnIdnSystem", "wire_names.seat_prefix");
        return;
    }
    const auto& idnt = managers.get<PlayerInpCtlgIdntComponent>(*managers.begin());
    const char* prefix = index->get_text(idnt.prefix_hash);
    if (prefix == nullptr) {
        log::error(log::ERR::CAT::RESOURCE_UNAVAIL, "PlayerSpwnIdnSystem", "wire_names.seat_prefix text");
        return;
    }

    for (auto [entity, request, slot] : open.each()) {
        (void)entity;
        const auto id_size = static_cast<uint32_t>(sizeof(request.player_id));
        utils::str_copy(request.player_id, id_size, prefix);
        utils::str_append_u64(request.player_id, id_size, static_cast<uint64_t>(slot.seat));
    }
}

void PlayerSpwnIdnSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSpwnIdnSystem] Stopped");
}

}  // namespace ase::player
