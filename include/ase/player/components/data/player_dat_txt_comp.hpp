#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_dat_txt_comp.hpp
 * @brief       PlayerDatTxtComponent - one text row from data/player_catalog.json
 * @description One entity per text row of the catalog (roam_mix_words and wire_names): the hash of its table name,
 *              the hash of its row name, the hash of its catalog text, and the word a text written as a hexadecimal
 *              number "0x..." stands for (the mixer words of the walker draw exceed what a float carries exactly),
 *              laid once by PlayerCtlgJdgSystem when the whole catalog is sound. The text equals the fixed text the
 *              schema data/player_catalog.schema.json pins at its place.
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
 * @version     00.00.01.00003 [feat]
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
 * @brief The table, the name, the text hash and the word of one laid catalog text row
 */
struct PlayerDatTxtComponent {
    uint32_t table_hash = 0;  // entt::hashed_string of the table name in the file (roam_mix_words, wire_names)
    uint32_t key_hash = 0;    // entt::hashed_string of the row name in the file (seed, channel_spawn, ...)
    uint32_t text_hash = 0;   // entt::hashed_string of the catalog text; PlayerCtlgIdxResourceManager::get_text holds it
    uint32_t word = 0;        // the number a text "0x..." stands for (mixer words of the walker draw), 0 for other texts
};

}  // namespace ase::player
