#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_scal_comp.hpp
 * @brief       PlayerInpCtlgScalComponent - the speed factors of the combat restriction from the catalog
 * @description Bridge component on the manager row (PlayerMgrTag): the speed factor of a figure without restriction
 *              and of a figure a running stun holds in place, copied in every Ingestion pass by
 *              PlayerCtlgGearSynSystem from the rows scale_full and scale_held of the table combat_restriction in
 *              data/player_catalog.json. PlayerCtrlMovSystem scales the target speed with these rows, never with a
 *              copy in types.hpp.
 *
 *              inp = input, ctlg = catalog, scal = scale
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
 * WHY shared: PlayerCtrlMovSystem runs on the client as on the server and must scale the speed alike.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgGearSynSystem reads the catalog rows, writes this Component
 *   - Reader (SHARED): PlayerCtrlMovSystem reads this Component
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
 * @brief The speed factors of the combat restriction from the catalog
 */
struct PlayerInpCtlgScalComponent {
    float scale_full = 0.0f;  // factor - combat_restriction.scale_full: speed factor of a figure without restriction
    float scale_held = 0.0f;  // factor - combat_restriction.scale_held: speed factor of a figure a stun holds
};

}  // namespace ase::player
