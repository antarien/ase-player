/**
 * ASE MODULE ACCEPTANCE TEST - THE START OF ASE-PLAYER, JUDGED BY ITS CRITERIA AS DATA
 *
 * @file        test_player_acceptance.cpp
 * @design      DSGN_016
 * @brief       Runs every acceptance criterion of ase-player over the start of its manager at a full live room
 * @description The acceptance criteria of ase-player live as data in modules/ase-player/acceptance/, one file each
 *              (shared/ase-tests/include/ase/tests/acceptance_criterion.hpp names the form). This program holds no
 *              criterion of its own; it holds the scenarios a criterion can name and hands them to judge_unit of the
 *              acceptance kernel: the criterion as written must hold, its counter probe must break it, and every
 *              parameter set RapidCheck draws from its ranges must hold as well.
 *
 *              THE SCENARIO manager_space_full (register T0711) fills a registry to its entity mask but for the
 *              criterion's live_room places, starts PlayerLifeSpwnSystem, runs its passes and records the entities
 *              they created; the stop runs after the count. A create at the mask aborts in entity_at, and the
 *              verdict written red before the run stays red.
 *
 *              THE SCENARIO gait_pace (PLAN_ASE_VIVARIUM_LANDSCAPE step 3 point 3) gives one figure a whole stick
 *              forward (forward), the sprint level of its gait (sprint, 0 walks, 1 runs), the rush level above it
 *              (rush, 0 runs, 1 rushes, PlayerInpExtComponent::inp_rush) and the camera yaw (yaw), loads the shipped
 *              catalog through the real chain and PlayerCtlgGearSynSystem onto a manager row (the gears are catalog
 *              rows, never a header copy), runs PlayerCtrlMovSystem once and records pace_miss: how far the speed of the wish it lays on
 *              PlayerStaVelWishComponent stands from expect_m_s, in metres per second. A parameter the criterion
 *              does not name stops the scenario with an empty trace.
 *
 *              THE SCENARIO player_class_catalog (AC-AVT-PLAYER-0005) starts PlayerIniSystem on a registry of its own over one
 *              variant of data/player_catalog.json (the shipped file, or a copy named by the host data root) and records
 *              catalog_miss: the places where the world differs from the catalog the loader was handed. The same program
 *              holds the doctest cases of the catalog: the shipped rows, the rows that follow a retuned file, every faulty
 *              variant laying no row, the stop and the restart, and every row of the shipped file standing in the world
 *              with its number and text hash (WRFL_ASE_CONSTANTS: a test reads the loaded catalog, never a header copy).
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    process/validation/check
 * @usecase     usecase:101396 - assure engine component quality
 * @actor       Engine Unit Test (ENGUTEST)
 * @created     2026-12-07
 * @modified    2026-12-12
 * @version     00.00.01.00006 [seed]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 */

#include <doctest/doctest.h>

#include <ase/player/systems/lifecycle/player_life_spwn_sys.hpp>
#include <ase/player/systems/control/player_ctrl_mov_sys.hpp>
#include <ase/player/components/input/player_inp_ext_comp.hpp>
#include <ase/player/components/input/player_inp_cam_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_comp.hpp>
#include <ase/player/components/state/player_sta_pos_comp.hpp>
#include <ase/player/components/state/player_sta_vel_wish_comp.hpp>
#include <ase/player/components/state/player_sta_phys_comp.hpp>
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/components/data/player_dat_txt_comp.hpp>
#include <ase/player/systems/initialization/player_ini_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_pin_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_jdg_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_idx_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_gear_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_roam_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_acc_syn_sys.hpp>
#include <ase/player/components/input/player_inp_ctlg_gear_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_band_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_mrgn_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_mix_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/types.hpp>
#include <ase/json/json.hpp>
#include <ase/kernel/components/core/state/kernel_sta_data_root_comp.hpp>

#include <ase/tests/acceptance_criterion.hpp>
#include <ase/tests/acceptance_measure.hpp>
#include <ase/tests/acceptance_property.hpp>

#include <entt/core/hashed_string.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace acc = ase::tests::acceptance;

namespace {

/** The catalog chain of the start on a registry: the reading, the pins of the schema, the judgment, the index. */
struct CatalogChain {
    ase::player::PlayerIniSystem ini;
    ase::player::PlayerCtlgPinSystem pin;
    ase::player::PlayerCtlgJdgSystem jdg;
    ase::player::PlayerCtlgIdxSystem idx;
    void start(ase::ecs::Registry& reg) {
        ini.on_start(reg);
        pin.on_start(reg);
        jdg.on_start(reg);
        idx.on_start(reg);
    }
    void tick(ase::ecs::Registry& reg) {
        ini.tick(reg, 1.0f);
        pin.tick(reg, 1.0f);
        jdg.tick(reg, 1.0f);
        idx.tick(reg, 1.0f);
    }
    void stop(ase::ecs::Registry& reg) {
        idx.on_stop(reg);
        jdg.on_stop(reg);
        pin.on_stop(reg);
        ini.on_stop(reg);
    }
};

/** The names gait_pace reads, every one required of the criterion. */
const std::vector<std::string>& gait_params() {
    static const std::vector<std::string> names = {"forward", "sprint", "rush", "yaw", "expect_m_s"};
    return names;
}

/**
 * THE SCENARIO gait_pace. One figure with the components PlayerCtrlMovSystem reads, its stick at forward, its sprint
 * level at sprint, its rush level at rush, the camera at yaw and no combat brake; one tick, then pace_miss: the length
 * of the horizontal wish against expect_m_s. THE COUNTER PROBE names a speed the gait no longer has (4 m/s walking,
 * 8 m/s running of the portrait build, 3.5 m/s for a rush the movement ignores), and the measure must fail on it.
 */
acc::Trace gait_pace(const std::vector<acc::Param>& params) {
    acc::Trace trace;
    for (const std::string& name : gait_params()) {
        if (std::isnan(acc::param_of(params, name))) {
            return trace;
        }
    }
    trace.dt = 1.0f;  // one sample per wish
    ase::ecs::Registry registry;
    // The gears and the gait scale are rows of the shipped catalog on the manager row: the real chain reads and
    // indexes data/player_catalog.json, PlayerCtlgGearSynSystem lays the rows the mover reads.
    registry.emplace<ase::player::PlayerMgrTag>(registry.create());
    CatalogChain chain;
    ase::player::PlayerCtlgGearSynSystem gears;
    chain.start(registry);
    gears.on_start(registry);
    chain.tick(registry);
    chain.tick(registry);
    gears.tick(registry, trace.dt);
    const auto figure = registry.create();
    auto& input = registry.emplace<ase::player::PlayerInpExtComponent>(figure);
    input.inp_fwd = acc::param_of(params, "forward");
    input.inp_sprint = acc::param_of(params, "sprint");
    input.inp_rush = acc::param_of(params, "rush");
    registry.emplace<ase::player::PlayerInpCamComponent>(figure).cam_yaw = acc::param_of(params, "yaw");
    registry.emplace<ase::player::PlayerInpCmbComponent>(figure);
    registry.emplace<ase::player::PlayerStaPosComponent>(figure);
    registry.emplace<ase::player::PlayerStaVelWishComponent>(figure);
    registry.emplace<ase::player::PlayerStaPhysComponent>(figure);
    ase::player::PlayerCtrlMovSystem movement;
    movement.on_start(registry);
    movement.tick(registry, trace.dt);
    movement.on_stop(registry);
    const auto& wish = registry.get<ase::player::PlayerStaVelWishComponent>(figure);
    const double speed = std::sqrt(static_cast<double>(wish.vx) * wish.vx + static_cast<double>(wish.vz) * wish.vz);
    gears.on_stop(registry);
    chain.stop(registry);
    acc::record(trace, "pace_miss",
                static_cast<float>(std::fabs(speed - static_cast<double>(acc::param_of(params, "expect_m_s")))));
    return trace;
}

/**
 * THE CATALOG (AC-AVT-PLAYER-0005, data/player_catalog.json)
 */

using CatJson = ase::json::Json;

/** What a variant does to the parsed catalog; every table it touches stands in the document (checked before). */
constexpr uint32_t CAT_K_NONE = 0u;       // the file as it ships
constexpr uint32_t CAT_K_SET = 1u;        // one or two numbers set
constexpr uint32_t CAT_K_RETUNE = 2u;     // six valid numbers changed
constexpr uint32_t CAT_K_DROP_ROW = 3u;   // the last row of a table removed
constexpr uint32_t CAT_K_NO_TABLE = 4u;   // a table removed
constexpr uint32_t CAT_K_DROP_VALUE = 5u; // the number of a row removed
constexpr uint32_t CAT_K_TEXT = 6u;       // the catalog text of a row set
constexpr uint32_t CAT_K_EXTRA_ROW = 7u;  // a table gets one row more
constexpr uint32_t CAT_K_SWAP_KEYS = 8u;  // the first two rows of a table swap their names
constexpr uint32_t CAT_K_ORDER = 9u;      // one or two numbers set inside their bounds, breaking the order across rows

/** One variant of the catalog the real loader is handed. */
struct CatVariant {
    uint32_t kind;
    const char* name;
    const char* table;
    const char* key;
    double number;
    const char* table2;
    const char* key2;
    double number2;
    const char* text;
};

/** The variants: 0 the shipped file, 1 the counter (walk speed -1), 2 a valid retuned copy, from 3 the faults. */
const CatVariant CAT_VARIANTS[] = {
    {CAT_K_NONE, "the shipped file", nullptr, nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "walk speed -1", "movement_gears", "walk_mps", -1, nullptr, nullptr, 0, nullptr},
    {CAT_K_RETUNE, "valid copy with six changed numbers", nullptr, nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_DROP_ROW, "last row of figure_body removed", "figure_body", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_NO_TABLE, "anticheat table missing", "anticheat", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_NO_TABLE, "figure_body table missing", "figure_body", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_NO_TABLE, "wire_names table missing", "wire_names", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_DROP_VALUE, "mass without a number", "figure_body", "mass_kg", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_TEXT, "empty mixer text", "roam_mix_words", "mix_leg", 0, nullptr, nullptr, 0, ""},
    {CAT_K_TEXT, "changed seed word", "roam_mix_words", "seed", 0, nullptr, nullptr, 0, "0x00000001"},
    {CAT_K_TEXT, "changed spawn channel", "wire_names", "channel_spawn", 0, nullptr, nullptr, 0, "player_spawns"},
    {CAT_K_TEXT, "changed seat prefix", "wire_names", "seat_prefix", 0, nullptr, nullptr, 0, "seat_"},
    {CAT_K_SET, "mass 0", "figure_body", "mass_kg", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "mass 501", "figure_body", "mass_kg", 501, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "fall speed 121", "figure_body", "fall_mps", 121, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "roughness 0", "figure_body", "rough_m", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "roughness 1.5", "figure_body", "rough_m", 1.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "walk speed 0", "movement_gears", "walk_mps", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "walk speed 3.1", "movement_gears", "walk_mps", 3.1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "run speed 5.1", "movement_gears", "run_mps", 5.1, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "walk above run", "movement_gears", "walk_mps", 3, "movement_gears", "run_mps", 2, nullptr},
    {CAT_K_SET, "rush 5.9", "movement_gears", "rush_mps", 5.9, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "rush 7.1", "movement_gears", "rush_mps", 7.1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "jump impulse 0", "movement_gears", "jump_impulse", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "air control 1.5", "movement_gears", "air_control", 1.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "turn rate 0", "movement_gears", "turn_rate", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "stand speed above walk", "movement_gears", "walk_mps", 0.5, "movement_gears", "min_speed", 0.6, nullptr},
    {CAT_K_SET, "gait run point 2.5", "gait_scale", "run", 2.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "gear midpoint 1.5", "gait_scale", "gear_midpoint", 1.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "shortest leg above longest", "roam_journey", "leg_min", 100, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "shortest rest above longest", "roam_journey", "rest_min", 50, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "largest course change 3.5", "roam_journey", "turn_max", 3.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "draw resolution 1.5", "roam_journey", "draw_resolution", 1.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "draw resolution 1", "roam_journey", "draw_resolution", 1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "defer batch 0", "roam_journey", "defer_batch_max", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "input engaged 2", "roam_journey", "input_engaged", 2, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "speed margin 0.5", "anticheat", "speed_margin", 0.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "action rate 0", "anticheat", "max_action_rate", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "flag set 1.5", "combat_restriction", "flag_set_min", 1.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "scale full 0.9", "combat_restriction", "scale_full", 0.9, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "stun none 1", "combat_restriction", "stun_none", 1, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "frame size 78", "spawn_wire", "frame_size", 78, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "player id length 63", "spawn_wire", "player_id_len", 63, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "receive batch 0", "spawn_wire", "rcv_batch_max", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "speed none 1", "spawn_wire", "speed_none", 1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "seat limit 2^23", "spawn_wire", "seat_limit", 8388608, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "serial type of state equals spawn", "spawn_wire", "serial_typ_state", 1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "session slots 257", "session_index", "slot_max", 257, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "session key 21", "session_index", "key_max", 21, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "session digits 9", "session_index", "digit_max", 9, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "area edge 0", "area_and_water", "area_edge_m", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "rim wider than edge", "area_and_water", "area_rim_m", 0.5, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "frame reach 0", "area_and_water", "frame_reach_chunks", 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "deepest water 9999", "area_and_water", "water_depth_max", 9999, nullptr, nullptr, 0, nullptr},
    {CAT_K_ORDER, "dry depth at the deepest", "area_and_water", "water_dry", 10000, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "ground state 1", "state_values", "ground", 1, nullptr, nullptr, 0, nullptr},
    {CAT_K_SET, "dead state 7", "state_values", "dead", 7, nullptr, nullptr, 0, nullptr},
    {CAT_K_DROP_ROW, "last row of movement_gears removed", "movement_gears", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_EXTRA_ROW, "fifth row in gait_scale", "gait_scale", nullptr, 0, nullptr, nullptr, 0, nullptr},
    {CAT_K_SWAP_KEYS, "first two names of figure_body swapped", "figure_body", nullptr, 0, nullptr, nullptr, 0, nullptr},
};
constexpr uint32_t CAT_VARIANT_COUNT = static_cast<uint32_t>(sizeof(CAT_VARIANTS) / sizeof(CAT_VARIANTS[0]));
constexpr uint32_t CAT_SHIPPED = 0u;       // the file as it ships in data/, found through the build anchor
constexpr uint32_t CAT_INVALID_WALK = 1u;  // the walk speed stands at -1: the counter probe
constexpr uint32_t CAT_RETUNED = 2u;       // valid numbers changed in a copy: the rows must follow the file
constexpr uint32_t CAT_FIRST_FAULT = 3u;   // from here every variant is faulty and must lay no row

/** The shipped catalog, parsed by the test itself (the loader under test never sees this copy). */
CatJson read_shipped_catalog() {
    std::ifstream in(std::string(ASE_PLAYER_CATALOG_DIR) + "/player_catalog.json");
    std::stringstream text;
    text << in.rdbuf();
    return CatJson::parse(text.str(), nullptr, false);
}

/** The shipped schema data/player_catalog.schema.json, the published contract of the catalog, parsed by the test. */
CatJson read_shipped_schema() {
    std::ifstream in(std::string(ASE_PLAYER_CATALOG_DIR) + "/player_catalog.schema.json");
    std::stringstream text;
    text << in.rdbuf();
    return CatJson::parse(text.str(), nullptr, false);
}

/** Whether a number holds the bound a schema value spec sets: exclusiveMinimum, minimum, maximum, const, integer. */
bool schema_bound_holds(const CatJson& spec, double value) {
    bool holds = true;
    holds = holds && (!spec.contains("const") || value == spec["const"].get<double>());
    holds = holds && (!spec.contains("exclusiveMinimum") || value > spec["exclusiveMinimum"].get<double>());
    holds = holds && (!spec.contains("minimum") || value >= spec["minimum"].get<double>());
    holds = holds && (!spec.contains("maximum") || value <= spec["maximum"].get<double>());
    holds = holds && (spec.value("type", std::string()) != "integer" || std::floor(value) == value);
    return holds;
}

/**
 * The places where a catalog document breaks its schema, judged here and never taken from the loader. The schema pins
 * the structure no row can carry for itself: every table it names stands with exactly its rows; every row carries the
 * name of its place (key const) and, on a text row, the fixed text of its place (text const); every number holds the
 * bound of its place and carries exactly the rule of its place (lo, hi, lo_open, whole const). Returns the misses.
 */
float schema_misses(const CatJson& doc, const CatJson& schema) {
    float miss = 0.0f;
    for (const auto& [table, spec] : schema["properties"].items()) {
        if (!spec.is_object() || !spec.contains("prefixItems")) {
            continue;
        }
        const CatJson& places = spec["prefixItems"];
        if (!doc.contains(table) || !doc[table].is_array()) {
            miss += 1.0f;
            continue;
        }
        const CatJson& rows = doc[table];
        miss += rows.size() != places.size() ? 1.0f : 0.0f;
        for (size_t i = 0u; i < rows.size() && i < places.size(); ++i) {
            const CatJson& row = rows[i];
            for (const auto& [field, field_spec] : places[i]["properties"].items()) {
                const bool pinned = field_spec.contains("const");
                const bool present = row.is_object() && row.contains(field);
                miss += pinned && (!present || row[field] != field_spec["const"]) ? 1.0f : 0.0f;
                const bool bounded = field == "value" && !pinned;
                miss += bounded && (!present || !row[field].is_number() ||
                                    !schema_bound_holds(field_spec, row[field].get<double>()))
                            ? 1.0f
                            : 0.0f;
            }
        }
    }
    return miss;
}

/** The row of a table of the document that carries a name, or nullptr; a table the document lacks has no row. */
CatJson* cat_find_row(CatJson& doc, const char* table, const char* key) {
    if (table == nullptr || key == nullptr || !doc.contains(table) || !doc[table].is_array()) {
        return nullptr;
    }
    for (auto& item : doc[table]) {
        if (item.is_object() && item.value("key", std::string()) == key) {
            return &item;
        }
    }
    return nullptr;
}

/** Sets the number of a row; a row the document lacks stays as it is. */
void cat_set(CatJson& doc, const char* table, const char* key, double number) {
    CatJson* row = cat_find_row(doc, table, key);
    if (row != nullptr) {
        (*row)["value"] = number;
    }
}

/** Applies one variant to the parsed catalog; every table it touches is checked with contains before it is read. */
void apply_catalog_variant(CatJson& doc, uint32_t variant) {
    if (variant >= CAT_VARIANT_COUNT) {
        return;
    }
    const CatVariant& v = CAT_VARIANTS[variant];
    if (v.kind == CAT_K_SET || v.kind == CAT_K_ORDER) {
        cat_set(doc, v.table, v.key, v.number);
        if (v.table2 != nullptr) {
            cat_set(doc, v.table2, v.key2, v.number2);
        }
    } else if (v.kind == CAT_K_RETUNE) {
        // every number stays inside the rule of its place and the order across rows holds
        cat_set(doc, "movement_gears", "walk_mps", 1.5);
        cat_set(doc, "movement_gears", "run_mps", 3.8);
        cat_set(doc, "movement_gears", "rush_mps", 6.8);
        cat_set(doc, "movement_gears", "jump_impulse", 5.5);
        cat_set(doc, "area_and_water", "area_edge_m", 0.4);
        cat_set(doc, "anticheat", "max_action_rate", 25.0);
    } else if (v.kind == CAT_K_DROP_ROW) {
        if (doc.contains(v.table) && doc[v.table].is_array() && !doc[v.table].empty()) {
            doc[v.table].erase(doc[v.table].size() - 1u);
        }
    } else if (v.kind == CAT_K_NO_TABLE) {
        if (doc.contains(v.table)) {
            doc.erase(v.table);
        }
    } else if (v.kind == CAT_K_DROP_VALUE) {
        CatJson* row = cat_find_row(doc, v.table, v.key);
        if (row != nullptr && row->contains("value")) {
            row->erase("value");
        }
    } else if (v.kind == CAT_K_TEXT) {
        CatJson* row = cat_find_row(doc, v.table, v.key);
        if (row != nullptr) {
            (*row)["text"] = std::string(v.text);
        }
    } else if (v.kind == CAT_K_EXTRA_ROW) {
        if (doc.contains(v.table) && doc[v.table].is_array() && !doc[v.table].empty()) {
            const CatJson copy = doc[v.table][0];
            doc[v.table].push_back(copy);
        }
    } else if (v.kind == CAT_K_SWAP_KEYS) {
        if (doc.contains(v.table) && doc[v.table].is_array() && doc[v.table].size() > 1u) {
            const CatJson first = doc[v.table][0]["key"];
            doc[v.table][0]["key"] = doc[v.table][1]["key"];
            doc[v.table][1]["key"] = first;
        }
    }
}

bool cat_near(float a, float b) {
    return std::fabs(a - b) <= 1.0e-6f * std::max(1.0f, std::fabs(b));
}

/** The number of a row of the shipped data/player_catalog.json; NaN when the file holds no such row or no number. */
float shipped_number(const char* table, const char* key) {
    CatJson doc = read_shipped_catalog();
    const CatJson* row = cat_find_row(doc, table, key);
    if (row == nullptr || !row->contains("value")) {
        return std::nanf("");
    }
    return (*row)["value"].get<float>();
}

uint32_t cat_hash(const std::string& text) {
    return static_cast<uint32_t>(entt::hashed_string::value(text.c_str()));
}

/**
 * The property specs of the schema place that carries a row name in a table, or nullptr when no place has them; table
 * receives the name of the table. The schema is the contract the test judges by, never the loader's reading.
 */
const CatJson* cat_place(const CatJson& schema, uint32_t table_hash, uint32_t key_hash, std::string& table) {
    for (const auto& [name, spec] : schema["properties"].items()) {
        if (!spec.is_object() || !spec.contains("prefixItems") || cat_hash(name) != table_hash) {
            continue;
        }
        for (const auto& place : spec["prefixItems"]) {
            const CatJson& props = place["properties"];
            if (props.contains("key") && cat_hash(props["key"].value("const", std::string())) == key_hash) {
                table = name;
                return &props;
            }
        }
    }
    return nullptr;
}

/** The places of the schema: per table the count of its prefixItems; text places carry a property "text". */
uint32_t cat_places(const CatJson& schema, bool text) {
    uint32_t places = 0u;
    for (const auto& [name, spec] : schema["properties"].items()) {
        (void)name;
        for (const auto& place : spec.is_object() && spec.contains("prefixItems") ? spec["prefixItems"] : CatJson::array()) {
            places += place["properties"].contains("text") == text ? 1u : 0u;
        }
    }
    return places;
}

/** The row of a table of the document that carries a name hash, or nullptr; a table the document lacks has no row. */
const CatJson* cat_row_of(const CatJson& doc, const char* table, uint32_t hash) {
    if (!doc.contains(table) || !doc[table].is_array()) {
        return nullptr;
    }
    for (const auto& item : doc[table]) {
        if (item.is_object() && cat_hash(item.value("key", std::string())) == hash) {
            return &item;
        }
    }
    return nullptr;
}

/** Whether a number holds the bound of its schema place: judged here again, never taken from the loader. */
bool cat_sound(const CatJson* props, float value) {
    return props != nullptr && props->contains("value") && schema_bound_holds((*props)["value"], value);
}

/** What a started world holds of the catalog, and how many places it misses against the catalog it read. */
struct CatalogRun {
    uint32_t nums = 0u;
    uint32_t txts = 0u;
    float walk_mps = 0.0f;        // the walk speed row, 0 when no row stands
    float run_mps = 0.0f;         // the run speed row, 0 when no row stands
    float rush_mps = 0.0f;        // the rush speed row, 0 when no row stands
    float area_edge_m = 0.0f;     // the area margin row, 0 when no row stands
    float action_rate = 0.0f;     // the action rate bound, 0 when no row stands
    float miss = 0.0f;
    uint32_t rows() const {
        return nums + txts;
    }
};

/**
 * PlayerIniSystem over one catalog variant on a registry of its own. A manipulated variant is written into a root of its
 * own and named as the host data root (KernelStaDataRootComponent), the first of the three places of
 * hub::read_data_file; the shipped variant names no root and is found through the build anchor. miss counts what the
 * world holds against the document the loader was handed: a row that is not sound or not the number or hash of its file
 * row, a file row the world does not hold, a table the document lacks or with a row count other than its constant.
 */
CatalogRun run_catalog_world(uint32_t variant, uint32_t passes) {
    namespace ply = ase::player;
    CatalogRun run;
    CatJson doc = read_shipped_catalog();
    const CatJson schema = read_shipped_schema();
    if (!doc.is_object() || !schema.is_object() || schema_misses(doc, schema) != 0.0f) {
        run.miss = 1.0f;
        return run;
    }
    apply_catalog_variant(doc, variant);

    std::filesystem::path root;
    ase::ecs::Registry reg;
    if (variant != CAT_SHIPPED) {
        root = std::filesystem::temp_directory_path() / ("ase_player_catalog_" + std::to_string(variant));
        std::filesystem::remove_all(root);
        const auto data_dir = root / "modules" / "ase-player" / "data";
        std::filesystem::create_directories(data_dir);
        std::ofstream out(data_dir / "player_catalog.json");
        out << doc.dump(2);
        out.close();
        auto& host = reg.ctx().emplace<ase::kernel::KernelStaDataRootComponent>();
        std::strncpy(host.path, root.string().c_str(), sizeof(host.path) - 1u);
    }
    CatalogChain chain;
    chain.start(reg);
    for (uint32_t i = 0u; i < passes; ++i) {
        chain.tick(reg);
    }

    float miss = 0.0f;
    const auto at = [](uint32_t table, uint32_t key, const char* table_name, const char* key_name) {
        return table == cat_hash(table_name) && key == cat_hash(key_name);
    };
    for (auto [entity, row] : reg.view<ply::PlayerDatNumComponent>().each()) {
        (void)entity;
        ++run.nums;
        std::string table;
        const CatJson* props = cat_place(schema, row.table_hash, row.key_hash, table);
        const CatJson* file_row = props != nullptr ? cat_row_of(doc, table.c_str(), row.key_hash) : nullptr;
        // A file row without its number is a miss, never a read of a missing key
        if (props == nullptr || props->contains("text") || !cat_sound(props, row.value) || file_row == nullptr ||
            !file_row->contains("value") || !(*file_row)["value"].is_number() ||
            !cat_near(row.value, (*file_row)["value"].get<float>())) {
            miss += 1.0f;
        }
        run.walk_mps = at(row.table_hash, row.key_hash, "movement_gears", "walk_mps") ? row.value : run.walk_mps;
        run.run_mps = at(row.table_hash, row.key_hash, "movement_gears", "run_mps") ? row.value : run.run_mps;
        run.rush_mps = at(row.table_hash, row.key_hash, "movement_gears", "rush_mps") ? row.value : run.rush_mps;
        run.area_edge_m = at(row.table_hash, row.key_hash, "area_and_water", "area_edge_m") ? row.value : run.area_edge_m;
        run.action_rate = at(row.table_hash, row.key_hash, "anticheat", "max_action_rate") ? row.value : run.action_rate;
    }
    for (auto [entity, row] : reg.view<ply::PlayerDatTxtComponent>().each()) {
        (void)entity;
        ++run.txts;
        std::string table;
        const CatJson* props = cat_place(schema, row.table_hash, row.key_hash, table);
        const CatJson* file_row = props != nullptr ? cat_row_of(doc, table.c_str(), row.key_hash) : nullptr;
        if (props == nullptr || !props->contains("text") || file_row == nullptr || !file_row->contains("text") ||
            !(*file_row)["text"].is_string() || row.text_hash != cat_hash((*file_row)["text"].get<std::string>()) ||
            row.text_hash != cat_hash((*props)["text"].value("const", std::string()))) {
            miss += 1.0f;
        }
    }
    // every place of the schema must stand in the world with the row of the file: a loader that lays nothing misses
    // all of them. A table the document lacks (CAT_K_NO_TABLE) is one miss and has no size to compare.
    for (const auto& [table, spec] : schema["properties"].items()) {
        if (!spec.is_object() || !spec.contains("prefixItems")) {
            continue;
        }
        if (!doc.contains(table) || !doc[table].is_array()) {
            miss += 1.0f;
            continue;
        }
        miss += doc[table].size() != spec["prefixItems"].size() ? 1.0f : 0.0f;
        for (const auto& item : doc[table]) {
            const uint32_t hash = item.is_object() ? cat_hash(item.value("key", std::string())) : 0u;
            bool found = false;
            for (auto [entity, row] : reg.view<ply::PlayerDatTxtComponent>().each()) {
                (void)entity;
                found = found || (row.key_hash == hash && row.table_hash == cat_hash(table));
            }
            for (auto [entity, row] : reg.view<ply::PlayerDatNumComponent>().each()) {
                (void)entity;
                found = found || (row.key_hash == hash && row.table_hash == cat_hash(table));
            }
            miss += found ? 0.0f : 1.0f;
        }
    }
    run.miss = miss;
    chain.stop(reg);
    if (!root.empty()) {
        std::filesystem::remove_all(root);
    }
    return run;
}

/**
 * AC-AVT-PLAYER-0005: PlayerIniSystem lays the twelve tables of data/player_catalog.json through the real loader.
 * catalog_miss is 0 when the world holds every row of the file with the numbers or hashes of its row (every rule sound)
 * and counts every place where it does not.
 */
acc::Trace player_class_catalog(const std::vector<acc::Param>& params) {
    acc::Trace trace;
    trace.dt = 1.0f;
    const float passes = acc::param_of(params, "passes");
    const float variant = acc::param_of(params, "variant");
    if (std::isnan(passes) || std::isnan(variant) || passes < 0.0f || variant < 0.0f) {
        return trace;
    }
    const CatalogRun run = run_catalog_world(static_cast<uint32_t>(variant), static_cast<uint32_t>(passes));
    acc::record(trace, "catalog_miss", run.miss);
    return trace;
}

/** The scenario a criterion names, or an empty one: judge_unit reports a name this program does not hold. */
acc::Scenario scenario_named(const std::string& name) {
    if (name == "manager_space_full") {
        return acc::started_at_full_space<ase::ecs::Registry, ase::player::PlayerLifeSpwnSystem>;
    }
    if (name == "gait_pace") {
        return gait_pace;
    }
    if (name == "player_class_catalog") {
        return player_class_catalog;
    }
    return {};
}

}  // namespace

TEST_CASE("usecase:101396: every acceptance criterion of ase-player holds as written") {
    const acc::UnitRun run =
        acc::judge_unit(ASE_PLAYER_ACCEPTANCE_DIR, "ase-player", ASE_ACCEPTANCE_BUILD, __FILE__, scenario_named);
    for (const std::string& line : run.lines) {
        MESSAGE(line);
    }
    for (const std::string& failure : run.failures) {
        FAIL_CHECK(failure);
    }
    CHECK(run.failures.empty());
}

TEST_CASE("usecase:101588: the shipped player catalog lays all its rows through the real loader") {
    namespace ply = ase::player;
    const CatalogRun run = run_catalog_world(CAT_SHIPPED, 2u);
    const CatJson schema = read_shipped_schema();
    CHECK(run.nums == cat_places(schema, false));
    CHECK(run.txts == cat_places(schema, true));
    CHECK(run.rows() == cat_places(schema, false) + cat_places(schema, true));
    // the world holds the gears of the file, the one place of their values
    CHECK(cat_near(run.walk_mps, shipped_number("movement_gears", "walk_mps")));
    CHECK(cat_near(run.run_mps, shipped_number("movement_gears", "run_mps")));
    CHECK(cat_near(run.rush_mps, shipped_number("movement_gears", "rush_mps")));
    CHECK(run.miss == 0.0f);
}

TEST_CASE("usecase:101588: the player rows follow the numbers of the file, not a table in the source") {
    namespace ply = ase::player;
    const CatalogRun run = run_catalog_world(CAT_RETUNED, 2u);
    const CatJson schema = read_shipped_schema();
    CHECK(run.rows() == cat_places(schema, false) + cat_places(schema, true));
    CHECK(run.miss == 0.0f);
    // the retuned copy is not the shipped file: the world holds its numbers, which differ from the shipped rows
    CHECK(cat_near(run.walk_mps, 1.5f));
    CHECK(!cat_near(run.walk_mps, shipped_number("movement_gears", "walk_mps")));
    CHECK(cat_near(run.run_mps, 3.8f));
    CHECK(!cat_near(run.run_mps, shipped_number("movement_gears", "run_mps")));
    CHECK(cat_near(run.rush_mps, 6.8f));
    CHECK(!cat_near(run.rush_mps, shipped_number("movement_gears", "rush_mps")));
    CHECK(cat_near(run.area_edge_m, 0.4f));
    CHECK(!cat_near(run.area_edge_m, shipped_number("area_and_water", "area_edge_m")));
    CHECK(cat_near(run.action_rate, 25.0f));
    // the action rate bound lives only in the catalog (PlayerCtlgAccSynSystem): the shipped file is the other side
    CatJson shipped = read_shipped_catalog();
    const CatJson* shipped_rate = cat_find_row(shipped, "anticheat", "max_action_rate");
    REQUIRE(shipped_rate != nullptr);
    CHECK(!cat_near(run.action_rate, (*shipped_rate)["value"].get<float>()));
}

TEST_CASE("usecase:101588: a faulty player catalog lays no row, never a half-built table") {
    for (uint32_t variant = CAT_INVALID_WALK; variant < CAT_VARIANT_COUNT; ++variant) {
        if (variant == CAT_RETUNED) {
            continue;
        }
        const CatalogRun run = run_catalog_world(variant, 2u);
        CAPTURE(variant);
        CAPTURE(CAT_VARIANTS[variant].name);
        CHECK(run.rows() == 0u);
        CHECK(run.miss > 0.0f);
    }
}

TEST_CASE("usecase:101588: stopping the start takes the player rows away and a second start reads the file anew") {
    namespace ply = ase::player;
    const CatJson schema = read_shipped_schema();
    const uint32_t places = cat_places(schema, false) + cat_places(schema, true);
    ase::ecs::Registry reg;
    CatalogChain chain;
    chain.start(reg);
    CHECK(reg.view<ply::PlayerDatNumComponent>().size() + reg.view<ply::PlayerDatTxtComponent>().size() == places);
    // a second start finds the rows in place and lays no second set
    chain.start(reg);
    CHECK(reg.view<ply::PlayerDatNumComponent>().size() + reg.view<ply::PlayerDatTxtComponent>().size() == places);
    chain.tick(reg);
    CHECK(reg.view<ply::PlayerDatNumComponent>().size() + reg.view<ply::PlayerDatTxtComponent>().size() == places);
    chain.stop(reg);
    CHECK(reg.view<ply::PlayerDatNumComponent>().empty());
    CHECK(reg.view<ply::PlayerDatTxtComponent>().empty());
    chain.start(reg);
    CHECK(reg.view<ply::PlayerDatNumComponent>().size() + reg.view<ply::PlayerDatTxtComponent>().size() == places);
    chain.stop(reg);
}

TEST_CASE("usecase:101588: the world after the start holds every row of the shipped player catalog with its number and hash") {
    // WRFL_ASE_CONSTANTS: a test reads the value from the loaded catalog like the system, never from a copy in the
    // header. The file is read here, PlayerIniSystem lays it on a registry of its own, and every file row must stand
    // exactly once in the world with the number or text hash of its file row.
    namespace ply = ase::player;
    const CatJson doc = read_shipped_catalog();
    const CatJson schema = read_shipped_schema();
    REQUIRE(doc.is_object());
    REQUIRE(schema.is_object());
    CHECK(schema_misses(doc, schema) == 0.0f);
    ase::ecs::Registry reg;
    CatalogChain chain;
    chain.start(reg);
    chain.tick(reg);
    // The number the world holds at a place, NaN when no single number row stands there.
    const auto world_number = [&reg](const char* table, const char* key) {
        float number = std::nanf("");
        uint32_t found = 0u;
        for (auto [entity, row] : reg.view<ply::PlayerDatNumComponent>().each()) {
            (void)entity;
            if (row.table_hash == cat_hash(table) && row.key_hash == cat_hash(key)) {
                number = row.value;
                ++found;
            }
        }
        return found == 1u ? number : std::nanf("");
    };
    uint32_t file_rows = 0u;
    for (const auto& [table_name, spec] : schema["properties"].items()) {
        if (!spec.is_object() || !spec.contains("prefixItems")) {
            continue;
        }
        const char* table = table_name.c_str();
        const CatJson& places = spec["prefixItems"];
        CAPTURE(table_name);
        REQUIRE(doc.contains(table));
        REQUIRE(doc[table].is_array());
        REQUIRE(doc[table].size() == places.size());
        for (size_t i = 0u; i < places.size(); ++i) {
            const CatJson& props = places[i]["properties"];
            const CatJson& file_row = doc[table][i];
            const std::string key = file_row["key"].get<std::string>();
            CAPTURE(i);
            CAPTURE(key);
            ++file_rows;
            CHECK(key == props["key"].value("const", std::string()));
            // RED when: a row names a constant of the source again - the file is the one place of its value
            CHECK(!file_row.contains("constant"));
            uint32_t found = 0u;
            if (props.contains("text")) {
                CHECK(file_row["text"] == props["text"]["const"]);
                const uint32_t text_hash = cat_hash(file_row["text"].get<std::string>());
                for (auto [entity, row] : reg.view<ply::PlayerDatTxtComponent>().each()) {
                    (void)entity;
                    if (row.table_hash == cat_hash(table) && row.key_hash == cat_hash(key)) {
                        ++found;
                        CHECK(row.text_hash == text_hash);
                    }
                }
            } else {
                CHECK(!props.contains("text"));
                CHECK(props.contains("value"));
                const float number = file_row["value"].get<float>();
                CHECK(cat_sound(&props, number));
                for (auto [entity, row] : reg.view<ply::PlayerDatNumComponent>().each()) {
                    (void)entity;
                    if (row.table_hash == cat_hash(table) && row.key_hash == cat_hash(key)) {
                        ++found;
                        CHECK(cat_near(row.value, number));
                    }
                }
            }
            CHECK(found == 1u);
        }
    }
    CHECK(reg.view<ply::PlayerDatNumComponent>().size() + reg.view<ply::PlayerDatTxtComponent>().size() == file_rows);
    // The mixer words of the walker draw are rows of the file alone: PlayerCtlgRoamSynSystem lays the words the
    // walker computes with on the manager, and each must be the hexadecimal word of its file row.
    reg.emplace<ply::PlayerMgrTag>(reg.create());
    ply::PlayerCtlgRoamSynSystem roam;
    roam.on_start(reg);
    roam.tick(reg, 1.0f);
    uint32_t words[5] = {0u, 0u, 0u, 0u, 0u};
    uint32_t managers = 0u;
    for (auto [manager, mix] : reg.view<ply::PlayerMgrTag, ply::PlayerInpCtlgMixComponent>().each()) {
        (void)manager;
        ++managers;
        words[0] = mix.seed;
        words[1] = mix.mix_leg;
        words[2] = mix.mix_rest;
        words[3] = mix.mix_turn;
        words[4] = mix.mix_side;
    }
    // RED when: the roam sync lays no mixer words - every walker would draw from zero words.
    REQUIRE(managers == 1u);
    roam.on_stop(reg);
    for (uint32_t i = 0u; i < 5u; ++i) {
        CAPTURE(i);
        const std::string text = doc["roam_mix_words"][i]["text"].get<std::string>();
        CHECK(static_cast<uint32_t>(std::strtoul(text.c_str(), nullptr, 16)) == words[i]);
    }
    // The derived limits follow from the rows the world holds: the walk bound of the gait tags (PlayerStaGaitSystem
    // from the gear and band components) and the speed bound of the anti-cheat (PlayerAccMovSystem from the gear and
    // margin components), each computed from what the sync systems lay on the manager.
    ply::PlayerCtlgGearSynSystem gear_sync;
    ply::PlayerCtlgAccSynSystem acc_sync;
    gear_sync.on_start(reg);
    acc_sync.on_start(reg);
    gear_sync.tick(reg, 1.0f);
    acc_sync.tick(reg, 1.0f);
    uint32_t bounded = 0u;
    for (auto [manager, gear, band, mrgn] :
         reg.view<ply::PlayerMgrTag, ply::PlayerInpCtlgGearComponent, ply::PlayerInpCtlgBandComponent,
                  ply::PlayerInpCtlgMrgnComponent>()
             .each()) {
        (void)manager;
        ++bounded;
        CHECK(cat_near(gear.walk_mps + band.walk_share * (gear.run_mps - gear.walk_mps),
                       world_number("movement_gears", "walk_mps") +
                           world_number("gait_scale", "gear_midpoint") *
                               (world_number("movement_gears", "run_mps") - world_number("movement_gears", "walk_mps"))));
        CHECK(cat_near(gear.rush_mps * mrgn.speed_margin,
                       world_number("movement_gears", "rush_mps") * world_number("anticheat", "speed_margin")));
    }
    // RED when: the gear, band or margin sync lays nothing - the gait tags and the movement detector would judge nothing.
    CHECK(bounded == 1u);
    acc_sync.on_stop(reg);
    gear_sync.on_stop(reg);
    chain.stop(reg);
}

TEST_CASE("usecase:101588: a catalog that breaks a place of its schema is refused whole at the start") {
    // The places, names, fixed texts and bounds are the schema's: a catalog with two row names swapped, a fixed text
    // changed or a row more than its table holds keeps every number inside a bound; the schema breaks under each of
    // them, and the start, which reads the same schema, lays no row of them. The order across rows is not the schema's
    // ("a schema cannot compare two rows", player_catalog.schema.json): a variant that breaks only that order holds
    // every place of the schema, and the judgment of the start refuses it whole all the same.
    const CatJson schema = read_shipped_schema();
    for (uint32_t variant = CAT_FIRST_FAULT; variant < CAT_VARIANT_COUNT; ++variant) {
        CatJson doc = read_shipped_catalog();
        apply_catalog_variant(doc, variant);
        CAPTURE(CAT_VARIANTS[variant].name);
        const bool order_only = CAT_VARIANTS[variant].kind == CAT_K_ORDER;
        CHECK((schema_misses(doc, schema) > 0.0f) == !order_only);
        CHECK(run_catalog_world(variant, 2u).rows() == 0u);
    }
}
