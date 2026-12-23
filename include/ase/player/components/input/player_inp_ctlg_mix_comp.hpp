#pragma once

/**
 * ASE ECS COMPONENT (INPUT)
 *
 * @file        player_inp_ctlg_mix_comp.hpp
 * @brief       PlayerInpCtlgMixComponent - the seed and the axis mixers of the walker draw from the catalog table roam_mix_words
 * @description Bridge component on the manager row (PlayerMgrTag): the seed of the walker draw and the mixer words of
 *              its leg, rest, turn and side axes, copied in every Ingestion pass by PlayerCtlgRoamSynSystem from the
 *              words of the text rows seed, mix_leg, mix_rest, mix_turn and mix_side of the table roam_mix_words in
 *              data/player_catalog.json (a word exceeds what a float carries exactly, so the catalog writes it as a
 *              text "0x..." and the loader reads its word). PlayerSimRestSystem, PlayerSimWandSystem and
 *              PlayerLifeRoamIniSystem draw with these words, never with a copy in types.hpp.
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
 * WHY shared: the journeys of server and client replay alike only when both draw with the same words.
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
 * @brief The seed and the axis mixers of the walker draw from the catalog
 */
struct PlayerInpCtlgMixComponent {
    uint32_t seed = 0;      // word - roam_mix_words.seed: the walk seed
    uint32_t mix_leg = 0;   // word - roam_mix_words.mix_leg: mixer of the leg-length axis
    uint32_t mix_rest = 0;  // word - roam_mix_words.mix_rest: mixer of the rest-length axis
    uint32_t mix_turn = 0;  // word - roam_mix_words.mix_turn: mixer of the course-change axis
    uint32_t mix_side = 0;  // word - roam_mix_words.mix_side: mixer of the turn-direction axis
};

}  // namespace ase::player
