/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_jdg_sys.cpp
 * @brief       PlayerCtlgJdgSystem - judge the read player catalog rows whole before the first row entity exists
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state/lifecycle/initialization
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2026-12-12
 * @modified    2026-12-20
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [PlayerIniSystem laid one buffer row per catalog row]
 *          │
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtlgJdgSystem           │
 *   │                                             │
 *   │  READS:  PlayerBufCtlgComponent             │
 *   │  WRITES:                                    │
 *   │    → PlayerDatNumComponent or               │
 *   │      PlayerDatTxtComponent per row of a     │
 *   │      sound catalog; nothing of a faulty one │
 *   └─────────────────────────────────────────────┘
 *          │
 *          ▼
 *   [PlayerCtlgIdxSystem files the rows]
 *
 * THROUGH THE LANE JOURNAL (ARCH_ASE_SCHEDULE 6.1a)
 *
 * The row components a sound catalog lays, the emptying of the four buffer storages and the destroy of a faulty
 * catalog's rows go through the journal of the lane. In the start they apply at once, as before; in a pass whose tick
 * judges rows laid after the start they apply at the end of the level, so the system changes no storage during the
 * pass and shares its level with the other systems of Initialization. The destroy of a faulty catalog takes the range
 * as it stands at the call: every row judged goes, never a half catalog.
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
#include <ase/player/systems/initialization/player_ctlg_jdg_sys.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// The buffer rows to judge and the row entities a sound catalog becomes
#include <ase/player/components/buffer/player_buf_ctlg_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_pin_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_rule_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_txt_comp.hpp>
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
// The O(1) index from a place (table, row name) to its row entity (Flyweight in ctx)
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// The lane journal: rows laid, buffers emptied and a faulty catalog destroyed at the level end (ARCH_ASE_SCHEDULE 6.1a)
#include <ase/ecs/journal.hpp>
// Range check and floor (Layer 0)
#include <ase/types/types.hpp>
#include <ase/math/math.hpp>
// Logging
#include <ase/log/log.hpp>

#include <entt/core/hashed_string.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (table and row names)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 * NO Views/Queries in helpers! Only pure math computation!
 */
namespace {

/**
 * Whether a number holds the rule its row carries: inside lo..hi, above lo where lo_open is 1, whole where whole is 1.
 * A protocol value that stays (a gait point, a state number, a serial type id) carries lo equal to hi: its number must
 * be exactly lo.
 */
bool holds_rule(float value, const PlayerBufCtlgRuleComponent& rule) {
    const bool inside = types::is_in_rng_f(value, rule.lo, rule.hi);
    const bool open_ok = rule.lo_open == 0.0f || value != rule.lo;
    const bool whole_ok = rule.whole == 0.0f || math::floor(value) == value;
    const bool exact_ok = rule.lo != rule.hi || value == rule.lo;
    return inside && open_ok && whole_ok && exact_ok;
}

/**
 * The reason that already stands, else the reason of this rule when it does not hold; the place of the first row that
 * broke a rule is kept for the log line of the refusal, so the warning names the row.
 */
const char* first_fault(const char* fault, bool holds, const char* reason, uint32_t place, uint32_t& bad) {
    const bool first = fault == nullptr && !holds;
    bad = first ? place : bad;
    return first ? reason : fault;
}

/** The number of a number row when it stands at the asked place (table and name); out keeps FloatNotFound else. */
void pick(float& out, const PlayerBufCtlgComponent& row, uint32_t table, uint32_t key) {
    const bool here = row.table_hash == table && row.key_hash == key;
    out = here ? row.value : out;
}

/** As pick, and the place of the row in the file, which the warning names when the order across rows breaks there. */
void pick_at(float& out, uint32_t& at, const PlayerBufCtlgComponent& row, uint32_t table, uint32_t key) {
    const bool here = row.table_hash == table && row.key_hash == key;
    at = here ? row.place : at;
    pick(out, row, table, key);
}

}  // namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgJdgSystem::on_start(ecs::Registry& registry) {
    log::debug("[PlayerCtlgJdgSystem] Started");

    // No buffer rows: the catalog was missing or refused as a whole (the reading said so once), or its rows stand
    auto buffer = registry.view<PlayerBufCtlgComponent>();
    if (buffer.empty()) {
        return;
    }
    auto journal = ecs::journal(registry);

    auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    index = index != nullptr ? index : &registry.ctx().emplace<PlayerCtlgIdxResourceManager>();
    const auto rows = static_cast<uint32_t>(buffer.size());
    const char* fault = nullptr;
    uint32_t bad = 0u;

    /* Every row stands once under its name in its table: the index finds each at its own entity, a second row under a
       filed place breaks the rule (a reader would get two answers). Which names there are is the file's, pinned by the
       schema data/player_catalog.schema.json; no constant repeats them. */
    for (auto [entity, row] : buffer.each()) {
        const uint32_t filed = index->get_row(row.table_hash, row.key_hash);
        const bool first = !types::is_val_entity(filed) || filed == static_cast<uint32_t>(entity);
        fault = first_fault(fault, first, "a row name stands twice in its table", row.place, bad);
        if (first) {
            index->store_row(row.table_hash, row.key_hash, static_cast<uint32_t>(entity));
        }
    }

    /* Every number row by the rule it carries, and the numbers the order across rows names, each taken from its place.
       Each starts as FloatNotFound: a place the file lacks keeps the sentinel and breaks the order below. */
    uint32_t kinds = 0u;
    const float none = ase::types::FloatNotFound;
    float walk = none, run = none, rush = none, still = none;
    float leg_min = none, leg_max = none, rest_min = none, rest_max = none, turn_min = none, turn_max = none;
    float id_off = none, id_len = none, x_off = none, z_off = none, speed_off = none, frame = none;
    float typ_spawn = none, typ_state = none, key_max = none, digit_max = none;
    float edge = none, rim = none, dry = none, deep = none;
    uint32_t at_gear = 0u, at_still = 0u, at_span = 0u, at_frame = 0u, at_typ = 0u, at_key = 0u, at_rim = 0u, at_dry = 0u;
    for (auto [entity, row, pin, rule] :
         registry.view<PlayerBufCtlgComponent, PlayerBufCtlgPinComponent, PlayerBufCtlgRuleComponent>().each()) {
        (void)entity;
        ++kinds;
        fault = first_fault(fault, row.found == PLY_CTLG_FLD_NUM_ALL,
                            "a number place lacks its row, its name, its number or the bound the schema sets", row.place,
                            bad);
        fault = first_fault(fault, row.key_hash == pin.key_hash, "a number row does not carry the name of its place",
                            row.place, bad);
        fault = first_fault(fault, holds_rule(row.value, rule), "a number does not hold the rule of its row", row.place,
                            bad);
        pick(walk, row, "movement_gears"_hs, "walk_mps"_hs);
        pick_at(run, at_gear, row, "movement_gears"_hs, "run_mps"_hs);
        pick(rush, row, "movement_gears"_hs, "rush_mps"_hs);
        pick_at(still, at_still, row, "movement_gears"_hs, "min_speed"_hs);
        pick(leg_min, row, "roam_journey"_hs, "leg_min"_hs);
        pick_at(leg_max, at_span, row, "roam_journey"_hs, "leg_max"_hs);
        pick(rest_min, row, "roam_journey"_hs, "rest_min"_hs);
        pick(rest_max, row, "roam_journey"_hs, "rest_max"_hs);
        pick(turn_min, row, "roam_journey"_hs, "turn_min"_hs);
        pick(turn_max, row, "roam_journey"_hs, "turn_max"_hs);
        pick(id_off, row, "spawn_wire"_hs, "player_id_off"_hs);
        pick(id_len, row, "spawn_wire"_hs, "player_id_len"_hs);
        pick_at(x_off, at_frame, row, "spawn_wire"_hs, "x_off"_hs);
        pick(z_off, row, "spawn_wire"_hs, "z_off"_hs);
        pick(speed_off, row, "spawn_wire"_hs, "speed_off"_hs);
        pick(frame, row, "spawn_wire"_hs, "frame_size"_hs);
        pick(typ_spawn, row, "spawn_wire"_hs, "serial_typ_spawn"_hs);
        pick_at(typ_state, at_typ, row, "spawn_wire"_hs, "serial_typ_state"_hs);
        pick_at(key_max, at_key, row, "session_index"_hs, "key_max"_hs);
        pick(digit_max, row, "session_index"_hs, "digit_max"_hs);
        pick(edge, row, "area_and_water"_hs, "area_edge_m"_hs);
        pick_at(rim, at_rim, row, "area_and_water"_hs, "area_rim_m"_hs);
        pick_at(dry, at_dry, row, "area_and_water"_hs, "water_dry"_hs);
        pick(deep, row, "area_and_water"_hs, "water_depth_max"_hs);
    }
    // Every text row carries the name of its place and the fixed text the schema pins there
    for (auto [entity, row, pin, txt] :
         registry.view<PlayerBufCtlgComponent, PlayerBufCtlgPinComponent, PlayerBufCtlgTxtComponent>().each()) {
        (void)entity;
        ++kinds;
        fault = first_fault(fault, row.found == PLY_CTLG_FLD_TXT_ALL && txt.text_hash != 0u,
                            "a text place lacks its row, its name or its text", row.place, bad);
        fault = first_fault(fault, row.key_hash == pin.key_hash && txt.text_hash == pin.text_hash,
                            "a text row does not carry the name or the fixed text of its place", row.place, bad);
    }
    // Every row stands at a place the schema names, as a number row or a text row, never both and never neither
    fault = first_fault(fault, kinds == rows, "a row stands at no place of the schema, or is no number and no text row",
                        rows, bad);

    const auto field = static_cast<float>(PLY_CTLG_FLOAT_BYTES);
    using ase::types::is_val_float;
    const bool named = is_val_float(walk) && is_val_float(run) && is_val_float(rush) && is_val_float(still) &&
                       is_val_float(leg_min) && is_val_float(leg_max) && is_val_float(rest_min) &&
                       is_val_float(rest_max) && is_val_float(turn_min) && is_val_float(turn_max) &&
                       is_val_float(id_off) && is_val_float(id_len) && is_val_float(x_off) && is_val_float(z_off) &&
                       is_val_float(speed_off) && is_val_float(frame) && is_val_float(typ_spawn) &&
                       is_val_float(typ_state) && is_val_float(key_max) && is_val_float(digit_max) &&
                       is_val_float(edge) && is_val_float(rim) && is_val_float(dry) && is_val_float(deep);
    fault = first_fault(fault, named, "the catalog lacks a row the order across rows names", rows, bad);
    fault = first_fault(fault, walk < run && run < rush, "the gears are not in the order walk below run below rush",
                        at_gear, bad);
    fault = first_fault(fault, still < walk, "the stand speed is not below the walk gear", at_still, bad);
    fault = first_fault(fault, leg_min < leg_max && rest_min < rest_max && turn_min < turn_max,
                        "a span of the journey does not rise from its minimum to its maximum", at_span, bad);
    fault = first_fault(fault,
                        x_off == id_off + id_len && z_off == x_off + field && speed_off == z_off + field &&
                            frame == speed_off + field,
                        "the fields of the spawn frame do not follow one another without a gap", at_frame, bad);
    fault = first_fault(fault, typ_spawn != typ_state, "the serial type ids of spawn and state are the same", at_typ,
                        bad);
    fault = first_fault(fault, key_max >= static_cast<float>(PLY_CTLG_SESS_KEY_PREFIX_LEN) + digit_max + 1.0f,
                        "the session key has no room for its prefix, its digits and the end", at_key, bad);
    fault = first_fault(fault, rim < edge, "the rim band is not inside the area margin", at_rim, bad);
    fault = first_fault(fault, dry < deep, "the dry depth is not below the deepest water", at_dry, bad);

    /* A faulty catalog is said once, naming the place of the first row that broke a rule, and lays no row, never a
       half catalog: every buffer row goes in ONE journal destroy over the view's own iterators, which copies the range
       at the call, and the index, which names only those rows, is emptied with them. */
    if (fault != nullptr) {
        log::warn(log::WRN::CAT::VALUE_INVALID, "PlayerCtlgJdgSystem", fault, static_cast<float>(bad));
        journal.destroy(buffer.begin(), buffer.end());
        index->clear_all();
        return;
    }

    // A sound catalog: every buffer row becomes its row entity on the same entity, then the buffer storages are emptied
    for (auto [entity, row, rule] : registry.view<PlayerBufCtlgComponent, PlayerBufCtlgRuleComponent>().each()) {
        (void)rule;
        PlayerDatNumComponent laid{};
        laid.table_hash = row.table_hash;
        laid.key_hash = row.key_hash;
        laid.value = row.value;
        journal.emplace(entity, laid);
    }
    for (auto [entity, row, txt] : registry.view<PlayerBufCtlgComponent, PlayerBufCtlgTxtComponent>().each()) {
        PlayerDatTxtComponent laid{};
        laid.table_hash = row.table_hash;
        laid.key_hash = row.key_hash;
        laid.text_hash = txt.text_hash;
        laid.word = txt.word;
        journal.emplace(entity, laid);
    }
    journal.clear<PlayerBufCtlgPinComponent>();
    journal.clear<PlayerBufCtlgRuleComponent>();
    journal.clear<PlayerBufCtlgTxtComponent>();
    journal.clear<PlayerBufCtlgComponent>();
    log::info("[PlayerCtlgJdgSystem] {} catalog rows judged sound and laid", rows);
}

void PlayerCtlgJdgSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    // Rows PlayerIniSystem laid after the start, once it found living room, are judged in the first pass that sees them
    if (!registry.view<PlayerBufCtlgComponent>().empty()) {
        on_start(registry);
    }
}

void PlayerCtlgJdgSystem::on_stop(ecs::Registry& registry) {
    (void)registry;
    log::debug("[PlayerCtlgJdgSystem] Stopped");
    // The judgment holds no state of its own: buffer rows and row entities belong to PlayerIniSystem, which takes its
    // own away in its stop.
}

}  // namespace ase::player
