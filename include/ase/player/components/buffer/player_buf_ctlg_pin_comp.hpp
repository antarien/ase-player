#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_buf_ctlg_pin_comp.hpp
 * @brief       PlayerBufCtlgPinComponent - what the schema pins at one place of data/player_catalog.json
 * @description Beside PlayerBufCtlgComponent on the buffer entity of every place the schema
 *              data/player_catalog.schema.json names (table and position in it), laid by PlayerIniSystem from the
 *              schema the start reads with the catalog: the hash of the row name the place must carry (key const) and,
 *              on a text place, the hash of its fixed text (text const). PlayerCtlgJdgSystem refuses the whole catalog
 *              when a row does not carry the name of its place or a text row not the fixed text of its place.
 *
 * buf = buffer, ctlg = catalog
 *
 * META
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    persistence/serialization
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
 * ECS COMPONENT COMPLIANCE
 *
 * [ ] DATA fields ONLY - No methods
 * [ ] NO .cpp file - Header-only
 * [ ] ONLY zero-initialization (= 0, = 0.0f, = false, = {})
 * [ ] No magic numbers in defaults (use types.hpp constants)
 * [ ] Entity references initialized to InvalidEntityId (systems set values)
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
 * @brief The row name and the fixed text the schema pins at one catalog place
 */
struct PlayerBufCtlgPinComponent {
    uint32_t key_hash = 0;   // entt::hashed_string of the row name the place must carry (schema key const)
    uint32_t text_hash = 0;  // entt::hashed_string of the fixed text of a text place (schema text const), 0 elsewhere
};

}  // namespace ase::player
