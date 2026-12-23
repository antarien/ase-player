#pragma once

/**
 * ASE ECS COMPONENT
 *
 * @file        player_buf_ctlg_rule_comp.hpp
 * @brief       PlayerBufCtlgRuleComponent - the rule the schema sets for a number place of data/player_catalog.json
 * @description Beside PlayerBufCtlgComponent on the buffer entity of every number place, laid by PlayerIniSystem from
 *              the schema data/player_catalog.schema.json it reads with the catalog: the bounds of the number (lo
 *              from minimum or exclusiveMinimum, hi from maximum), whether it lies above lo (lo_open 1) or from lo on
 *              (0), and whether it is a whole number (whole 1, type integer). A protocol value that stays (const)
 *              carries lo equal to hi. PlayerCtlgJdgSystem holds the number to this rule; the rule has its one place
 *              in the schema, and no constant repeats it.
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
 * @brief The bounds of a read number row and how it is held to them
 */
struct PlayerBufCtlgRuleComponent {
    float lo = 0.0f;       // lower bound of the number (schema minimum, exclusiveMinimum or const)
    float hi = 0.0f;       // upper bound of the number (schema maximum or const)
    float lo_open = 0.0f;  // 1: the number lies above lo (exclusiveMinimum), 0: from lo on
    float whole = 0.0f;    // 1: the number is a whole number (schema type integer)
};

}  // namespace ase::player
