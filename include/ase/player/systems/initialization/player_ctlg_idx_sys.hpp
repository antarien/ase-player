#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_idx_sys.hpp
 * @brief       PlayerCtlgIdxSystem - files every catalog row entity under its place in the catalog index
 * @description After PlayerIniSystem laid the 73 rows of data/player_catalog.json (PlayerDatNumComponent,
 *              PlayerDatTxtComponent), this system files each row entity under the pair of its table hash and
 *              row hash in PlayerCtlgIdxResourceManager (registry.ctx()), once. The catalog sync systems then
 *              find the rows of their table by one lookup per named key. A faulty catalog lays no row, so the
 *              index stays empty and every sync system says so instead of computing with a number of its own.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state/lifecycle/initialization
 * @parity      server_only
 * @schedule    Initialization
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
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
 * @brief Files every catalog row entity under its place in the catalog index
 *
 * @reads    PlayerDatNumComponent, PlayerDatTxtComponent (the rows PlayerIniSystem laid)
 * @writes   PlayerCtlgIdxResourceManager (registry.ctx(), owned: emplaced at start, cleared and erased at stop).
 *           No Hub traffic.
 */
class PlayerCtlgIdxSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgIdxSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
