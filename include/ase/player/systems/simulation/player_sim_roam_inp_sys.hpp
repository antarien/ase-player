#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_sim_roam_inp_sys.hpp
 * @brief       PlayerSimRoamInpSystem - settles the input reading of every backend-driven walker from its phase and gear
 * @description The calc half of the walker input (WRFL_ASE_SYN_PATTERN). Every pass it gives each walker
 *              (PlayerStaRoamComponent) its forward magnitude - the errand's while a leg is walked (PlayerRoamWandTag),
 *              the catalog row roam_journey.input_still while it rests (PlayerRoamRestTag) - and its sprint reading -
 *              input_engaged in the running gear (PlayerRoamRunTag), input_still otherwise - and lays both on
 *              PlayerBufRoamComponent. PlayerHubRoamSystem writes them as PLR_INP_FWD and PLR_INP_SPRINT and decides
 *              nothing.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @design      DSGN_030
 * @category    process/simulation
 * @schedule    Dynamics
 * @parity      server_only
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: the walkers are backend-driven figures of the World tier; their input reaches the client only as
 * the movement it causes.
 *
 * ARCHITECTURE (SYN Pattern - Calc System):
 *
 *   PlayerStaRoamComponent + phase and gear tags  →PlayerSimRoamInpSystem  →PlayerBufRoamComponent  →PlayerHubRoamSystem
 *   PlayerInpCtlgKeyComponent (manager)             (magnitude, sprint)       (per walker)             (PLR_INP_*)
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
 * @brief Settles the input reading of every backend-driven walker from its phase and its gear
 *
 * @schedule Dynamics, after PlayerSimRestSystem and before PlayerHubRoamSystem - the phase and gear of this pass stand
 * @reads    PlayerStaRoamComponent (forward), PlayerRoamWandTag, PlayerRoamRestTag, PlayerRoamRunTag;
 *           PlayerInpCtlgKeyComponent (still, engaged) on the manager row (PlayerMgrTag)
 * @writes   PlayerBufRoamComponent (forward, sprint) per walker
 */
class PlayerSimRoamInpSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerSimRoamInpSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
