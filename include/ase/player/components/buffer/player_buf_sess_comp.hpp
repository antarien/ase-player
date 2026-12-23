#pragma once

/**
 * ASE ECS COMPONENT (BUFFER)
 *
 * @file        player_buf_sess_comp.hpp
 * @brief       PlayerBufSessComponent - the session index slot a live figure is published under in this pass
 * @description Bridge component: the Hub owner of the session index slot of a live figure, the hash of
 *              "PLR_ACTIVE_<slot>", settled by PlayerSimSessSystem in every pass within the bounds of the catalog
 *              table session_index (PlayerInpCtlgSessComponent on the manager). PlayerHubSessRegSystem writes the
 *              figure's entity id under it as PLR_OWNER. A figure without the row has no slot in this pass.
 *
 *              buf = buffer, sess = session
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    communication
 * @parity      server_only
 * @usecase     usecase:5130 - play a character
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
 *   - Calc System (SERVER-ONLY): PlayerSimSessSystem gives the slot and builds its owner key
 *   - Hub System (SERVER-ONLY): PlayerHubSessRegSystem writes PLR_OWNER under that owner
 *
 * HUB TARGET
 *   owner_key → owner of PLR_OWNER (the value written is the figure's own entity id)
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
 * @brief The session index slot a live figure is published under in this pass
 */
struct PlayerBufSessComponent {
    uint32_t owner_key = 0;  // hash of "PLR_ACTIVE_<slot>", the Hub owner of PLR_OWNER for this figure
};

}  // namespace ase::player
