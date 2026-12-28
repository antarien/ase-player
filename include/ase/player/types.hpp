#pragma once

/**
 * ASE MODULE TYPES (SSOT)
 *
 * @file        types.hpp
 * @brief       Single Source of Truth for ase-player constants and types
 * @description All compile-time constants, type aliases, and enumeration values.
 *              NO runtime values - those belong in Components! No value of a catalog row: every value of
 *              data/player_catalog.json stands in the catalog only and reaches its readers through the catalog
 *              index and the catalog sync systems (PlayerCtlg*SynSystem into PlayerInpCtlg*Component).
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101698 - embody the player in world
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2025-12-01
 * @modified    2026-12-26
 * @version     00.01.43.00098 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * ECS TYPES COMPLIANCE
 *
 * [ ] All constants defined (no magic numbers in code)
 * [ ] Every constant has inline comment (English, explains purpose)
 * [ ] NO enum class (only constexpr uint8_t for enumeration values)
 * [ ] Type aliases defined
 * [ ] InvalidEntityId = UINT32_MAX defined (if needed)
 * [ ] Abbreviations documented
 * [ ] NO structs (structs belong in Components)
 */

#include <cstdint>
#include <ase/types/types.hpp>

namespace ase::player {

/**
 * TYPE ALIASES
 * Custom type definitions for this module.
 */
using PlayerId = uint32_t;  // ID type for player entities

/**
 * INVALID MARKERS
 * Sentinel values for uninitialized/invalid data.
 */
constexpr uint32_t InvalidPlayerId = 0;           // Invalid player ID sentinel
using ase::types::InvalidEntityId;                // SSOT: ase-types (Layer 0)

/**
 * BROADCAST CHANNELS
 * Network channel identifiers for player data.
 */
constexpr const char* CHANNEL_PLR_SPN = "player_spawn";  // Spawn broadcast channel
constexpr uint32_t CHANNEL_PLR_SPN_HASH = 0x706C7273;    // FNV-1a hash of "player_spawn"
constexpr uint32_t CHANNEL_PLR_STA_HASH = 0x706C7274;    // FNV-1a hash of "player_state"

/**
 * DEFAULT VALUES - STEERING
 * How the wish of the figure turns into its horizontal velocity (PlayerCtrlMovSystem). Gravity, ground
 * contact, falling and the grip that reaches the wish on the ground are not values of this module: ase-physics
 * owns them for every walking body (HUB_PHYS_WALK, PhysicsWalkCntcSystem STEP 8,
 * PLAN_ASE_VIVARIUM_PHASE_07_FIGURE 07.13).
 */
constexpr float MOVEMENT_DEFAULT_AIR_CONTROL = 0.3f;       // Air control factor (0-1)

/**
 * THE JOURNEY OF A BACKEND-DRIVEN PLAYER (PlayerSimWandSystem / PlayerSimRestSystem)
 *
 * A player the operator sets walking is a REAL ase-player entity that feeds the very same input
 * seam a human client feeds - PLR_INP_FWD and PLR_CAM_YAW. It never writes velocity and never
 * exceeds the movement authority; that is the difference to the cheat lever next door, which
 * exists precisely to break it.
 *
 * A JOURNEY IS NOT A LINE. The walk runs in LEGS: a leg holds one heading for a while, then the
 * walker rests, and only after the rest does a new heading get decided. Two reasons, both
 * mechanical rather than decorative. A straight line at constant speed leaves one furrow and can
 * never show a place being dwelt in. And the cell report downstream is dwell-gated
 * (ase-terrain TRN_CELL_EDGE_DWELL_TICKS): a walker who never lingers past the hysteresis band of
 * a freshly entered cell reports nothing at all, so the pauses are what makes the trail exist.
 *
 * The spans of leg, rest and turn, the fold resolution of a draw, the side split, the batch of phase changes per
 * pass and the readings of an input key are the catalog rows of roam_journey (PlayerInpCtlgSpanComponent,
 * PlayerInpCtlgDrwComponent, PlayerInpCtlgKeyComponent); the seed and the mixer words are the rows of
 * roam_mix_words (PlayerInpCtlgMixComponent). The leg and rest lengths of one walker come from a deterministic
 * mix of its own entity and its leg counter, so a world replays identically and no two walkers march in step.
 */

/**
 * @brief One draw of a walker's deterministic sequence, as a 0..1 fraction
 * @param owner Entity of the walker - what makes two walkers of one tick differ
 * @param leg_index Legs begun so far - what makes two legs of one walker differ
 * @param mixer Axis mixer - what makes leg length, rest length, turn and side differ
 * @param seed The walk seed, catalog row roam_mix_words.seed
 * @param resolution Fold modulus of one draw, catalog row roam_journey.draw_resolution; 0 draws 0
 * @return Fraction in 0..1
 *
 * AND IT BELONGS IN THIS FILE, NOT IN A SYSTEM. Three systems draw from this sequence - the leg,
 * the rest and the birth of an errand. One statement of the sequence here keeps the journeys
 * replaying; a statement per anonymous namespace would stop that the day one of them is touched.
 */
constexpr float plr_roam_fraction(uint32_t owner, uint32_t leg_index, uint32_t mixer, uint32_t seed,
                                  uint32_t resolution) {
    const uint32_t mixed = (owner ^ seed) + leg_index;
    const uint32_t spread = mixed * mixer;
    return resolution != 0u ? static_cast<float>(spread % resolution) / static_cast<float>(resolution) : 0.0f;
}

/**
 * @brief One draw placed inside a span - the only form in which a span is ever used
 * @param fraction Draw of plr_roam_fraction, 0..1
 * @param span_min Lower end of the span
 * @param span_max Upper end of the span
 * @return The drawn value inside the span
 */
constexpr float plr_roam_span(float fraction, float span_min, float span_max) {
    return span_min + fraction * (span_max - span_min);
}

/**
 * MOVEMENT RESTRICTION FROM COMBAT (PlayerCmbSynSystem, PlayerCtrlMovSystem, PlayerSimKnbkSystem)
 * The combat star lays slow, frost, stun and knockback per figure; the player module reads them into
 * PlayerInpCmbComponent and PlayerInpCmbKnbkComponent. The flag threshold, the free and the held speed factor and
 * the stun of a free figure are the catalog rows of combat_restriction (PlayerInpCtlgCmbComponent,
 * PlayerInpCtlgScalComponent).
 */

/**
 * BACKEND-DRIVEN SPAWN WIRE (Phase 13 / Task 13.10)
 * The Replica forwards the ase-cli spawn frame VERBATIM to the World publisher; PlayerSpwnRcvSystem drains
 * transport::LANE_SPW and creates a PlayerReqSpwnComponent so PlayerLifeSpwnSystem spawns the real entity
 * (no human WebRTC client). The frame code is the hub row NET_CONST_BIN_MSG_PLAYER_SPAWN, read by that
 * system. Frame: [code][player_id][x:f32][z:f32][speed:f32]; its size, its field offsets, the drain batch, the
 * speed that means "spawn and stand", the seat bounds and the serial type ids are the catalog rows of spawn_wire
 * (PlayerInpCtlgFrmComponent, PlayerInpCtlgRcvComponent, PlayerInpCtlgSlotComponent, PlayerInpCtlgSerComponent),
 * the start of a host player id the text row wire_names.seat_prefix (PlayerInpCtlgIdntComponent).
 *
 * THE WALKING SPEED RIDES IN THE SPAWN FRAME, not in a second lever afterwards. A player that is
 * spawned to walk has to be walking from its first tick, and a follow-up frame would leave a
 * window in which the entity stands somewhere without an errand - a state nobody asked for and
 * nobody could tell from a defect. A zero speed is the plain "spawn and stand" the coordinate
 * spawn is, so the field extends the frame without changing what a caller without speed means.
 */

/**
 * FNV-1a (64 bit) for the player index in PlayerLifeSpwnSystem.
 *
 * The index answers "is there a row with this player_id?" in O(1). It is a PRE-FILTER: a hit
 * compares the identifier at the row it found, because a collision would otherwise return the WRONG
 * player instead of none.
 *
 * 64 bits instead of the 32 of rsn_skl_prvl_gate_sys.cpp: the 32-bit form derives hub OWNERs and is
 * fixed there. This index has no hub binding.
 */
constexpr uint64_t PLR_ID_FNV_OFFSET        = 14695981039346656037ull; // FNV-1a 64 offset basis
constexpr uint64_t PLR_ID_FNV_PRIME         = 1099511628211ull;        // FNV-1a 64 prime

/**
 * SESSION INDEX REGISTER (PlayerHubSessRegSystem)
 *
 * Hub v2.0 has no iteration API, so live players are addressed through registered index slots:
 * PLR_ACTIVE_COUNT (GLOBAL) says how many are live, the owner of slot i is the hash of
 * "PLR_ACTIVE_<i>", and PLR_OWNER read at that owner yields the player entity id. The slot bound, the room of
 * a key and the digits of a slot are the catalog rows of session_index (PlayerInpCtlgSessComponent); the slot
 * bound is a WIRE CONTRACT with the consumers - it must not exceed what they walk per pass.
 */

/**
 * ABBREVIATIONS (Documentation)
 * Used in filenames ONLY, between prefix and suffix.
 * Folder names are SPELLED OUT (state/, not sta/).
 *
 * Standard abbreviations used in this module (3-4 chars):
 *
 * │ Full Word │ Abbr │ Example                          │
 * │───────────│──────│──────────────────────────────────│
 * │ state     │ sta  │ player_sta_phys_comp.hpp         │
 * │ movement  │ mov  │ player_sta_inp_mov_comp.hpp      │
 * │ spawn     │ spwn │ player_life_spwn_sys.hpp         │
 * │ position  │ pos  │ player_sta_pos_comp.hpp          │
 * │ velocity  │ vel  │ player_sta_vel_comp.hpp          │
 * │ status    │ sts  │ player_sta_sts_comp.hpp          │
 *
 * NOTE: Folder names are SPELLED OUT (state/, not sta/)
 * NOTE: Abbreviations appear ONLY in filenames between prefix and suffix
 *
 * BINDING IS NOT THIS TABLE but tools/ase-forge/ase-validator/ecs_validator/data/taxonomy/_index.json
 * and the category files under it; this table is a reading aid.
 */

/**
 * THE CATALOG data/player_catalog.json AND ITS SCHEMA data/player_catalog.schema.json (usecase:101588 - move player
 * figure over ground; usecase:101557 - receive a spawn request). PlayerIniSystem reads the catalog once at the start
 * through the one file edge of the star (hub::read_data_file) and lays one buffer entity per row under the hash of its
 * table and its place in it; the characters of a text row go to the catalog index under their hash. PlayerCtlgPinSystem
 * reads the schema and pins every place it names: the name, the fixed text, the bounds of the number. PlayerCtlgJdgSystem
 * judges the whole file against these pins and the order across rows, lays a sound catalog as PlayerDatNumComponent and
 * PlayerDatTxtComponent and drops a faulty one whole. Every value of a row stands in the catalog only. This block holds
 * the paths, the room of the reading and the bits the reading sets, never a value, a size or a count of the catalog.
 */
constexpr const char* PLY_CTLG_PATH = "modules/ase-player/data/player_catalog.json";
constexpr const char* PlyCtlgPath = PLY_CTLG_PATH;  // catalog, relative to the ASE root
constexpr const char* PLY_CTLG_SCHEMA_PATH = "modules/ase-player/data/player_catalog.schema.json";
constexpr const char* PlyCtlgSchemaPath = PLY_CTLG_SCHEMA_PATH;  // schema of the catalog, relative to the ASE root
constexpr uint32_t PLY_CTLG_ARENA_BYTES = 262144u;  // arena in registry.ctx() while the catalog or its schema is read, 256 KB (the reader's room, the schema is about 64 KB)
constexpr uint32_t PLY_CTLG_ROW_MAX = 12u;  // most rows one table holds
constexpr uint32_t PLY_CTLG_FLD_KEY = 1u << 0;  // field mask bit: row name found
constexpr uint32_t PLY_CTLG_FLD_VAL = 1u << 1;  // field mask bit: number of the row found
constexpr uint32_t PLY_CTLG_FLD_ALL = PLY_CTLG_FLD_KEY | PLY_CTLG_FLD_VAL;  // every field of a row found
constexpr uint32_t PLY_CTLG_FLD_TXT = 1u << 2;   // field mask bit: text of the row found
constexpr uint32_t PLY_CTLG_FLD_PIN = 1u << 3;   // field mask bit: the schema pinned the place of the row
constexpr uint32_t PLY_CTLG_FLD_RULE = 1u << 4;  // field mask bit: the schema set the bounds of the number
constexpr uint32_t PLY_CTLG_FLD_NUM_ALL = PLY_CTLG_FLD_KEY | PLY_CTLG_FLD_VAL | PLY_CTLG_FLD_PIN | PLY_CTLG_FLD_RULE;  // a whole number row
constexpr uint32_t PLY_CTLG_FLD_TXT_ALL = PLY_CTLG_FLD_KEY | PLY_CTLG_FLD_TXT | PLY_CTLG_FLD_PIN;  // a whole text row
constexpr uint32_t PLY_CTLG_SPEC_LO = 1u << 0;       // bound bit of a number place: the schema sets a minimum
constexpr uint32_t PLY_CTLG_SPEC_LO_OPEN = 1u << 1;  // bound bit: the minimum is exclusive (exclusiveMinimum)
constexpr uint32_t PLY_CTLG_SPEC_HI = 1u << 2;       // bound bit: the schema sets a maximum
constexpr uint32_t PLY_CTLG_SPEC_EXACT = 1u << 3;    // bound bit: the schema fixes the number (const)
constexpr uint32_t PLR_CTLG_HEX_PREFIX = 2u;   // characters of "0x" in front of the digits of a hex word
constexpr uint32_t PLR_CTLG_HEX_DIGITS = 8u;   // hex digits of a 32-bit word
constexpr uint32_t PLR_CTLG_HEX_SHIFT = 4u;    // bits one hex digit carries
constexpr uint32_t PLR_CTLG_HEX_LETTER = 10u;  // value of the hex digit a
constexpr uint32_t PLR_CTLG_HEX_NONE = 16u;    // value of a character that is no hex digit
constexpr uint32_t PLY_CTLG_SESS_KEY_PREFIX_LEN = 11u;  // characters of PLR_ACTIVE_ in front of the digits of a session index key
constexpr uint32_t PLY_CTLG_FLOAT_BYTES = 4u;           // bytes of one float field of the spawn frame
constexpr uint32_t PLY_ROW_STA_DEAD = 68u;  // place of dead in state_values
constexpr uint32_t PLY_ROW_NAME_CHANNEL_SPAWN = 69u;  // place of channel_spawn in wire_names
constexpr uint32_t PLY_ROW_NAME_CHANNEL_STATE = 70u;  // place of channel_state in wire_names
constexpr int64_t PLR_AREA_SYN_LOG_US = 100;  // us - a PlayerAreaSynSystem pass this long names its parts (D3293): half the 215 us of the adapter budget run of 2026-12-26

}  // namespace ase::player
