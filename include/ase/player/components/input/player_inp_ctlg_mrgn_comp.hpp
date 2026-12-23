#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_mrgn_comp.hpp
 * @brief       PlayerInpCtlgMrgnComponent - the speed margin of the catalog table anticheat the movement detector judges with
 * @description Bridge component on the manager row (PlayerMgrTag): the tolerance factor of the anti-cheat over the
 *              rush gear, copied in every Ingestion pass by PlayerCtlgAccSynSystem from the row speed_margin of the
 *              table anticheat in data/player_catalog.json (found through PlayerCtlgIdxResourceManager).
 *              PlayerAccMovSystem multiplies it with the rush gear movement_gears.rush_mps of
 *              PlayerInpCtlgGearComponent into the highest plausible horizontal speed and the highest plausible step
 *              of one Dynamics pass, never with a copy in types.hpp (WRFL_ASE_CONSTANTS, "Ein Katalogwert hat genau
 *              einen Ort").
 *
 *              inp = input, ctlg = catalog, mrgn = margin
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:100206 - flag impossible motion
 * @created     2026-12-13
 * @modified    2026-12-13
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgAccSynSystem fills it from the catalog index, and its one reader PlayerAccMovSystem is a
 * server_only detector (anti-cheat is server authority; no client system reads the margin).
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *
 * This component is the BRIDGE between:
 *   - Sync System (SERVER-ONLY): PlayerCtlgAccSynSystem reads the catalog row, writes this Component
 *   - Reader: PlayerAccMovSystem (bound = movement_gears.rush_mps * speed_margin)
 *
 * CATALOG SOURCE (data/player_catalog.json, table anticheat)
 *   speed_margin → speed_margin
 *
 * THE PRESENCE IS THE MEASUREMENT. The component stands only while the row is found in the index; without it the
 * movement detector judges nothing rather than judge with a number of its own.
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

namespace ase::player {

/**
 * @brief The speed margin of the catalog table anticheat the movement detector judges with
 */
struct PlayerInpCtlgMrgnComponent {
    float speed_margin = 0.0f;  // factor - anticheat.speed_margin: tolerance over the rush gear (slopes, knockback, latency)
};

}  // namespace ase::player
