#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_span_comp.hpp
 * @brief       PlayerInpCtlgSpanComponent - the spans of a journey leg and rest from the catalog table roam_journey
 * @description Bridge component on the manager row (PlayerMgrTag): the shortest and the longest time a walker holds
 *              one heading and the shortest and the longest pause between two legs, copied in every Ingestion pass by
 *              PlayerCtlgRoamSynSystem from the rows leg_min, leg_max, rest_min and rest_max of the table
 *              roam_journey in data/player_catalog.json. PlayerSimRestSystem, PlayerSimWandSystem and
 *              PlayerLifeRoamIniSystem draw inside these spans, never inside a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      shared
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY shared: PlayerSimRestSystem and PlayerSimWandSystem run on the client as on the server, and the journeys only
 * replay alike when both draw inside the same spans.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgRoamSynSystem reads the catalog rows, writes this Component
 *   - Readers: PlayerSimRestSystem, PlayerSimWandSystem (SHARED), PlayerLifeRoamIniSystem (SERVER-ONLY)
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
 * @brief The spans of a journey leg and rest from the catalog
 */
struct PlayerInpCtlgSpanComponent {
    float leg_min = 0.0f;   // s - roam_journey.leg_min: shortest a single heading is held
    float leg_max = 0.0f;   // s - roam_journey.leg_max: longest a single heading is held
    float rest_min = 0.0f;  // s - roam_journey.rest_min: shortest pause between two legs
    float rest_max = 0.0f;  // s - roam_journey.rest_max: longest pause between two legs
};

}  // namespace ase::player
