#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_buf_ctlg_comp.hpp
 * @brief       PlayerBufCtlgComponent - one read row of data/player_catalog.json while it waits for its judgment
 * @description One entity per row of the catalog before it is judged (entity per item), laid by PlayerIniSystem in
 *              Initialization: the hash of its table and of its own name, its place in the file, the field bits the
 *              reading found and the number of a number row. A number row carries the rule it holds beside it
 *              (PlayerBufCtlgRuleComponent), a text row its catalog text (PlayerBufCtlgTxtComponent).
 *              PlayerCtlgJdgSystem judges the rows whole: a faulty catalog takes every buffer row away, a sound one
 *              turns each into its row entity and empties the buffer storages.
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
 * @version     00.00.02.00002 [refine]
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
 * @brief The table, the name, the place, the found fields and the number of one read catalog row
 */
struct PlayerBufCtlgComponent {
    uint32_t found = 0;       // PLY_CTLG_FLD_* bits of the fields the reading found in the row
    uint32_t table_hash = 0;  // entt::hashed_string of the table the row stands in
    uint32_t key_hash = 0;    // entt::hashed_string of the row name ("key")
    uint32_t place = 0;       // running number of the row in the file, named by the judge when the row breaks a rule
    float value = 0.0f;       // number of a number row ("value")
};

}  // namespace ase::player
