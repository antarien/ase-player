#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_area_comp.hpp
 * @brief       PlayerInpCtlgAreaComponent - the area margins and water depths from the catalog table area_and_water
 * @description Bridge component on the manager row (PlayerMgrTag): the margin a figure keeps from a border of its
 *              loaded raster, the rim band inside it, the chunks an unbound figure walks before its frame is laid
 *              again, and the valid range of a measured water depth, copied in every Ingestion pass by
 *              PlayerCtlgBodySynSystem from the rows area_edge_m, area_rim_m, frame_reach_chunks, water_depth_min
 *              and water_depth_max of data/player_catalog.json. PlayerSimBndySystem, PlayerSimWalkSystem and
 *              PlayerHubWatrSyncSystem read these rows, never a copy in types.hpp.
 *
 *              inp = input, ctlg = catalog
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @usecase     usecase:101612 - keep figure in loaded area
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: PlayerCtlgBodySynSystem fills it from the catalog index; its readers hold the figure inside the
 * loaded raster of the World tier and read the water depth the World tier files.
 *
 * SYN PATTERN (Catalog I/O vs Calculation Separation)
 *   - Sync System (SERVER-ONLY): PlayerCtlgBodySynSystem reads the catalog rows, writes this Component
 *   - Readers: PlayerSimBndySystem (edge_m, rim_m), PlayerSimWalkSystem (reach_chunks), PlayerHubWatrSyncSystem
 *     (depth_min, depth_max)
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
 * @brief The area margins and the water depth range from the catalog
 */
struct PlayerInpCtlgAreaComponent {
    float edge_m = 0.0f;       // m - area_and_water.area_edge_m: margin kept from a border of the loaded raster
    float rim_m = 0.0f;        // m - area_and_water.area_rim_m: band inside a border in which a figure stands on the rim
    int32_t reach_chunks = 0;  // chunks - area_and_water.frame_reach_chunks: walk before the frame is laid again
    float depth_min = 0.0f;    // m - area_and_water.water_depth_min: lowest valid measured water depth
    float depth_max = 0.0f;    // m - area_and_water.water_depth_max: highest valid measured water depth
};

}  // namespace ase::player
