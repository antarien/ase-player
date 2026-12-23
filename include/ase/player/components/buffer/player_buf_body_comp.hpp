#pragma once

/**
 * ASE ECS COMPONENT (BUFFER)
 *
 * @file        player_buf_body_comp.hpp
 * @brief       PlayerBufBodyComponent - the body a newly placed figure files once with ase-physics
 * @description Bridge component: mass, fall speed, make and sole roughness of a figure, laid by
 *              PlayerSimWalkSystem from the catalog rows of figure_body and wire_names.figure_make
 *              (PlayerInpCtlgBodyComponent on the manager) on a figure that was put somewhere (PlayerBodyReqTag).
 *              PlayerHubWalkSystem files it unchanged on the row HUB_PHYS_REG_BODY_ADD_FIGR and removes it; its
 *              presence is the filing order of this pass.
 *
 *              buf = buffer, body = body
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    communication
 * @parity      server_only
 * @design      DSGN_030
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * SYN PATTERN (Hub I/O vs Calculation Separation)
 *
 * This component is the BRIDGE between:
 *   - Calc System (SERVER-ONLY): PlayerSimWalkSystem lays the body of a placed figure
 *   - Hub System (SERVER-ONLY): PlayerHubWalkSystem files it unchanged, then removes it
 *
 * HUB TARGET (row HUB_PHYS_REG_BODY_ADD_FIGR on the figure entity)
 *   mass_kg   → HUB_PHYS_REG_BODY_ADD_MASS     fall_mps → HUB_PHYS_REG_BODY_ADD_FALL
 *   make_hash → HUB_PHYS_REG_BODY_ADD_MAKE     rough_m  → HUB_PHYS_REG_BODY_ADD_ROUGH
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
 * @brief The body a newly placed figure files once with ase-physics
 */
struct PlayerBufBodyComponent {
    float mass_kg = 0.0f;     // kg - mass of the figure (figure_body.mass_kg)
    float fall_mps = 0.0f;    // m/s - fall speed of the figure in still air (figure_body.fall_mps)
    uint32_t make_hash = 0;   // hash of the make name (wire_names.figure_make)
    float rough_m = 0.0f;     // m - roughness of the soles (figure_body.rough_m)
};

}  // namespace ase::player
