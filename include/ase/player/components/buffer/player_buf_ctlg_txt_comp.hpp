#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_buf_ctlg_txt_comp.hpp
 * @brief       PlayerBufCtlgTxtComponent - the catalog text a read text row of data/player_catalog.json carries
 * @description Beside PlayerBufCtlgComponent on the buffer entity of every text row (roam_mix_words, wire_names), laid
 *              by PlayerIniSystem: the hash of the non-empty catalog text under "text". PlayerCtlgJdgSystem turns it
 *              into PlayerDatTxtComponent::text_hash of the row entity when the catalog is sound.
 *
 * buf = buffer, ctlg = catalog, txt = text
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
 * @brief The hash of the catalog text of a read text row
 */
struct PlayerBufCtlgTxtComponent {
    uint32_t text_hash = 0;  // entt::hashed_string of the catalog text ("text"); its characters stand in the catalog index
    uint32_t word = 0;       // the number a text "0x..." stands for, read by the loader; 0 for other texts
};

}  // namespace ase::player
