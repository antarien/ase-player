#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_sess_comp.hpp
 * @brief       PlayerInpCtlgSessComponent - the session index bounds from the catalog table session_index
 * @description Bridge component on the manager row (PlayerMgrTag): how many session index slots are published, how
 *              many characters a built key "PLR_ACTIVE_<i>" may hold and how many decimal digits a slot index may
 *              carry, copied in every Reception pass by PlayerCtlgFrmSynSystem from the rows slot_max, key_max and
 *              digit_max of the table session_index in data/player_catalog.json. PlayerHubSessRegSystem publishes
 *              and builds its keys with these rows, never with a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog, sess = session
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
 * WHY server_only: PlayerCtlgFrmSynSystem fills it from the catalog index, and its reader PlayerHubSessRegSystem
 * publishes the session index of the World tier into the hub; no client builds a session key.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgFrmSynSystem reads the catalog rows, writes this Component
 *   - Reader: PlayerHubSessRegSystem reads this Component
 *
 * CATALOG SOURCE (data/player_catalog.json, table session_index)
 *   slot_max → slot_max    key_max → key_max    digit_max → digit_max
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
 * @brief The session index bounds of the player from the catalog table session_index
 */
struct PlayerInpCtlgSessComponent {
    uint32_t slot_max = 0;   // slots - session_index.slot_max: most PLR_ACTIVE_<i> index slots published
    uint32_t key_max = 0;    // characters - session_index.key_max: room of a built key "PLR_ACTIVE_<i>"
    uint32_t digit_max = 0;  // digits - session_index.digit_max: decimal digits a slot index may carry
};

}  // namespace ase::player
