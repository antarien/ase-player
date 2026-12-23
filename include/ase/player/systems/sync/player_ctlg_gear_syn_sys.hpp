#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_gear_syn_sys.hpp
 * @brief       PlayerCtlgGearSynSystem - copies the gears, the gait scale and the combat speed factors onto the manager
 * @description SYN split (WRFL_ASE_SYN_PATTERN): this system does the catalog read and nothing else. It looks up the
 *              rows of movement_gears (walk_mps, run_mps, rush_mps, turn_rate, vel_epsilon), gait_scale (stand,
 *              walk, run, rush) and combat_restriction (scale_full, scale_held) by their places in
 *              PlayerCtlgIdxResourceManager, one lookup per named key, and lays them on three input components of
 *              every manager row (PlayerMgrTag): PlayerInpCtlgGearComponent, PlayerInpCtlgGaitComponent and
 *              PlayerInpCtlgScalComponent. A component with a missing row leaves the manager, and the miss is said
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
 * [ ] @category is valid taxonomy path
 * [ ] ALL THREE METHODS DECLARED: on_start, tick, on_stop
 */

#include <ase/ecs/system.hpp>

namespace ase::player {

/**
 * @brief Copies the gears, the gait scale and the combat speed factors of the catalog onto the manager row
 *
 * @reads    PlayerCtlgIdxResourceManager (registry.ctx()), PlayerDatNumComponent of the rows named above, PlayerMgrTag
 * @writes   PlayerInpCtlgGearComponent, PlayerInpCtlgGaitComponent, PlayerInpCtlgScalComponent on every manager row
 *           (each removed when one of its rows is missing). No Hub traffic.
 */
class PlayerCtlgGearSynSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgGearSynSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
