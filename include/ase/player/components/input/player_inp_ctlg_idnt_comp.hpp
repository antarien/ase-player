#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_idnt_comp.hpp
 * @brief       PlayerInpCtlgIdntComponent - the start of the player id of a host entry from the catalog table wire_names
 * @description Bridge component on the manager row (PlayerMgrTag): the hash of the text a player id of a host entry
 *              starts with, before the seat in decimal, filled in every Reception pass by PlayerCtlgFrmSynSystem from
 *              the text row wire_names.seat_prefix of data/player_catalog.json. The characters stand once in the
 *              catalog index (PlayerCtlgIdxResourceManager::get_text, flyweight in registry.ctx()); PlayerHubSpwnSystem
 *              takes them there under this hash and builds the player id of a host entry with them.
 *
 *              inp = input, ctlg = catalog, idnt = identity
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101557 - receive a spawn request
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgFrmSynSystem fills it from the catalog index, and its reader PlayerHubSpwnSystem turns a
 * host row of the World tier into a spawn request; no client builds a player id.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgFrmSynSystem reads the catalog row, writes this Component
 *   - Reader: PlayerHubSpwnSystem reads this Component and the text under its hash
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
 * @brief The start of the player id of a host entry from the catalog, as the hash of its text
 */
struct PlayerInpCtlgIdntComponent {
    uint32_t prefix_hash = 0;  // hash - wire_names.seat_prefix: text the player id of a host entry starts with
};

}  // namespace ase::player
