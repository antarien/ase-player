/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctlg_pin_sys.cpp
 * @brief       PlayerCtlgPinSystem - read the schema of the player catalog and pin every place of the read rows
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state/lifecycle/initialization
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       Player Presence Steward (PLAYPRESTE)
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
 *   [PlayerIniSystem laid one buffer row per catalog row]
 *          │
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtlgPinSystem           │
 *   │                                             │
 *   │  READS:  data/player_catalog.schema.json    │
 *   │  WRITES: PlayerBufCtlgPinComponent and      │
 *   │    PlayerBufCtlgRuleComponent (number) or   │
 *   │    PlayerBufCtlgTxtComponent (text) on the  │
 *   │    row of every place the schema names      │
 *   └─────────────────────────────────────────────┘
 *          │
 *          ▼
 *   [PlayerCtlgJdgSystem judges the rows whole]
 *
 * HUB Pattern (ARCH_ASE_HUB_HS)
 *
 * READS (from Hub):  (none; the file edge hub::read_data_file only reads the schema file)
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
#include <ase/player/systems/initialization/player_ctlg_pin_sys.hpp>
// types.hpp for constants (NO magic numbers!)
#include <ase/player/types.hpp>
// The buffer rows to pin, and the arena of the file bytes
#include <ase/player/components/buffer/player_buf_ctlg_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_pin_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_rule_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_txt_comp.hpp>
#include <ase/player/components/buffer/player_buf_ctlg_arna_comp.hpp>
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
using namespace entt::literals;  // For "_hs hashed strings (field names of the schema)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 * NO Views/Queries in helpers! Only pure math computation!
 */
namespace {

/* What stands here is the pure reading of the schema: no registry, no entity, only its flattened records. ase-serial
   lays a field whose value is an object or an array as a named leaf whose val_u32 is the index of the node it opens; an
   item of an array is a node under the array with its index in arr_idx. */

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

/** Hash of the field name of a node (the key is a fixed array: hash the text, never the array). */
uint32_t key_hash(const serial::SerialDesNod& nod) {
    return static_cast<uint32_t>(entt::hashed_string::value(static_cast<const char*>(nod.key)));
}

/** Hash of the string value of a node. */
uint32_t str_hash(const serial::SerialDesNod& nod) {
    return static_cast<uint32_t>(entt::hashed_string::value(static_cast<const char*>(nod.val_str)));
}

/** The leaf named name under the object node parent, or SERIAL_DES_NOD_NO_PAR. */
uint32_t leaf_of(const Nodes& nodes, uint32_t parent, uint32_t name) {
    const auto count = static_cast<uint32_t>(nodes.size());
    for (uint32_t i = parent + 1u; parent != serial::SERIAL_DES_NOD_NO_PAR && i < count; ++i) {
        if (nodes[i].nod_knd == serial::SERIAL_DES_NOD_KND_VAL && nodes[i].par_idx == parent &&
            key_hash(nodes[i]) == name) {
            return i;
        }
    }
    return serial::SERIAL_DES_NOD_NO_PAR;
}

/** The object or array the field named name of the object node parent opens, or SERIAL_DES_NOD_NO_PAR. */
uint32_t opened_by(const Nodes& nodes, uint32_t parent, uint32_t name) {
    const uint32_t leaf = leaf_of(nodes, parent, name);
    const bool opens = leaf != serial::SERIAL_DES_NOD_NO_PAR && (nodes[leaf].fld_typ == serial::SERIAL_FLD_TYP_OBJ ||
                                                                 nodes[leaf].fld_typ == serial::SERIAL_FLD_TYP_ARR);
    return opens ? nodes[leaf].val_u32 : serial::SERIAL_DES_NOD_NO_PAR;
}

/** The object item at position place of the array node arr, or SERIAL_DES_NOD_NO_PAR. */
uint32_t item_of(const Nodes& nodes, uint32_t arr, uint32_t place) {
    const auto count = static_cast<uint32_t>(nodes.size());
    for (uint32_t i = arr + 1u; arr != serial::SERIAL_DES_NOD_NO_PAR && i < count; ++i) {
        if (nodes[i].nod_knd == serial::SERIAL_DES_NOD_KND_OBJ && nodes[i].par_idx == arr &&
            nodes[i].arr_idx == place) {
            return i;
        }
    }
    return serial::SERIAL_DES_NOD_NO_PAR;
}

/** How many items the array node arr holds; 0 for no array. */
uint32_t items_of(const Nodes& nodes, uint32_t arr) {
    return arr == serial::SERIAL_DES_NOD_NO_PAR ? 0u : nodes[arr].chd_cnt;
}

/** The number of the leaf named name under the object node spec, with its bit when it stands. */
void spec_number(const Nodes& nodes, uint32_t spec, uint32_t name, float& out, uint32_t& found, uint32_t bit) {
    const uint32_t leaf = leaf_of(nodes, spec, name);
    float num = 0.0f;
    const bool here = leaf != serial::SERIAL_DES_NOD_NO_PAR && nod_number(nodes[leaf], num);
    out = here ? num : out;
    found |= here ? bit : 0u;
}

/**
 * The bound a schema value spec sets for a number place: const gives lo and hi alike, exclusiveMinimum gives lo with
 * lo_open 1, minimum gives lo, maximum gives hi, type integer gives whole. Returns whether lo and hi both stand.
 */
bool spec_rule(const Nodes& nodes, uint32_t spec, PlayerBufCtlgRuleComponent& rule) {
    uint32_t found = 0u;
    float exact = 0.0f;
    spec_number(nodes, spec, "minimum"_hs, rule.lo, found, PLY_CTLG_SPEC_LO);
    spec_number(nodes, spec, "exclusiveMinimum"_hs, rule.lo, found, PLY_CTLG_SPEC_LO_OPEN);
    spec_number(nodes, spec, "maximum"_hs, rule.hi, found, PLY_CTLG_SPEC_HI);
    spec_number(nodes, spec, "const"_hs, exact, found, PLY_CTLG_SPEC_EXACT);
    const bool fixed = (found & PLY_CTLG_SPEC_EXACT) != 0u;
    rule.lo = fixed ? exact : rule.lo;
    rule.hi = fixed ? exact : rule.hi;
    rule.lo_open = (found & PLY_CTLG_SPEC_LO_OPEN) != 0u && !fixed ? 1.0f : 0.0f;
    const uint32_t type = leaf_of(nodes, spec, "type"_hs);
    rule.whole = type != serial::SERIAL_DES_NOD_NO_PAR && str_hash(nodes[type]) == "integer"_hs ? 1.0f : 0.0f;
    const bool low = (found & (PLY_CTLG_SPEC_LO | PLY_CTLG_SPEC_LO_OPEN)) != 0u;
    return fixed || (low && (found & PLY_CTLG_SPEC_HI) != 0u);
}

/** The hash of the const text under the field named name of the property object props, or 0. */
uint32_t spec_text(const Nodes& nodes, uint32_t props, uint32_t name) {
    const uint32_t leaf = leaf_of(nodes, opened_by(nodes, props, name), "const"_hs);
    const bool text = leaf != serial::SERIAL_DES_NOD_NO_PAR && nodes[leaf].fld_typ == serial::SERIAL_FLD_TYP_STR;
    return text ? str_hash(nodes[leaf]) : 0u;
}

/**
 * What the schema pins at one place (the object item of prefixItems): the name, the fixed text of a text place and the
 * bound of a number place. Sets PLY_CTLG_FLD_PIN when the place names its row, PLY_CTLG_FLD_RULE when a number place
 * carries its bound. Returns whether the place is a text place.
 */
bool read_place(const Nodes& schema, uint32_t place, PlayerBufCtlgComponent& row, PlayerBufCtlgPinComponent& pin,
                PlayerBufCtlgRuleComponent& rule) {
    const uint32_t props = opened_by(schema, place, "properties"_hs);
    pin.key_hash = spec_text(schema, props, "key"_hs);
    pin.text_hash = spec_text(schema, props, "text"_hs);
    row.found |= pin.key_hash != 0u ? PLY_CTLG_FLD_PIN : 0u;
    const uint32_t value = opened_by(schema, props, "value"_hs);
    const bool bound = value != serial::SERIAL_DES_NOD_NO_PAR && spec_rule(schema, value, rule);
    row.found |= bound ? PLY_CTLG_FLD_RULE : 0u;
    return pin.text_hash != 0u;
}

/** Whether the schema node at i is a table: an object field of the properties object tables. */
bool schema_table(const Nodes& schema, uint32_t i, uint32_t tables) {
    return schema[i].nod_knd == serial::SERIAL_DES_NOD_KND_VAL && schema[i].par_idx == tables &&
           schema[i].fld_typ == serial::SERIAL_FLD_TYP_OBJ;
}

/** The parse of the schema text into flattened records (ase-serial: plain data, parent before child), pure. */
const char* parse_schema(const char* text, uint32_t len, Nodes& nodes) {
    const auto parsed = json::Json::parse(text, text + len, nullptr, false);
    if (parsed.is_discarded() || !parsed.is_object()) {
        return "player catalog schema is no JSON object";
    }
    if (serial::flatten_document(parsed, nodes) != serial::SerialDesFlatRes::Ok) {
        return "player catalog schema exceeds the bounds of the flattening pass";
    }
    return nullptr;
}

/**
 * Whether the live room of the entity storage holds a row for every place: the entity mask less free_list() is what
 * the storage can still hand out, and a create beyond it aborts in entity_at.
 */
bool room_for_places(uint32_t alive, uint32_t ceiling, uint32_t places) {
    return alive < ceiling && ceiling - alive > places;
}

}  // namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtlgPinSystem::on_start(ecs::Registry& registry) {
    log::debug("[PlayerCtlgPinSystem] Started");

    // Nothing to pin: no row was read yet, or the rows carry their pins already
    auto rows = registry.view<PlayerBufCtlgComponent>();
    if (rows.empty() || !registry.view<PlayerBufCtlgPinComponent>().empty()) {
        return;
    }

    /**
     * The schema data/player_catalog.schema.json is found at three places through the one file edge of the star
     * (hub::read_data_file, usecase:100358): the data root an embedding host names first, the build anchor
     * ASE_PLAYER_DATA_DIR second, PlyCtlgSchemaPath relative to the working directory third. Without it no row gets a
     * pin, and PlayerCtlgJdgSystem refuses the whole catalog.
     */
    auto& arena_buf = registry.ctx().emplace<PlayerBufCtlgArnaComponent>();
    alloc::Arena arena{arena_buf.data, sizeof(arena_buf.data)};
    const auto* data_root = registry.ctx().find<kernel::KernelStaDataRootComponent>();
    const bool host_root = data_root != nullptr && data_root->path[0] != '\0';
    const char* anchored = nullptr;
#ifdef ASE_PLAYER_DATA_DIR
    anchored = ASE_PLAYER_DATA_DIR "/player_catalog.schema.json";
#endif
    uint32_t len = 0;
    const char* text = hub::read_data_file(host_root ? data_root->path : nullptr, arena, anchored, PlyCtlgSchemaPath, len);
    if (text == nullptr) {
        log::error(log::ERR::CAT::RESOURCE_UNAVAIL, "PlayerCtlgPinSystem", "player_catalog_schema");
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }
    Nodes schema;
    const char* fault = parse_schema(text, len, schema);
    const uint32_t tables = fault == nullptr ? opened_by(schema, 0u, "properties"_hs) : serial::SERIAL_DES_NOD_NO_PAR;
    if (tables == serial::SERIAL_DES_NOD_NO_PAR) {
        log::warn(log::WRN::CAT::VALUE_INVALID, "PlayerCtlgPinSystem",
                  fault != nullptr ? fault : "player catalog schema names no table", static_cast<float>(len));
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }

    // Every place of every table the schema names; the room must hold a row of its own for each the catalog lacks
    const auto count = static_cast<uint32_t>(schema.size());
    uint32_t places = 0u;
    for (uint32_t i = 0; i < count; ++i) {
        places += schema_table(schema, i, tables) ? items_of(schema, opened_by(schema, schema[i].val_u32, "prefixItems"_hs)) : 0u;
    }
    const auto alive = static_cast<uint32_t>(registry.storage<ecs::Entity>().free_list());
    const auto ceiling = static_cast<uint32_t>(entt::entt_traits<ecs::Entity>::entity_mask);
    if (!room_for_places(alive, ceiling, places)) {
        log::warn(log::WRN::CAT::CAPACITY_REACHED, "PlayerCtlgPinSystem", "entity_mask", static_cast<float>(alive),
                  static_cast<float>(ceiling));
        registry.ctx().erase<PlayerBufCtlgArnaComponent>();
        return;
    }

    /* Each place pins the row the catalog carries there (same table, same position); a place the catalog lacks gets a
       row of its own without fields. A number place carries its bound, a text place the text the catalog row holds. */
    for (uint32_t i = 0; i < count; ++i) {
        if (!schema_table(schema, i, tables)) {
            continue;
        }
        const uint32_t name = key_hash(schema[i]);
        const uint32_t pinned = opened_by(schema, schema[i].val_u32, "prefixItems"_hs);
        const uint32_t here = items_of(schema, pinned);
        for (uint32_t place = 0; place < here; ++place) {
            auto at = static_cast<ecs::Entity>(entt::null);
            for (auto [entity, row] : rows.each()) {
                at = row.table_hash == name && row.place == place ? entity : at;
            }
            if (at == static_cast<ecs::Entity>(entt::null)) {
                at = registry.create();
                auto& fresh = registry.emplace<PlayerBufCtlgComponent>(at);
                fresh.table_hash = name;
                fresh.place = place;
            }
            auto& row = registry.get<PlayerBufCtlgComponent>(at);
            PlayerBufCtlgPinComponent pin{};
            PlayerBufCtlgRuleComponent rule{};
            const bool text_place = read_place(schema, item_of(schema, pinned, place), row, pin, rule);
            registry.emplace_or_replace<PlayerBufCtlgPinComponent>(at, pin);
            if (text_place) {
                (void)registry.get_or_emplace<PlayerBufCtlgTxtComponent>(at);
            } else {
                registry.emplace_or_replace<PlayerBufCtlgRuleComponent>(at, rule);
            }
        }
    }
    log::info("[PlayerCtlgPinSystem] schema {} read ({} bytes), {} places pinned", PlyCtlgSchemaPath, len, places);
    // The text is not kept: the pins hold what the schema said
    registry.ctx().erase<PlayerBufCtlgArnaComponent>();
}

void PlayerCtlgPinSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    // Rows PlayerIniSystem laid after the start, once it found living room, are pinned in the first pass that sees them
    if (!registry.view<PlayerBufCtlgComponent>().empty() && registry.view<PlayerBufCtlgPinComponent>().empty()) {
        on_start(registry);
    }
}

void PlayerCtlgPinSystem::on_stop(ecs::Registry& registry) {
    (void)registry;
    log::debug("[PlayerCtlgPinSystem] Stopped");
    // The pins hold no state of their own: they sit on the buffer rows of PlayerIniSystem, which takes them away in its
    // stop, and the judgment empties their storage once the catalog is laid.
}

}  // namespace ase::player
