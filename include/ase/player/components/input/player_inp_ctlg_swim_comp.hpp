#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_swim_comp.hpp
 * @brief       PlayerInpCtlgSwimComponent - the stored swimming state and the eye height from the catalog
 * @description Bridge component on the manager row (PlayerMgrTag): the stored state number of a swimming figure and
 *              the eye height of the figure, copied in every Ingestion pass by PlayerCtlgBodySynSystem from the rows
 *              state_values.swimming and movement_gears.eye_height of data/player_catalog.json. Water under the
 *              figure deeper than its eyes lifts it off its soles: PlayerStaStsSystem then stores the swimming
 *              state, never a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog, swim = swimming
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgBodySynSystem fills it from the catalog index; its reader sets the stored state of a
 * figure on the World tier.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgBodySynSystem reads the catalog rows, writes this Component
 *   - Reader: PlayerStaStsSystem (swimming, eye_m) against PlayerInpWatrComponent.depth_m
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
 * @brief The stored swimming state and the eye height from the catalog
 */
struct PlayerInpCtlgSwimComponent {
    uint32_t swimming = 0;  // state - state_values.swimming: stored state of a figure in water above its eyes
    float eye_m = 0.0f;     // m - movement_gears.eye_height: water deeper than this lifts the figure off its soles
};

}  // namespace ase::player
