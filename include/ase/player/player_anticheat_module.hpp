#pragma once

/**
 * ASE MODULE DEFINITION
 *
 * @file        player_anticheat_module.hpp
 * @brief       PlayerAnticheatModule - the cheat levers of a backend-driven figure and the detectors that flag them
 * @description Registers the four lever systems that induce a cheat on the real figure (speed, actions,
 *              messages, trades) and the six detectors that flag the realised rates on the star as the contract
 *              topics of the Replica. PlayerModule calls its build() where these registrations stood, and
 *              player.hpp reaches it through player_module.hpp.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101524 - register the module systems
 * @actor       Unit Lifecycle Conductor (UNITLIFCON)
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * SYSTEM SCHEDULING:
 *
 * Dynamics (levers, after PlayerCtrlMovSystem):
 *   PlayerSimChtSystem (the speed lever)
 *   PlayerSimActSystem (the action and combat rate lever)
 *   PlayerSimComSystem (the message rate lever)
 *   PlayerSimEcoSystem (the trade and inventory rate lever)
 *
 * Dynamics (detectors):
 *   PlayerAccMovSystem (speed, after PlayerHubPosSystem)
 *   PlayerAccActSystem, PlayerAccCmbSystem (actions and combat, after PlayerSimActSystem)
 *   PlayerAccComSystem (messages, after PlayerSimComSystem)
 *   PlayerAccEcoSystem, PlayerAccInvSystem (trades and inventory, after PlayerSimEcoSystem)
 *
 * ECS MODULE/PLUGIN DEFINITION COMPLIANCE
 *
 * [ ] name() returns correct name (ase-{module} or ase-pl-{plugin})
 * [ ] build() registers all systems in correct schedules
 * [ ] All system includes present
 * [ ] Startup systems registered first (run once at start)
 * [ ] Initialization systems registered (entity creation)
 * [ ] Integration/Dynamics systems registered with run_after() ordering
 * [ ] Transmission systems registered (network sync)
 * [ ] Preservation systems registered (database writes)
 * [ ] Finalization systems registered (cleanup)
 * [ ] Conclusion systems registered (cleanup, logging)
 * [ ] All system dependencies specified via run_after()
 * [ ] No circular dependencies between systems
 */

#include <ase/ecs/app_unit.hpp>
#include <ase/player/version.hpp>
#include <ase/player/systems/simulation/player_sim_cht_sys.hpp>
#include <ase/player/systems/simulation/player_sim_act_sys.hpp>
#include <ase/player/systems/simulation/player_sim_com_sys.hpp>
#include <ase/player/systems/simulation/player_sim_eco_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_mov_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_act_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_cmb_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_com_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_eco_sys.hpp>
#include <ase/player/systems/anticheat/player_acc_inv_sys.hpp>

namespace ase::player {

/**
 * @brief PlayerAnticheatModule - cheat levers and their detectors
 */
struct PlayerAnticheatModule {
    static constexpr const char* name() { return "ase-player-anticheat"; }
    static constexpr const char* version() { return MODULE_VERSION; }

    void build(ecs::App& app) {
        /**
         * CHEAT SIMULATION (SERVER-ONLY, Phase 13 / Task 13.10 + AP-3)
         * Overrides the input-capped velocity for a backend-driven cheating player (speed-hack), so
         * PlayerSimWalkSystem files it to ase-physics and PlayerAccMovSystem flags it. No-op for normal players.
         * The AP-3 archetype levers induce realised activity/communication/economy rates the same way
         * (real state on the real player entity, never a fabricated topic inject). PlayerSimBndySystem names
         * PlayerSimChtSystem in its edge, so the bound sees the lever of this frame.
         */
        app.add_system_with<PlayerSimChtSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerCtrlMovSystem");

        app.add_system_with<PlayerSimActSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerCtrlMovSystem");

        app.add_system_with<PlayerSimComSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerCtrlMovSystem");

        app.add_system_with<PlayerSimEcoSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerCtrlMovSystem");

        /**
         * ANTI-CHEAT (SERVER-ONLY authority, Phase 13 / Task 13.10 + AP-3)
         * Reads the realised post-physics velocity and flags speed-hacks on the Hub
         * as the contract trigger "PLAYER_MOVEMENT_SUSPICIOUS" (Replica forwards to MovementValidator).
         * The AP-3 archetype detectors flag the remaining contract topics from the realised rates the
         * induction systems drive (exact-hash literals incl. `*`, ANTI_CHEAT_COMPONENT_CONTRACT.md):
         * PLAYER_ACTION_* + COMBAT_EVENT_* (BehaviorWatcher), PLAYER_COMMUNICATION_*
         * (CoordinationDetector), ECONOMY_TRANSACTION_* + INVENTORY_MODIFICATION_* (EconomyAuditor).
         */
        app.add_system_with<PlayerAccMovSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerHubPosSystem");

        app.add_system_with<PlayerAccActSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerSimActSystem");

        app.add_system_with<PlayerAccCmbSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerSimActSystem");

        app.add_system_with<PlayerAccComSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerSimComSystem");

        app.add_system_with<PlayerAccEcoSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerSimEcoSystem");

        app.add_system_with<PlayerAccInvSystem>(ecs::Schedule::Dynamics)
            .run_after("PlayerSimEcoSystem");
    }
};

}  // namespace ase::player
