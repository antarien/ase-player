#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_gear_comp.hpp
 * @brief       PlayerInpCtlgGearComponent - the movement gears of the figure from the catalog table movement_gears
 * @description Bridge component on the manager row (PlayerMgrTag): the walking, running and rushing speed, the turn
 *              rate and the speed below which a figure counts as standing still, copied in every Ingestion pass by
 *              PlayerCtlgGearSynSystem from the rows walk_mps, run_mps, rush_mps, turn_rate and vel_epsilon of the
 *              table movement_gears in data/player_catalog.json. PlayerCtrlMovSystem, PlayerStaGaitSystem,
 *              PlayerSimStndSystem, PlayerCtrlTurnSystem, PlayerCtrlInpSystem and PlayerLifeRoamIniSystem read
 *              these rows, never a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      shared
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY shared: the shared systems PlayerCtrlMovSystem, PlayerStaGaitSystem and PlayerSimStndSystem run on the client
 * as on the server and must read the same gears; the server sync lays them on the manager row, which the client
 * receives like PlayerInpChnkCnstComponent.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgGearSynSystem reads the catalog rows, writes this Component
 *   - Readers (SHARED and SERVER-ONLY): the systems named above read this Component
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
 * @brief The movement gears of the figure from the catalog
 */
struct PlayerInpCtlgGearComponent {
    float walk_mps = 0.0f;     // m/s - movement_gears.walk_mps: walking speed of a person
    float run_mps = 0.0f;      // m/s - movement_gears.run_mps: jogging speed, above the walk gear
    float rush_mps = 0.0f;     // m/s - movement_gears.rush_mps: racing speed, its own gear above the run
    float turn_rate = 0.0f;    // rad/s - movement_gears.turn_rate: how fast the figure turns
    float vel_epsilon = 0.0f;  // m/s - movement_gears.vel_epsilon: below this speed the figure counts as still
};

}  // namespace ase::player
