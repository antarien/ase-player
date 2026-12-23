#pragma once

/**
 * ASE ECS COMPONENT (STATE)
 *
 * @file        player_sta_gait_comp.hpp
 * @brief       PlayerStaGaitComponent - where the horizontal speed of a figure stands between its gears
 * @description The place of the granted horizontal speed on the gait scale of ase-player: the catalog row
 *              gait_scale.stand at rest, gait_scale.walk at the walking gear movement_gears.walk_mps,
 *              gait_scale.run at the running gear movement_gears.run_mps, in proportion between them,
 *              and beyond the running gear in proportion to the speed. PlayerStaGaitSystem writes it in the
 *              same pass as the gait tag, PlayerHubMotnSystem files it as HUB_PLR_MOTN_GAIT.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state
 * @parity      shared
 * @design      DSGN_030
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-12-01
 * @modified    2026-12-12
 * @version     00.00.02.00003 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * THE TAG SAYS WHICH GAIT, THE PLACE SAYS HOW FAR (P0773). The gait tags jump: stand to walk at
 * the catalog row movement_gears.min_speed, walk to run halfway between the gears. A host that mixed its clips by the tag
 * alone played the full walking stride at 0.1 m/s and at 5.9 m/s, and changed to the running stride in one
 * frame. The speeds of the gears belong to the engine; the place on this scale carries them to every reader
 * without a reader keeping a walking speed of its own: a host lays its idle, walk and run clips on the three
 * points of the scale, and a figure that walks at the walking gear shows exactly the walking clip. Like the
 * course in PlayerStaYawComponent, the place lives in a row of its own beside the speed it is read from.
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
 * [ ] Large data uses pointer pattern (uint64_t ptr = 0)
 * [ ] Large data in registry.ctx()? (component has only lookup ID!)
 * [ ] Tag structs end with Tag suffix - N/A (not a tag)
 * [ ] Filename: player_sta_gait_comp.hpp (module FULL, tax 3-4 chars)
 * [ ] Filename: prefix/suffix NOT abbreviated, words between = 3-4 chars
 * [ ] Struct name derived from filename (snake_case to PascalCase)
 * [ ] 1 File = 1 Component
 * [ ] File in correct category subfolder
 * [ ] Per-entity runtime values use state/ components (NOT types.hpp!)
 * [ ] SHARED components listed in codegen.json components.shared
 * [ ] Pointer components in codegen.json components.server_only
 * [ ] Strings < 64 bytes use char[N] fixed arrays
 * [ ] Strings 64-256 bytes use appropriately sized char[N]
 * [ ] Strings > 256 bytes use Pointer Pattern (uint64_t ptr, uint16_t len)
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
 * @brief PlayerStaGaitComponent - the place of the horizontal speed on the gait scale
 *
 * Kept apart from the speed (PlayerStaVelComponent), because the speed has several writers and the place has
 * one: PlayerStaGaitSystem, which decides the gait from that speed.
 */
struct PlayerStaGaitComponent {
    float pos = 0.0f;  // Place on the gait scale: row gait_scale.stand at rest, .walk at the walking gear, .run at the running gear
};

}  // namespace ase::player
