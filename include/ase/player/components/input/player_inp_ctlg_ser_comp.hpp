#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_ser_comp.hpp
 * @brief       PlayerInpCtlgSerComponent - the serial type ids of the player from the catalog table spawn_wire
 * @description Bridge component on the manager row (PlayerMgrTag): the serialization type id of a player state
 *              blob, copied in every Reception pass by PlayerCtlgFrmSynSystem from the row serial_typ_state of the
 *              table spawn_wire in data/player_catalog.json. The row serial_typ_spawn has no copy here: no system
 *              tags a spawn blob since the spawn is a hub value (ARCH_ASE_HUB_UNI_BCT 2.3, PlayerHubPosSystem
 *              files PLR_SPAWN_X/Z); PlayerCtlgJdgSystem keeps its id apart from the state id on the row itself.
 *              PlayerPstSerSystem stamps a state blob with typ_state, never with a copy in types.hpp
 *              (WRFL_ASE_CONSTANTS, "Ein Katalogwert hat genau einen Ort").
 *
 *              inp = input, ctlg = catalog, ser = serialization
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
 * WHY server_only: PlayerCtlgFrmSynSystem fills it from the catalog index, and its reader PlayerPstSerSystem writes
 * the store of the World tier; no client serializes a player for the store.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgFrmSynSystem reads the catalog rows, writes this Component
 *   - Reader: PlayerPstSerSystem reads this Component (typ_state)
 *
 * CATALOG SOURCE (data/player_catalog.json, table spawn_wire)
 *   serial_typ_state → typ_state    (serial_typ_spawn: judged by PlayerCtlgJdgSystem, counted for the presence)
 *
 * THE PRESENCE IS THE MEASUREMENT. The component stands only while both rows are found; without it no blob is
 * stamped.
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
 * @brief The serial type ids of the player from the catalog table spawn_wire
 */
struct PlayerInpCtlgSerComponent {
    uint32_t typ_state = 0;  // id - spawn_wire.serial_typ_state: serial type of a player state blob
};

}  // namespace ase::player
