#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_dat_num_comp.hpp
 * @brief       PlayerDatNumComponent - one number row from data/player_catalog.json
 * @description One entity per number row of the catalog (every number place the schema
 *              data/player_catalog.schema.json names): the hash of its table name, the hash of its row name and the
 *              number of its row, laid once by PlayerCtlgJdgSystem when the whole catalog is sound. The row entity
 *              carries no player tag, so no view of the figures touches it.
 *
 * dat = data (definition)
 *
 * META
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    ecs/component/componenttype
 * @parity      shared
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00002 [feat]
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
 * @brief The table, the name and the number of one laid catalog row
 */
struct PlayerDatNumComponent {
    uint32_t table_hash = 0;  // entt::hashed_string of the table name in the file (figure_body, movement_gears, ...)
    uint32_t key_hash = 0;    // entt::hashed_string of the row name in the file (mass_kg, walk_mps, ...)
    float value = 0.0f;       // the number of the row, inside the bound the schema sets for its place
};

}  // namespace ase::player
