#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_sim_sess_sys.hpp
 * @brief       PlayerSimSessSystem - gives every live figure its session index slot and builds the slot's owner key
 * @description The calc half of the session index register (WRFL_ASE_SYN_PATTERN). Every pass it walks the live
 *              figures (PlayerStaIdntComponent, PlayerStaPosComponent), gives each the next slot within the catalog
 *              row session_index.slot_max, builds the owner key "PLR_ACTIVE_<slot>" within session_index.key_max and
 *              digit_max and lays its hash on PlayerBufSessComponent; the number of slots goes onto
 *              PlayerBufSessCntComponent of the manager row. PlayerHubSessRegSystem publishes both and computes
 *              nothing.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:5130 - play a character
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
 * WHY server_only: the register it fills is published by a server-only hub system; the web client never
 * walks the session index.
 *
 * ARCHITECTURE (SYN Pattern - Calc System):
 *
 *   PlayerStaIdntComponent, PlayerStaPosComponent  →PlayerSimSessSystem  →PlayerBufSessComponent (per figure)
 *   PlayerInpCtlgSessComponent (manager)            (slot, owner key)     →PlayerBufSessCntComponent (manager)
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
 * @brief Gives every live figure its session index slot and builds the slot's owner key
 *
 * @schedule Dynamics, before PlayerHubSessRegSystem - the register publishes the slots of this pass
 * @reads    PlayerStaIdntComponent, PlayerStaPosComponent (the live figures); PlayerInpCtlgSessComponent
 *           (slot_max, key_max, digit_max) on the manager row (PlayerMgrTag)
 * @writes   PlayerBufSessComponent (cleared and laid every pass); PlayerBufSessCntComponent (manager row)
 */
class PlayerSimSessSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerSimSessSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
