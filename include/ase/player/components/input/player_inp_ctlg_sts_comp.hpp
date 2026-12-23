#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_sts_comp.hpp
 * @brief       PlayerInpCtlgStsComponent - the stored state numbers and the dry depth from the catalog
 * @description Bridge component on the manager row (PlayerMgrTag): the stored state numbers of a figure on the ground,
 *              jumping and falling, and the depth at or below which a cell carries no water, copied in every
 *              Ingestion pass by PlayerCtlgBodySynSystem from the rows state_values.ground, jumping, falling and
 *              area_and_water.water_dry of data/player_catalog.json; the swimming state stands in
 *              PlayerInpCtlgSwimComponent. PlayerStaStsSystem, PlayerLifeSpwnSystem and
 *              PlayerLogObsvSystem read these rows, never a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog, sts = status
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00002 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgBodySynSystem fills it from the catalog index; its readers set and count the stored
 * state of a figure on the World tier.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgBodySynSystem reads the catalog rows, writes this Component
 *   - Readers: PlayerStaStsSystem (ground, jumping, falling, dry_m), PlayerLifeSpwnSystem (ground),
 *     PlayerLogObsvSystem (jumping, falling)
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
 * @brief The stored state numbers and the dry depth from the catalog
 */
struct PlayerInpCtlgStsComponent {
    uint32_t ground = 0;   // state - state_values.ground: stored state of a figure on the ground
    uint32_t jumping = 0;  // state - state_values.jumping: stored state of a jumping figure
    uint32_t falling = 0;  // state - state_values.falling: stored state of a falling figure
    float dry_m = 0.0f;    // m - area_and_water.water_dry: depth at or below which a cell carries no water
};

}  // namespace ase::player
