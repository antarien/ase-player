/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_sim_sess_sys.cpp
 * @brief       PlayerSimSessSystem - gives every live figure its session index slot and builds the slot's owner key
 * @description SYN PATTERN, calc half of the session index register: gives every live figure the next slot within
 *              the catalog bounds of session_index and lays the hash of "PLR_ACTIVE_<slot>" on it; counts the slots
 *              on the manager row. No Hub access.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    process/simulation
 * @parity      server_only
 * @schedule    Dynamics
 * @usecase     usecase:5130 - play a character
 * @actor       SS/PC
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (live figures → session index slots)
 *
 *   [PlayerStaIdntComponent + PlayerStaPosComponent: the live, positioned figures of this tier]
 *   [PlayerInpCtlgSessComponent on the manager — PlayerCtlgFrmSynSystem, catalog table session_index]
 *          │
 *          ▼
 *   ┌──────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerSimSessSystem                        │
 *   │                                                          │
 *   │  READS:                                                  │
 *   │    → the live figures (identity, position)               │
 *   │    → slot_max, key_max, digit_max (manager)              │
 *   │                                                          │
 *   │  WRITES:                                                 │
 *   │    → PlayerBufSessComponent (per figure with a slot)     │
 *   │    → PlayerBufSessCntComponent (manager)                 │
 *   └──────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerHubSessRegSystem writes PLR_OWNER per slot and PLR_ACTIVE_COUNT
 *
 * THE KEY MUST STAY BYTE-IDENTICAL TO THE CONSUMER SIDE (terrain_strm_obs_sync_sys.cpp, world_player_routes.cpp):
 * the two sides only ever meet in the resulting hash.
 *
 * WITHOUT THE CATALOG ROWS NO SLOT IS GIVEN: the sync that lays them reports the miss, and the slots of the last
 * pass stand.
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
#include <ase/player/systems/simulation/player_sim_sess_sys.hpp>
// Components from same module ONLY
#include <ase/player/components/buffer/player_buf_sess_cnt_comp.hpp>
#include <ase/player/components/buffer/player_buf_sess_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_sess_comp.hpp>
#include <ase/player/components/state/player_sta_idnt_comp.hpp>
#include <ase/player/components/state/player_sta_pos_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
// Logging
#include <ase/log/log.hpp>
// Slot key hashing
#include <entt/core/hashed_string.hpp>
// The room of an owner key, sized from the catalog per pass
#include <ase/containers/vector.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (Hub)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

/**
 * Build the Hub owner of one session index slot: the hash of "PLR_ACTIVE_<slot>".
 *
 * The key is assembled character by character because a module may not use std::string, in the
 * room the catalog row session_index.key_max gives (the tick sizes the key once per pass); the
 * digits are written most significant first, as many as the slot has and the catalog row
 * session_index.digit_max admits. This MUST stay byte-identical to the consumer side
 * (terrain_strm_obs_sync_sys.cpp, world_player_routes.cpp), because the two sides only ever meet
 * in the resulting hash.
 */
uint32_t session_slot_owner(uint32_t slot, ase::containers::Vector<char>& key, uint32_t digit_max) {
    const char prefix[] = "PLR_ACTIVE_";
    const auto key_max = static_cast<uint32_t>(key.size());

    uint32_t len = 0;
    while (prefix[len] != '\0' && len + 1u < key_max) {
        key[len] = prefix[len];
        ++len;
    }

    // The place of the leading digit: the largest power of ten the slot reaches, within the digits a slot may carry
    uint32_t place = 1u;
    uint32_t width = 1u;
    while (slot / place >= 10u && width < digit_max) {
        place *= 10u;
        ++width;
    }
    while (width > 0u && len + 1u < key_max) {
        key[len] = static_cast<char>('0' + static_cast<char>((slot / place) % 10u));
        place /= 10u;
        --width;
        ++len;
    }

    return entt::hashed_string{key.data(), len}.value();
}

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerSimSessSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSimSessSystem] Started");
}

void PlayerSimSessSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    // The bounds of the register are the rows of the catalog table session_index on the manager
    // (PlayerCtlgFrmSynSystem); without them no slot is given in this pass, the sync says the miss.
    auto managers = registry.view<PlayerMgrTag, PlayerInpCtlgSessComponent>();
    if (managers.begin() == managers.end()) {
        return;
    }
    const ecs::Entity manager = *managers.begin();
    const auto& bounds = managers.get<PlayerInpCtlgSessComponent>(manager);

    // The register is recomputed from the live figures every pass: a figure gone since the last pass has no slot.
    registry.clear<PlayerBufSessComponent>();

    uint32_t slot = 0;
    // The room of one owner key, as the catalog sizes it; every slot of this pass writes its key into it
    ase::containers::Vector<char> key(bounds.key_max, '\0');
    for (auto [entity, id, pos] : registry.view<PlayerStaIdntComponent, PlayerStaPosComponent>().each()) {
        (void)id;
        (void)pos;
        if (slot >= bounds.slot_max) {
            log::warn(log::WRN::CAT::CAPACITY_REACHED, "PlayerSimSessSystem", "session_slots",
                      static_cast<float>(bounds.slot_max));
            break;
        }
        registry.emplace<PlayerBufSessComponent>(entity).owner_key =
            session_slot_owner(slot, key, bounds.digit_max);
        ++slot;
    }
    registry.get_or_emplace<PlayerBufSessCntComponent>(manager).count = slot;
}

void PlayerSimSessSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSimSessSystem] Stopped");
}

}  // namespace ase::player
