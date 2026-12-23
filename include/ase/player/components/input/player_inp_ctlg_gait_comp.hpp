#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_gait_comp.hpp
 * @brief       PlayerInpCtlgGaitComponent - the points of the gears on the gait scale from the catalog table gait_scale
 * @description Bridge component on the manager row (PlayerMgrTag): the place of a figure at rest, at the walking,
 *              the running and the rushing gear on the gait scale a host lays its clips on, copied in every Ingestion
 *              pass by PlayerCtlgGearSynSystem from the rows stand, walk, run and rush of the table gait_scale in
 *              data/player_catalog.json. PlayerStaGaitSystem reads these rows, never a copy in types.hpp.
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
 * WHY shared: PlayerStaGaitSystem runs on the client as on the server and must place the gears on the same scale.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgGearSynSystem reads the catalog rows, writes this Component
 *   - Reader (SHARED): PlayerStaGaitSystem reads this Component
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
 * @brief The points of the gears on the gait scale from the catalog
 */
struct PlayerInpCtlgGaitComponent {
    float stand = 0.0f;  // place - gait_scale.stand: a figure at rest
    float walk = 0.0f;   // place - gait_scale.walk: a figure at the walking gear
    float run = 0.0f;    // place - gait_scale.run: a figure at the running gear
    float rush = 0.0f;   // place - gait_scale.rush: a figure at the rushing gear
};

}  // namespace ase::player
