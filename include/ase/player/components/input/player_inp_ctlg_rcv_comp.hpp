#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_rcv_comp.hpp
 * @brief       PlayerInpCtlgRcvComponent - the drain bounds of the spawn frame from the catalog table spawn_wire
 * @description Bridge component on the manager row (PlayerMgrTag): the byte length of a whole spawn frame, the most
 *              frames drained per pass and the roam speed that means "spawn and stand", copied in every Reception
 *              pass by PlayerCtlgFrmSynSystem from the rows frame_size, rcv_batch_max and speed_none of the table
 *              spawn_wire in data/player_catalog.json. PlayerSpwnRcvSystem drains and judges a frame with these
 *              numbers, never with a copy in types.hpp (WRFL_ASE_CONSTANTS, "Ein Katalogwert hat genau einen Ort").
 *
 *              inp = input, ctlg = catalog, rcv = receive
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101557 - receive a spawn request
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgFrmSynSystem fills it from the catalog index, and its reader PlayerSpwnRcvSystem drains
 * the inbound lane of the World tier; no client receives a spawn frame.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgFrmSynSystem reads the catalog rows, writes this Component
 *   - Reader: PlayerSpwnRcvSystem reads this Component
 *
 * CATALOG SOURCE (data/player_catalog.json, table spawn_wire)
 *   frame_size → frame_size    rcv_batch_max → batch_max    speed_none → speed_none
 *
 * THE PRESENCE IS THE MEASUREMENT. The component stands only while every row is found; without it the receiver
 * drains no frame.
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
 * @brief The drain bounds of the spawn frame from the catalog table spawn_wire
 */
struct PlayerInpCtlgRcvComponent {
    uint32_t frame_size = 0;   // bytes - spawn_wire.frame_size: length of a whole spawn frame
    uint32_t batch_max = 0;    // frames - spawn_wire.rcv_batch_max: most spawn frames drained in one pass
    float speed_none = 0.0f;   // m/s - spawn_wire.speed_none: roam speed that means "spawn and stand"
};

}  // namespace ase::player
