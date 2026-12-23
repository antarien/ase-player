#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_cmb_raw_comp.hpp
 * @brief       The movement restriction values the combat star carries for a player figure, as read
 * @description Bridge component: PlayerCmbSynSystem reads slow flag, slow intensity, frost factor,
 *              landing stun and blunder stun of the combat star into this row, each value inside the
 *              star's share range (stuns not negative) or FloatNotFound; PlayerCtrlCmbSystem weighs
 *              them against the catalog rows of combat_restriction and writes PlayerInpCmbComponent
 *              (SYN Pattern).
 *
 * cmb = combat, raw = as the star carries it
 *
 * META
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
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
 *   - Sync System (SERVER-ONLY): PlayerCmbSynSystem reads the Hub, writes this Component
 *   - Calc System: PlayerCtrlCmbSystem reads this Component, writes PlayerInpCmbComponent
 *
 * Hub Keys read into it:
 *   CMB_SLW_ACTIVE          → slow_active     (share, the slow flag)
 *   CMB_SLW_INTENSITY       → slow_intensity  (share of the target speed taken by the slow)
 *   CMB_FRZ_STA_SLOW_FACTOR → freeze_slow     (share of the target speed taken by frost)
 *   CMB_LANDING_STUN        → landing_stun    (seconds, not negative)
 *   CMB_PATZER_STUN         → patzer_stun     (seconds, not negative)
 *
 * FloatNotFound IS "THE STAR CARRIES NO JUDGEABLE VALUE": a key the star does not carry for the figure,
 * or a value outside its range, which the sync reports. The calc system reads it as not afflicted.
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
 * @brief The combat star's movement restriction of a player figure, as read and range tested.
 *
 * Laid every Ingestion pass by PlayerCmbSynSystem on every figure that gets a movement input.
 */
struct PlayerInpCmbRawComponent {
    float slow_active = 0.0f;     // Slow flag of the star, a share, or FloatNotFound (CMB_SLW_ACTIVE)
    float slow_intensity = 0.0f;  // Slow share of the target speed, or FloatNotFound (CMB_SLW_INTENSITY)
    float freeze_slow = 0.0f;     // Frost share of the target speed, or FloatNotFound (CMB_FRZ_STA_SLOW_FACTOR)
    float landing_stun = 0.0f;    // Landing stun seconds, or FloatNotFound (CMB_LANDING_STUN)
    float patzer_stun = 0.0f;     // Blunder recovery seconds, or FloatNotFound (CMB_PATZER_STUN)
};

}  // namespace ase::player
