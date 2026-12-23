/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_frm_syn_sys.cpp
 * @brief       PlayerCtlgFrmSynSystem - copies the catalog table spawn_wire onto the manager row
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @parity      server_only
 * @schedule    Reception
 * @usecase     usecase:101557 - receive a spawn request
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00002 [feat]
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
 *   │  THIS SYSTEM: PlayerCtlgFrmSynSystem                          │
 *   │                                                               │
 *   │  READS:  PlayerCtlgIdxResourceManager (ctx),                  │
 *   │          PlayerDatNumComponent of the twelve rows of          │
 *   │          spawn_wire                                           │
 *   │  WRITES: PlayerInpCtlgFrmComponent, PlayerInpCtlgRcvComponent,│
 *   │          PlayerInpCtlgSlotComponent, PlayerInpCtlgSerComponent│
 *   │          on every manager row                                 │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerSpwnRcvSystem (frame places, drain bound, stand speed), PlayerHubSlotPubSystem (seat range),
 *   PlayerPstSerSystem (serial type of the state blob)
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
#include <ase/player/systems/sync/player_ctlg_frm_syn_sys.hpp>
// Components from same module
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_frm_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_rcv_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_slot_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_ser_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_sess_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_idnt_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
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

/** The row entity of a place of spawn_wire, or the invalid entity when the index is missing or no row stands there. */
ecs::Entity row_entity(const PlayerCtlgIdxResourceManager* index, uint32_t key_hash) {
    return static_cast<ecs::Entity>(index != nullptr ? index->get_row("spawn_wire"_hs, key_hash)
                                                     : ase::types::InvalidEntityId);
}

/** The row entity of a place of session_index, or the invalid entity when the index is missing or no row stands. */
ecs::Entity session_row(const PlayerCtlgIdxResourceManager* index, uint32_t key_hash) {
    return static_cast<ecs::Entity>(index != nullptr ? index->get_row("session_index"_hs, key_hash)
                                                     : ase::types::InvalidEntityId);
}

/** A whole number of a row as the wire reads it (offsets, lengths, counts, ids are whole by the schema). */
uint32_t whole(const PlayerDatNumComponent& row) {
    return static_cast<uint32_t>(row.value);
}

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgFrmSynSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgFrmSynSystem] Started");
}

void PlayerCtlgFrmSynSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: Find the twelve rows of spawn_wire by their places, one lookup per named key. Without the index or
     * without a row the four components leave every manager row; the miss is said once, at the pass that takes it off.
     */
    auto managers = registry.view<PlayerMgrTag>();
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    const ecs::Entity id_off_row = row_entity(index, "player_id_off"_hs);
    const ecs::Entity id_len_row = row_entity(index, "player_id_len"_hs);
    const ecs::Entity x_off_row = row_entity(index, "x_off"_hs);
    const ecs::Entity z_off_row = row_entity(index, "z_off"_hs);
    const ecs::Entity speed_off_row = row_entity(index, "speed_off"_hs);
    const ecs::Entity frame_row = row_entity(index, "frame_size"_hs);
    const ecs::Entity batch_row = row_entity(index, "rcv_batch_max"_hs);
    const ecs::Entity none_row = row_entity(index, "speed_none"_hs);
    const ecs::Entity seat_min_row = row_entity(index, "seat_min"_hs);
    const ecs::Entity seat_limit_row = row_entity(index, "seat_limit"_hs);
    const ecs::Entity spawn_row = row_entity(index, "serial_typ_spawn"_hs);
    const ecs::Entity state_row = row_entity(index, "serial_typ_state"_hs);
    const auto* id_off = registry.valid(id_off_row) ? registry.try_get<PlayerDatNumComponent>(id_off_row) : nullptr;
    const auto* id_len = registry.valid(id_len_row) ? registry.try_get<PlayerDatNumComponent>(id_len_row) : nullptr;
    const auto* x_off = registry.valid(x_off_row) ? registry.try_get<PlayerDatNumComponent>(x_off_row) : nullptr;
    const auto* z_off = registry.valid(z_off_row) ? registry.try_get<PlayerDatNumComponent>(z_off_row) : nullptr;
    const auto* speed_off =
        registry.valid(speed_off_row) ? registry.try_get<PlayerDatNumComponent>(speed_off_row) : nullptr;
    const auto* frame = registry.valid(frame_row) ? registry.try_get<PlayerDatNumComponent>(frame_row) : nullptr;
    const auto* batch = registry.valid(batch_row) ? registry.try_get<PlayerDatNumComponent>(batch_row) : nullptr;
    const auto* none = registry.valid(none_row) ? registry.try_get<PlayerDatNumComponent>(none_row) : nullptr;
    const auto* seat_min =
        registry.valid(seat_min_row) ? registry.try_get<PlayerDatNumComponent>(seat_min_row) : nullptr;
    const auto* seat_limit =
        registry.valid(seat_limit_row) ? registry.try_get<PlayerDatNumComponent>(seat_limit_row) : nullptr;
    const auto* spawn = registry.valid(spawn_row) ? registry.try_get<PlayerDatNumComponent>(spawn_row) : nullptr;
    const auto* state = registry.valid(state_row) ? registry.try_get<PlayerDatNumComponent>(state_row) : nullptr;

    const bool frm_rows = id_off != nullptr && id_len != nullptr && x_off != nullptr && z_off != nullptr &&
                          speed_off != nullptr;
    const bool rcv_rows = frame != nullptr && batch != nullptr && none != nullptr;
    const bool slot_rows = seat_min != nullptr && seat_limit != nullptr;
    const bool ser_rows = spawn != nullptr && state != nullptr;
    const ecs::Entity slot_max_row = session_row(index, "slot_max"_hs);
    const ecs::Entity key_max_row = session_row(index, "key_max"_hs);
    const ecs::Entity digit_max_row = session_row(index, "digit_max"_hs);
    const auto* slot_max =
        registry.valid(slot_max_row) ? registry.try_get<PlayerDatNumComponent>(slot_max_row) : nullptr;
    const auto* key_max = registry.valid(key_max_row) ? registry.try_get<PlayerDatNumComponent>(key_max_row) : nullptr;
    const auto* digit_max =
        registry.valid(digit_max_row) ? registry.try_get<PlayerDatNumComponent>(digit_max_row) : nullptr;
    const bool sess_rows = slot_max != nullptr && key_max != nullptr && digit_max != nullptr;
    const ecs::Entity seat_at = static_cast<ecs::Entity>(
        index != nullptr ? index->get_row("wire_names"_hs, "seat_prefix"_hs) : ase::types::InvalidEntityId);
    const auto* seat_prefix = registry.valid(seat_at) ? registry.try_get<PlayerDatTxtComponent>(seat_at) : nullptr;

    /**
     * STEP 2: Lay the numbers on every manager row, each component only with all of its rows; a component with a
     * missing row leaves the manager, and the miss is said once by its table.
     */
    uint32_t taken = 0u;
    for (auto entity : managers) {
        if (frm_rows) {
            auto& frm = registry.get_or_emplace<PlayerInpCtlgFrmComponent>(entity);
            frm.id_off = whole(*id_off);
            frm.id_len = whole(*id_len);
            frm.x_off = whole(*x_off);
            frm.z_off = whole(*z_off);
            frm.speed_off = whole(*speed_off);
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgFrmComponent>(entity));
        }
        if (rcv_rows) {
            auto& rcv = registry.get_or_emplace<PlayerInpCtlgRcvComponent>(entity);
            rcv.frame_size = whole(*frame);
            rcv.batch_max = whole(*batch);
            rcv.speed_none = none->value;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgRcvComponent>(entity));
        }
        if (slot_rows) {
            auto& slot = registry.get_or_emplace<PlayerInpCtlgSlotComponent>(entity);
            slot.seat_min = whole(*seat_min);
            slot.seat_limit = whole(*seat_limit);
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgSlotComponent>(entity));
        }
        if (ser_rows) {
            auto& ser = registry.get_or_emplace<PlayerInpCtlgSerComponent>(entity);
            ser.typ_state = whole(*state);
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgSerComponent>(entity));
        }
        if (sess_rows) {
            auto& sess = registry.get_or_emplace<PlayerInpCtlgSessComponent>(entity);
            sess.slot_max = whole(*slot_max);
            sess.key_max = whole(*key_max);
            sess.digit_max = whole(*digit_max);
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgSessComponent>(entity));
        }
        if (seat_prefix != nullptr) {
            registry.get_or_emplace<PlayerInpCtlgIdntComponent>(entity).prefix_hash = seat_prefix->text_hash;
        } else {
            taken += static_cast<uint32_t>(registry.remove<PlayerInpCtlgIdntComponent>(entity));
        }
    }
    if (taken > 0u) {
        log::error(log::ERR::CAT::COMPONENT_MISSING, "PlayerCtlgFrmSynSystem", sess_rows ? "spawn_wire" : "session_index");
    }
}

void PlayerCtlgFrmSynSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtlgFrmSynSystem] Stopped");
}

}  // namespace ase::player
