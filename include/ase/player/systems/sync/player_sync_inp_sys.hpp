#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_sync_inp_sys.hpp
 * @brief       PlayerSyncInpSystem - Sync Hub input values to Input Component
 * @description SYN PATTERN: Reads Hub values and writes to PlayerInpExtComponent.
 *              Calculation systems read from PlayerInpExtComponent (no Hub access).
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @schedule    Integration
 * @usecase     usecase:101554 - receive player input
 * @actor       Player Input Warden (PLAYINPWAR)
 * @created     2026-01-22
 * @modified    2026-12-10
 * @version     00.01.42.00093 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * ARCHITECTURE:
 *
 *   Hub Values  →PlayerSyncInpSystem  →PlayerInpExtComponent, PlayerInpCamComponent
 *   PLR_INP_FWD     (reads Hub)             (bridge data)
 *   PLR_INP_STR
 *   PLR_CAM_YAW
 *
 *   The ground under the figure is not read here: ase-physics stands the walking body on it and
 *   answers with HUB_PHYS_STAND.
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
 * @brief Sync Hub input values to PlayerInpExtComponent
 *
 * @schedule Integration - before the calculation systems
 *
 * Corrected 2026-08-20: this line said Synchronization (31); player_module.hpp registers the
 * system in Integration (12). The ORDERING half stays true - it does run before the
 * calculations - but from an early tier rather than a late one. Only the registration decides.
 * @reads    Hub values: PLR_INP_FWD, PLR_INP_STR, PLR_INP_SPRINT, PLR_INP_RUSH, PLR_INP_JUMP, PLR_CAM_YAW, PLR_CAM_ORB
 * @writes   PlayerInpExtComponent, PlayerInpCamComponent
 */
class PlayerSyncInpSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerSyncInpSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
