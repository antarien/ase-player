#pragma once

/**
 * ASE ECS COMPONENT (BUFFER)
 *
 * @file        player_buf_walk_jump_comp.hpp
 * @brief       PlayerBufWalkJumpComponent - the jump impulse a walking figure files in this pass
 * @description Bridge component: the jump impulse of a walking figure, settled by PlayerSimWalkSystem in every
 *              pass: the catalog row figure_body.jump_impulse (PlayerInpCtlgBodyComponent on the manager) for a
 *              figure that asked to jump (PlayerJumpReqTag), 0 for every other figure. PlayerHubWalkSystem writes it
 *              unchanged onto HUB_PHYS_WALK_JUMP of the row HUB_PHYS_WALK.
 *
 *              buf = buffer, walk = walk, jump = jump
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
 *   - Calc System (SERVER-ONLY): PlayerSimWalkSystem decides the impulse of the pass
 *   - Hub System (SERVER-ONLY): PlayerHubWalkSystem writes it unchanged onto the row
 *
 * HUB TARGET (row HUB_PHYS_WALK on the figure entity)
 *   impulse → HUB_PHYS_WALK_JUMP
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

namespace ase::player {

/**
 * @brief The jump impulse a walking figure files in this pass
 */
struct PlayerBufWalkJumpComponent {
    float impulse = 0.0f;  // N*s - jump impulse of this pass, 0 without a jump (HUB_PHYS_WALK_JUMP)
};

}  // namespace ase::player
