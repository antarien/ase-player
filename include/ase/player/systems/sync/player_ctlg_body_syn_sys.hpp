#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_body_syn_sys.hpp
 * @brief       PlayerCtlgBodySynSystem - copies the body, area and state rows of the catalog onto the manager row
 * @description SYN split (WRFL_ASE_SYN_PATTERN): this system does the catalog read and nothing else. It looks up the
 *              rows of figure_body, area_and_water, state_values, movement_gears.jump_impulse and
 *              wire_names.figure_make by their places in PlayerCtlgIdxResourceManager, one lookup per named key, and
 *              lays their numbers on three input components of every manager row (PlayerMgrTag): the body of the
 *              figure (PlayerInpCtlgBodyComponent), the area margins and water depth range
 *              (PlayerInpCtlgAreaComponent) and the stored state numbers with the dry depth
 *              (PlayerInpCtlgStsComponent). A component with a missing row leaves the manager, and the miss is said
 *              by its table; no number of the module stands in for the catalog.
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    input
 * @parity      server_only
 * @schedule    Ingestion
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00002 [feat]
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
 * [ ] @category is valid taxonomy path
 * [ ] ALL THREE METHODS DECLARED: on_start, tick, on_stop
 */

#include <ase/ecs/system.hpp>

namespace ase::player {

/**
 * @brief Copies the body, area and state rows of the catalog onto the manager row
 *
 * @reads    PlayerCtlgIdxResourceManager (registry.ctx()), PlayerDatNumComponent and PlayerDatTxtComponent of the
 *           rows named above, PlayerMgrTag
 * @writes   PlayerInpCtlgBodyComponent, PlayerInpCtlgAreaComponent, PlayerInpCtlgStsComponent, PlayerInpCtlgSwimComponent on every manager row
 *           (each removed when one of its rows is missing). No Hub traffic.
 */
class PlayerCtlgBodySynSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgBodySynSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
