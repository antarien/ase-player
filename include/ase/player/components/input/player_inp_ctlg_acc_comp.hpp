#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_acc_comp.hpp
 * @brief       PlayerInpCtlgAccComponent - the rate bounds of the catalog table anticheat the detectors judge with
 * @description Bridge component on the manager row (PlayerMgrTag): the five activity rate bounds of the anti-cheat,
 *              copied in every Ingestion pass by PlayerCtlgAccSynSystem from the rows max_action_rate,
 *              max_combat_rate, max_message_rate, max_transaction_rate and max_inventory_rate of the table anticheat
 *              in data/player_catalog.json (found through PlayerCtlgIdxResourceManager). PlayerAccActSystem,
 *              PlayerAccCmbSystem, PlayerAccComSystem, PlayerAccEcoSystem and PlayerAccInvSystem judge the realised
 *              rates of a player with these numbers, never with a copy in types.hpp (WRFL_ASE_CONSTANTS, "Ein
 *              Katalogwert hat genau einen Ort").
 *
 *              inp = input, ctlg = catalog, acc = anti-cheat
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-13
 * @version     00.00.01.00002 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgAccSynSystem fills it from the catalog index, and its five readers are server_only
 * detectors (anti-cheat is server authority; no client system reads a rate bound).
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *
 * This component is the BRIDGE between:
 *   - Sync System (SERVER-ONLY): PlayerCtlgAccSynSystem reads the catalog rows, writes this Component
 *   - Readers: PlayerAccActSystem, PlayerAccCmbSystem, PlayerAccComSystem, PlayerAccEcoSystem, PlayerAccInvSystem
 *
 * CATALOG SOURCE (data/player_catalog.json, table anticheat)
 *   max_action_rate      → action_rate
 *   max_combat_rate      → combat_rate
 *   max_message_rate     → message_rate
 *   max_transaction_rate → transaction_rate
 *   max_inventory_rate   → inventory_rate
 *   speed_margin is not here: PlayerInpCtlgMrgnComponent carries it to PlayerAccMovSystem.
 *
 * THE PRESENCE IS THE MEASUREMENT. The component stands only while all five rows are found in the index; without
 * it the detectors judge nothing rather than judge with a number of their own.
 *
 * ECS COMPONENT COMPLIANCE
 *
 * [ ] DATA fields ONLY - No methods
 * [ ] NO .cpp file - Header-only
 * [ ] ONLY zero-initialization (= 0, = 0.0f, = false, = {})
 * [ ] No magic numbers in defaults (use types.hpp constants)
 * [ ] Entity references initialized to = 0 (systems set values)
 * [ ] Single responsibility (one data category)
 * [ ] No God-Component (unrelated fields)
 * [ ] Large data in registry.ctx()? (component has only lookup ID!)
 * [ ] Tag structs end with Tag suffix - N/A (not a tag)
 * [ ] Filename: prefix/suffix NOT abbreviated, words between = 3-4 chars
 * [ ] Struct name derived from filename (snake_case to PascalCase)
 * [ ] 1 File = 1 Component
 * [ ] File in correct category subfolder
 * [ ] SHARED components listed in codegen.json components.shared
 * [ ] Pointer components in codegen.json components.server_only
 * [ ] Strings < 64 bytes use char[N] fixed arrays
 * [ ] Strings 64-256 bytes use appropriately sized char[N]
 * [ ] Strings > 256 bytes use registry.ctx() with lookup ID?
 * [ ] NO Entity-per-Character (strings are single attributes, not N-Items!)
 * [ ] Lookup-only strings use uint32_t hash (entt::hashed_string)
 * [ ] NO std::shared_ptr in components (use Flyweight Pattern via ctx!)
 * [ ] NO void* in components (use Flyweight Pattern via ctx!)
 * [ ] NO uint64_t as pointer concept (use uint32_t ID + ResourceManager via ctx!)
 * [ ] External library objects (shared_ptr, handles) in ResourceManager via ctx()
 * [ ] Component stores ONLY primitive ID (uint32_t) referencing external resource
 */

#include <cstdint>

namespace ase::player {

/**
 * @brief The rate bounds of the catalog table anticheat the detectors judge with
 */
struct PlayerInpCtlgAccComponent {
    float action_rate = 0.0f;       // 1/s - anticheat.max_action_rate: most player actions per second
    float combat_rate = 0.0f;       // 1/s - anticheat.max_combat_rate: most combat actions per second
    float message_rate = 0.0f;      // 1/s - anticheat.max_message_rate: most chat messages per second
    float transaction_rate = 0.0f;  // 1/s - anticheat.max_transaction_rate: most trades per second
    float inventory_rate = 0.0f;    // 1/s - anticheat.max_inventory_rate: most inventory changes per second
};

}  // namespace ase::player
