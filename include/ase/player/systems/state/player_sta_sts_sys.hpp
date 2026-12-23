#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_sta_sts_sys.hpp
 * @brief       PlayerStaStsSystem - Determine player movement state from velocity and physics
 * @description SHARED System: reads components only (no Hub access). Names the medium of the figure (ground,
 *              jumping, falling, swimming) and lays the water mark from the depth under it, judged against the
 *              catalog rows on the manager.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    state/lifecycle/activity
 * @schedule    Dynamics
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-01-22
 * @modified    2026-12-12
 * @version     00.01.42.00093 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * ARCHITECTURE (SYN Pattern - SHARED Calc System):
 *
 *   PlayerStaVelComponent  →PlayerStaStsSystem  →PlayerStaStsComponent
 *   (velocity)               (determines state)      (state updated)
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
 * @brief Determine player movement state (SHARED)
 *
 * @schedule Dynamics - determines state after physics
 * @reads    PlayerStaVelComponent, PlayerStaPhysComponent, PlayerInpWatrComponent; on the manager
 *           PlayerInpCtlgStsComponent, PlayerInpCtlgAreaComponent (depth_min, depth_max), PlayerInpCtlgSwimComponent
 * @writes   PlayerStaStsComponent (state value), PlayerStndWatrTag
 */
class PlayerStaStsSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerStaStsSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
