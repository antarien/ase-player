#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ini_sys.hpp
 * @brief       PlayerIniSystem - lays the catalog rows of data/player_catalog.json at the start
 * @description Reads the twelve parameter tables of the module once through the one file edge of the star, judges the
 *              whole catalog before the first row exists and lays one row entity per catalog row (PlayerDatNumComponent
 *              for a number, PlayerDatTxtComponent for a fixed text). A faulty or missing catalog lays no row at all,
 *              never a half-built table, and says so once. The stop takes the rows away, so a restart reads the file anew.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    action/creation/make
 * @parity      server_only
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN
 *
 *   [ase-kernel starts the module]
 *          │
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerIniSystem               │
 *   │                                             │
 *   │  WRITES:                                    │
 *   │    → PlayerDatNumComponent (64 rows)        │
 *   │    → PlayerDatTxtComponent (9 rows)         │
 *   │      from data/player_catalog.json, judged  │
 *   │      whole before the first one exists      │
 *   └─────────────────────────────────────────────┘
 *
 * HUB Pattern (ARCH_ASE_HUB_HS)
 *
 * READS (from Hub):  (none; the file edge hub::read_data_file only reads the catalog file)
 * WRITES (to Hub):   (none)
 *
 * ECS SYSTEM HEADER COMPLIANCE
 *
 * [ ] STATELESS - No member variables
 * [ ] Views created on demand, not stored
 * [ ] NO direct calls to other systems
 * [ ] Communication only via Components
 * [ ] Helpers in anonymous namespace (in .cpp, NOT static functions!)
 * [ ] Math functions from ase-math (Layer 0)
 * [ ] NO file-level static/constexpr (constants → types.hpp)
 * [ ] Registered in Module with correct Schedule
 * [ ] Filename matches convention
 * [ ] Class name derived from filename
 * [ ] ALL THREE METHODS DECLARED: on_start, tick, on_stop
 */

#include <ase/ecs/system.hpp>

namespace ase::player {

/**
 * @brief PlayerIniSystem - lays the catalog rows of the player module at startup
 *
 * It is stateless like every system: what it creates lives in the registry, not in the system. The manager entity of
 * the module is laid by PlayerLifeSpwnSystem as before; this system touches no figure.
 */
class PlayerIniSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerIniSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
