#pragma once

/**
 * ASE ECS COMPONENT (BUFFER)
 *
 * @file        player_buf_roam_comp.hpp
 * @brief       PlayerBufRoamComponent - the walker input of this pass, settled from its phase and its gear
 * @description Bridge component: the forward magnitude and the sprint reading of a backend-driven walker, settled by
 *              PlayerSimRoamInpSystem in every pass from the phase tags (PlayerRoamWandTag, PlayerRoamRestTag), the
 *              gear tag (PlayerRoamRunTag) and the catalog rows roam_journey.input_still and input_engaged
 *              (PlayerInpCtlgKeyComponent on the manager). PlayerHubRoamSystem writes both under the walker as
 *              PLR_INP_FWD and PLR_INP_SPRINT and decides nothing.
 *
 *              buf = buffer, roam = roaming walker
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    communication
 * @parity      server_only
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
 *   - Calc System (SERVER-ONLY): PlayerSimRoamInpSystem settles magnitude and gear reading
 *   - Hub System (SERVER-ONLY): PlayerHubRoamSystem writes them under the walker
 *
 * HUB TARGET
 *   forward → PLR_INP_FWD     sprint → PLR_INP_SPRINT   (owner = the walker's entity id)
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
 * @brief The walker input of this pass, settled from its phase and its gear
 */
struct PlayerBufRoamComponent {
    float forward = 0.0f;  // forward magnitude: the errand's while a leg is walked, input_still while it rests
    float sprint = 0.0f;   // sprint reading: input_engaged in the running gear, input_still otherwise
};

}  // namespace ase::player
