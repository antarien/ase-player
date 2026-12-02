#pragma once

/**
 * ASE ECS COMPONENT (STATE)
 *
 * @file        player_stat_obsv_medm_comp.hpp
 * @brief       PlayerStatObsvMedmComponent - the media counts the observation line logged last, and its heartbeats
 * @description PlayerLogObsvSystem logs its first count line once per change (register F1522,
 *              PLAN_ASE_VIVARIUM_PHASE_13_LOG). Beside the gait counts (PlayerStatObsvGaitComponent) the line
 *              carries the media: figures falling and figures standing in water. This row holds them as logged
 *              last, and the heartbeats the logged counts held; the next line names that number, the stop names
 *              the counts that stand.
 *
 * stat = statistics, obsv = observation, medm = medium
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state
 * @parity      server_only
 * @design      DSGN_030
 * @usecase     usecase:5130 - play a character
 * @actor       SS/PC
 * @register    F1522
 * @created     2026-12-02
 * @modified    2026-12-02
 * @version     00.00.00.00000 [seed]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: its one writer, PlayerLogObsvSystem, is server_only (codegen.json systems.server_only).
 * A ROW OF ITS OWN, LIKE THE COURSE IN PlayerStaYawComponent: the counts the line logged last are their own
 * matter with their own writer, never part of the figure rows they count.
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
 * @brief PlayerStatObsvMedmComponent - the media counts of the first observation line as logged last, and the
 *        heartbeats they held. No hub value: the row lives on the player manager (PlayerMgrTag) and has one
 *        reader, PlayerLogObsvSystem.
 */
struct PlayerStatObsvMedmComponent {
    uint32_t fall = 0;   // Figures falling, as last logged
    uint32_t water = 0;  // Figures standing in water (PlayerStndWatrTag), as last logged
    uint32_t beats = 0;  // Heartbeats the logged counts held, the logging one included (0: nothing logged yet)
};

}  // namespace ase::player
