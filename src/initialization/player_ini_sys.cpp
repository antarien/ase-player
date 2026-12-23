/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ini_sys.cpp
 * @brief       PlayerIniSystem - reads data/player_catalog.json at the start and lays one buffer row per catalog row
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    action/creation/make
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.02.00003 [refine]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [ase-kernel starts the module]
 *          │
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerIniSystem               │
 *   │                                             │
 *   │  READS:  data/player_catalog.json           │
 *   │  WRITES: one buffer row entity per row:     │
 *   │    PlayerBufCtlgComponent, with             │
 *   │    PlayerBufCtlgTxtComponent on a text row  │
 *   └─────────────────────────────────────────────┘
 *          │
 *          ▼
 *   [PlayerCtlgPinSystem pins every place, PlayerCtlgJdgSystem judges the rows whole]
 *
 * HUB Pattern (ARCH_ASE_HUB_HS)
 *
 * READS (from Hub):  (none; the file edge hub::read_data_file only reads the catalog file)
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
#include <ase/player/systems/initialization/player_ini_sys.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// The buffer rows the reading lays, and the row entities of a laid catalog
#include <ase/player/components/buffer/player_buf_ctlg_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_txt_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_arna_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_wait_comp.hpp>
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
// The catalog index in ctx: it holds the characters of every catalog text under its hash
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
// Arena for the file bytes (Layer 0)
#include <ase/alloc/arena.hpp>
// The star's one door - it carries the file edge of the units (hub::read_data_file)
#include <ase/hub/api.hpp>
// The data root an embedding host names - header-only, no kernel symbol
#include <ase/kernel/components/core/state/kernel_sta_data_root_comp.hpp>
// The pure flattening pass of ase-serial and the parse of the text (Layer 0/1)
#include <ase/serial/serial_des_flat.hpp>
#include <ase/json/json.hpp>
#include <ase/containers/vector.hpp>
// Logging
#include <ase/log/log.hpp>

#include <entt/core/hashed_string.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (field names)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 * NO Views/Queries in helpers! Only pure math computation!
 */
namespace {

/* What stands here is the pure reading of the catalog: no registry, no entity, only the text and its flattened records.
   Which field of a row lands where follows the field name the file gives it. Which tables there are and how many rows
   each holds is what the file says; the places, names, fixed texts and bounds are the schema's (PlayerCtlgPinSystem),
   and whether a row is sound is the judge's matter (PlayerCtlgJdgSystem). */

namespace serial = ase::serial;
using Nodes = containers::Vector<serial::SerialDesNod>;

/** The number a flattened leaf carries, whichever slot the serial pass filed it in; false for a non-number. */
bool nod_number(const serial::SerialDesNod& nod, float& out) {
    if (nod.fld_typ == serial::SERIAL_FLD_TYP_U8) { out = static_cast<float>(nod.val_u8); return true; }
    if (nod.fld_typ == serial::SERIAL_FLD_TYP_U16) { out = static_cast<float>(nod.val_u16); return true; }
    if (nod.fld_typ == serial::SERIAL_FLD_TYP_U32) { out = static_cast<float>(nod.val_u32); return true; }
    if (nod.fld_typ == serial::SERIAL_FLD_TYP_I32) { out = static_cast<float>(nod.val_i32); return true; }
    if (nod.fld_typ == serial::SERIAL_FLD_TYP_F32) { out = nod.val_f32; return true; }
    return false;
}

/** Hash of a text (the names of the file and the catalog texts hash alike). */
uint32_t text_hash(const char* text) {
    return static_cast<uint32_t>(entt::hashed_string::value(text));
}

/** Hash of the field name of a node (the key is a fixed array: hash the text, never the array). */
uint32_t key_hash(const serial::SerialDesNod& nod) {
    return text_hash(static_cast<const char*>(nod.key));
}

/** Hash of the string value of a node. */
uint32_t str_hash(const serial::SerialDesNod& nod) {
    return text_hash(static_cast<const char*>(nod.val_str));
}

/** One field of a number row: the name under "key" and the number under "value". */
void number_field(PlayerBufCtlgComponent& row, const serial::SerialDesNod& nod) {
    const uint32_t key = key_hash(nod);
    const bool name = key == "key"_hs && nod.fld_typ == serial::SERIAL_FLD_TYP_STR && nod.str_len > 0u;
    float num = 0.0f;
    const bool number = key == "value"_hs && nod_number(nod, num);
    row.key_hash = name ? str_hash(nod) : row.key_hash;
    row.value = number ? num : row.value;
    row.found |= (name ? PLY_CTLG_FLD_KEY : 0u) | (number ? PLY_CTLG_FLD_VAL : 0u);
}

/** The value of one hexadecimal digit, or PLR_CTLG_HEX_NONE for a character that is none. */
uint32_t hex_digit(char c) {
    const bool num = c >= '0' && c <= '9';
    const bool low = c >= 'a' && c <= 'f';
    const bool up = c >= 'A' && c <= 'F';
    const uint32_t base = num ? static_cast<uint32_t>('0') : low ? static_cast<uint32_t>('a') : static_cast<uint32_t>('A');
    const uint32_t offset = num ? 0u : PLR_CTLG_HEX_LETTER;
    return num || low || up ? static_cast<uint32_t>(c) - base + offset : PLR_CTLG_HEX_NONE;
}

/**
 * The word a text "0x" plus one to eight hexadecimal digits stands for (the mixer words of the walker draw exceed what
 * a float carries exactly, so the catalog writes them as text); 0 for any other text.
 */
uint32_t hex_word(const serial::SerialDesNod& nod) {
    const bool prefixed = nod.str_len > PLR_CTLG_HEX_PREFIX && nod.val_str[0] == '0' &&
                          (nod.val_str[1] == 'x' || nod.val_str[1] == 'X');
    const uint32_t digits = prefixed ? nod.str_len - PLR_CTLG_HEX_PREFIX : 0u;
    uint32_t word = 0u;
    bool sound = prefixed && digits <= PLR_CTLG_HEX_DIGITS;
    for (uint32_t i = PLR_CTLG_HEX_PREFIX; sound && i < nod.str_len; ++i) {
        const uint32_t digit = hex_digit(nod.val_str[i]);
        sound = digit != PLR_CTLG_HEX_NONE;
        word = sound ? (word << PLR_CTLG_HEX_SHIFT) | digit : 0u;
    }
    return sound ? word : 0u;
}

/** One field of a text row: the catalog text under "text" (never an empty one); the name goes through number_field. */
void text_field(PlayerBufCtlgComponent& row, PlayerBufCtlgTxtComponent& txt, PlayerCtlgIdxResourceManager& index,
                const serial::SerialDesNod& nod) {
    const bool text = key_hash(nod) == "text"_hs && nod.fld_typ == serial::SERIAL_FLD_TYP_STR && nod.str_len > 0u &&
                      nod.val_str[0] != '\0';
    txt.text_hash = text ? str_hash(nod) : txt.text_hash;
    txt.word = text ? hex_word(nod) : txt.word;
    // The characters go to the catalog index under their hash (a reader that writes the text out, the seat prefix of a
    // player id, takes them there); the row carries only the hash. A faulty catalog empties the index again.
    if (text) {
        index.store_text(txt.text_hash, nod.val_str, nod.str_len);
    }
    row.found |= text ? PLY_CTLG_FLD_TXT : 0u;
}

/** Whether the node at i is a row: an object item of a top-level table, whose array hangs on the root (index 0). */
bool table_row(const Nodes& nodes, uint32_t i) {
    const auto& nod = nodes[i];
    return nod.nod_knd == serial::SERIAL_DES_NOD_KND_OBJ && nod.par_idx != serial::SERIAL_DES_NOD_NO_PAR &&
           nodes[nod.par_idx].nod_knd == serial::SERIAL_DES_NOD_KND_ARR && nodes[nod.par_idx].par_idx == 0u;
}

/** Whether the row object at obj carries a field "text": it is a text row. */
bool text_row(const Nodes& nodes, uint32_t obj) {
    const auto count = static_cast<uint32_t>(nodes.size());
    bool text = false;
    for (uint32_t i = obj + 1u; i < count; ++i) {
        text = text || (nodes[i].nod_knd == serial::SERIAL_DES_NOD_KND_VAL && nodes[i].par_idx == obj &&
                        key_hash(nodes[i]) == "text"_hs);
    }
    return text;
}

/** The parse of the catalog text into flattened records (ase-serial: plain data, parent before child), pure. */
const char* parse_catalog(const char* text, uint32_t len, Nodes& nodes, uint32_t& rows) {
    rows = 0u;
    const auto parsed = json::Json::parse(text, text + len, nullptr, false);
    if (parsed.is_discarded() || !parsed.is_object()) {
        return "player catalog is no JSON object";
    }
    if (serial::flatten_document(parsed, nodes) != serial::SerialDesFlatRes::Ok) {
        return "player catalog exceeds the bounds of the flattening pass";
    }
    const auto count = static_cast<uint32_t>(nodes.size());
    for (uint32_t i = 0; i < count; ++i) {
        rows += table_row(nodes, i) ? 1u : 0u;
    }
    return rows > 0u ? nullptr : "player catalog holds no row";
}

/**
 * Whether the live room of the entity storage holds every row of the catalog: the entity mask less free_list() is what
 * the storage can still hand out, and a create beyond it aborts in entity_at.
 */
bool room_for_rows(uint32_t alive, uint32_t ceiling, uint32_t rows) {
    return alive < ceiling && ceiling - alive > rows;
}

}  // namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerIniSystem::on_start(ecs::Registry& registry) {
    log::debug("[PlayerIniSystem] Started");

    auto* wait = registry.ctx().find<PlayerBufCtlgWaitComponent>();
    if (wait == nullptr) {
        wait = &registry.ctx().emplace<PlayerBufCtlgWaitComponent>();
    }

    // A second start finds the rows in place, laid or waiting for their judgment: two rows per name never stand
    if (!registry.view<PlayerDatNumComponent>().empty() || !registry.view<PlayerDatTxtComponent>().empty() ||
        !registry.view<PlayerBufCtlgComponent>().empty()) {
        wait->waiting = 0u;
        log::debug("[PlayerIniSystem] Catalog already laid");
        return;
    }

    /**
     * The catalog data/player_catalog.json is found at three places through the one file edge of the star
     * (hub::read_data_file, usecase:100358): the data root an embedding host names first, the build anchor
     * ASE_PLAYER_DATA_DIR second, PlyCtlgPath relative to the working directory third. The text is parsed by
     * ase-serial's pure flattening pass; PlayerCtlgJdgSystem judges the rows whole before the first row entity exists.
     */
    auto& arena_buf = registry.ctx().emplace<PlayerBufCtlgArnaComponent>();
    alloc::Arena arena{arena_buf.data, sizeof(arena_buf.data)};
    const auto* data_root = registry.ctx().find<kernel::KernelStaDataRootComponent>();
    const bool host_root = data_root != nullptr && data_root->path[0] != '\0';
    const char* anchored = nullptr;
#ifdef ASE_PLAYER_DATA_DIR
    anchored = ASE_PLAYER_DATA_DIR "/player_catalog.json";
#endif
    uint32_t len = 0;
    char* json_ptr = hub::read_data_file(host_root ? data_root->path : nullptr, arena, anchored, PlyCtlgPath, len);
    if (json_ptr == nullptr) {
        /** A MISSING CATALOG IS SAID OUT LOUD: no row is laid. */
        log::error(log::ERR::CAT::RESOURCE_UNAVAIL, "PlayerIniSystem", "player_catalog");
        wait->waiting = 0u;
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }

    Nodes nodes;
    uint32_t rows = 0u;
    const char* fault = parse_catalog(json_ptr, len, nodes, rows);
    if (fault != nullptr) {
        // A file that is no catalog is said once, never in every tick
        log::warn(log::WRN::CAT::VALUE_INVALID, "PlayerIniSystem", fault, static_cast<float>(len));
        wait->waiting = 0u;
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }

    /* The rows are laid only into living room. Without room nothing is laid, and tick reads the catalog in the first
       pass that finds room for all of them. */
    const auto alive = static_cast<uint32_t>(registry.storage<ecs::Entity>().free_list());
    const auto ceiling = static_cast<uint32_t>(entt::entt_traits<ecs::Entity>::entity_mask);
    if (!room_for_rows(alive, ceiling, rows)) {
        if (wait->waiting == 0u) {
            log::warn(log::WRN::CAT::CAPACITY_REACHED, "PlayerIniSystem", "entity_mask", static_cast<float>(alive),
                      static_cast<float>(ceiling));
        }
        wait->waiting = 1u;
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }
    wait->waiting = 0u;

    // One buffer entity per row, under the hash of its table (the name of the array it stands in) and its place in it
    auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    index = index != nullptr ? index : &registry.ctx().emplace<PlayerCtlgIdxResourceManager>();
    const auto count = static_cast<uint32_t>(nodes.size());
    for (uint32_t obj = 0; obj < count; ++obj) {
        if (!table_row(nodes, obj)) {
            continue;
        }
        const auto entity = registry.create();
        auto& row = registry.emplace<PlayerBufCtlgComponent>(entity);
        row.table_hash = key_hash(nodes[nodes[obj].par_idx]);
        row.place = nodes[obj].arr_idx;
        auto* txt = text_row(nodes, obj) ? &registry.emplace<PlayerBufCtlgTxtComponent>(entity) : nullptr;
        for (uint32_t i = obj + 1u; i < count; ++i) {
            const auto& nod = nodes[i];
            if (nod.nod_knd != serial::SERIAL_DES_NOD_KND_VAL || nod.par_idx != obj) {
                continue;
            }
            number_field(row, nod);
            if (txt != nullptr) {
                text_field(row, *txt, *index, nod);
            }
        }
    }
    log::info("[PlayerIniSystem] catalog {} read ({} bytes, host data root: {}), {} rows laid for the judgment",
              PlyCtlgPath, len, host_root ? "yes" : "no", rows);
    // The text is not kept: the buffer rows hold what the file said
    registry.ctx().erase<PlayerBufCtlgArnaComponent>();
}

void PlayerIniSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * The one running duty is the start the live room refused: the catalog rows are laid in the first pass with room
     * for all of them. A catalog once read, sound or faulty, is never read again here.
     */
    const auto* wait = registry.ctx().find<PlayerBufCtlgWaitComponent>();
    if (wait != nullptr && wait->waiting != 0u) {
        on_start(registry);
    }
}

void PlayerIniSystem::on_stop(ecs::Registry& registry) {
    log::debug("[PlayerIniSystem] Stopped");

    /**
     * Cleanup: Destroy the catalog rows in ONE batch per kind, buffer rows a judgment never reached included: the rows
     * live as long as the start that laid them, so a restart reads the catalog anew.
     */
    auto num_view = registry.view<PlayerDatNumComponent>();
    auto txt_view = registry.view<PlayerDatTxtComponent>();
    auto buf_view = registry.view<PlayerBufCtlgComponent>();
    const uint32_t rows = static_cast<uint32_t>(num_view.size() + txt_view.size() + buf_view.size());
    registry.destroy(num_view.begin(), num_view.end());
    registry.destroy(txt_view.begin(), txt_view.end());
    registry.destroy(buf_view.begin(), buf_view.end());
    registry.ctx().erase<PlayerBufCtlgWaitComponent>();
    if (rows > 0u) {
        log::info("[PlayerIniSystem] Destroyed {} catalog row(s)", rows);
    }
}

}  // namespace ase::player
