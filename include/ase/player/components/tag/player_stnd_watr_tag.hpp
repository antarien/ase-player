#pragma once

/**
 * ASE ECS COMPONENT (TAG)
 *
 * @file        player_stnd_watr_tag.hpp
 * @brief       PlayerStndWatrTag - the figure stands in water
 * @description State tag of a figure: the cell under it carries water (CAUSA_ASE_HYDRO, "Wasser je Ort",
 *              item 6). Laid by PlayerStaStsSystem while PlayerInpWatrComponent.depth_m lies above
 *              the catalog row area_and_water.water_dry, taken off when the depth falls to it or the measurement is withdrawn.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    tag
 * @parity      shared
 * @design      DSGN_030
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-11-14
 * @modified    2026-12-12
 * @version     00.01.42.00093 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * KUERZEL AUS DER TAXONOMIE: "stand": "stnd" (03_act_action), "water": "watr" (04_ent_entity), nachgeschlagen.
 *
 * ECS TAG COMPLIANCE
 *
 * [ ] DATA fields ONLY - No methods (empty struct for tags)
 * [ ] NO .cpp file - Header-only
 * [ ] ONLY zero-initialization - N/A (no fields)
 * [ ] No magic numbers in defaults - N/A (no fields)
 * [ ] Entity references - N/A (no fields)
 * [ ] Single responsibility - N/A (marker only)
 * [ ] No God-Component - N/A (no fields)
 * [ ] Large data uses pointer pattern - N/A (no data)
 * [ ] Large data in registry.ctx() - N/A (Tags have no data)
 * [ ] Tag structs end with Tag suffix
 * [ ] Filename: player_stnd_watr_tag.hpp (module FULL, tax 3-4 chars)
 * [ ] Filename: prefix/suffix NOT abbreviated, words between = 3-4 chars
 * [ ] Struct name: PlayerStndWatrTag (PascalCase)
 * [ ] Struct name: Remove tag_ from middle, add Tag suffix
 * [ ] 1 File = 1 Component
 * [ ] File in tag/ subfolder (with optional deeper hierarchy)
 * [ ] Per-entity runtime values use state/ components (NOT types.hpp!)
 * [ ] SHARED components listed in codegen.json components.shared
 * [ ] Pointer components in codegen.json components.server_only
 * [ ] Tag replaces `bool is_*` or `bool has_*` field in Component
 * [ ] Tag replaces `uint8_t *_type` field with if-chain dispatch
 * [ ] Systems use View filter instead of if-else inside loop
 * [ ] INCLUDE: registry.view<Component, ThisTag>()
 * [ ] EXCLUDE: registry.view<Component>(entt::exclude<ThisTag>)
 * [ ] NO if (entity.has<Tag>) inside loop - use filtered View!
 * [ ] NO switch/case on type - use separate View per Tag!
 * [ ] Each state = separate Tag + separate View in System
 * [ ] N-item support via Entity-per-Item + Tags
 */

namespace ase::player {

/**
 * @brief PlayerStndWatrTag - the figure stands in water
 *
 * State: the cell under the figure carries water (GIS_HYD_CELL_DEPTH above the row area_and_water.water_dry)
 * Filter: PlayerLogObsvSystem (figures in water in the observation line)
 * Added: PlayerStaStsSystem, while the depth lies above the row area_and_water.water_dry
 * Removed: PlayerStaStsSystem, when the depth falls to it or PlayerInpWatrComponent is withdrawn
 */
struct PlayerStndWatrTag {};

}  // namespace ase::player
