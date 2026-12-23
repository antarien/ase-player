#pragma once

/**
 * ASE ECS COMPONENT (TAG)
 *
 * @file        player_roam_chng_tag.hpp
 * @brief       PlayerRoamChngTag - the clock of the walker's phase ran out and its phase changes in this pass
 * @description Marker of one pass of PlayerSimRestSystem or PlayerSimWandSystem. The first walk of the system sets it
 *              on a walker whose rest or leg clock ran out, on at most as many walkers as the catalog row
 *              roam_journey.defer_batch_max admits (PlayerInpCtlgDrwComponent.batch_max); the second walk over
 *              exactly these walkers draws the next leg or rest and moves the phase tag; the system clears the
 *              marker at the end of the same pass. A walker the batch did not admit keeps its phase tag and changes
 *              in the next pass. No fixed array holds the walkers between the two walks: every one is its own
 *              entity with this marker (Entity-per-Item).
 *
 *              roam = roaming journey, chng = change
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    tag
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
 * [ ] Filename: player_roam_chng_tag.hpp (module FULL, tax 3-4 chars)
 * [ ] Filename: prefix/suffix NOT abbreviated, words between = 3-4 chars
 * [ ] Struct name: PlayerRoamChngTag (PascalCase)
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
 * @brief PlayerRoamChngTag - the phase of the walker changes in this pass
 *
 * State: the rest or leg clock ran out and the batch of this pass admitted the walker
 * Filter: the second walk of PlayerSimRestSystem and of PlayerSimWandSystem iterates exactly these walkers
 * Added: the first walk of the same system, at most PlayerInpCtlgDrwComponent.batch_max per pass
 * Removed: the same system at the end of the same pass (registry.clear)
 */
struct PlayerRoamChngTag {};

}  // namespace ase::player
