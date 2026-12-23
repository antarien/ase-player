#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_body_comp.hpp
 * @brief       PlayerInpCtlgBodyComponent - the body of the figure from the catalog tables figure_body and wire_names
 * @description Bridge component on the manager row (PlayerMgrTag): the mass, the fall speed and the sole roughness of
 *              the figure, the hash of its body make and its jump impulse, copied in every Ingestion pass by
 *              PlayerCtlgBodySynSystem from the rows figure_body.mass_kg, fall_mps, rough_m, wire_names.figure_make
 *              and movement_gears.jump_impulse of data/player_catalog.json. PlayerHubWalkSystem files the body and
 *              the jump with ase-physics from these rows, never from a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog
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
 * WHY server_only: PlayerCtlgBodySynSystem fills it from the catalog index, and its reader PlayerHubWalkSystem files
 * the figure with ase-physics on the World tier; no client files a body.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgBodySynSystem reads the catalog rows, writes this Component
 *   - Reader: PlayerHubWalkSystem reads this Component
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
 * @brief The body of the figure from the catalog
 */
struct PlayerInpCtlgBodyComponent {
    float mass_kg = 0.0f;       // kg - figure_body.mass_kg: what gravity and the current act on
    float fall_mps = 0.0f;      // m/s - figure_body.fall_mps: fall speed of the body in still air
    float rough_m = 0.0f;       // m - figure_body.rough_m: roughness of the soles against the ground
    uint32_t make_hash = 0;     // hash - wire_names.figure_make: make of the body ase-physics carries back
    float jump_impulse = 0.0f;  // m/s - movement_gears.jump_impulse: speed of the push off the ground
};

}  // namespace ase::player
