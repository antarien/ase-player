#pragma once

/**
 * ASE MODULE DEFINITION
 *
 * @file        player_catalog_module.hpp
 * @brief       PlayerCatalogModule - the catalog of ase-player, from the file to the manager row
 * @description Registers every system of the player catalog: the read of data/player_catalog.json, the pin
 *              against data/player_catalog.schema.json, the judgement, the index and the six sync systems that
 *              lay the catalog tables as input components on the manager row. PlayerModule calls its build()
 *              where these registrations stood, and player.hpp reaches it through player_module.hpp.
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
 * Initialization:
 *   PlayerIniSystem (one buffer row per catalog row, text to the index resource manager)
 *   PlayerCtlgPinSystem (every place pinned by the schema)
 *   PlayerCtlgJdgSystem (the catalog judged whole, one row entity per row)
 *   PlayerCtlgIdxSystem (every row filed under its place)
 *
 * Reception:
 *   PlayerCtlgFrmSynSystem (the table spawn_wire onto the manager row)
 *
 * Ingestion:
 *   PlayerCtlgCmbSynSystem (the table combat_restriction onto the manager row)
 *   PlayerCtlgAccSynSystem (the table anticheat onto the manager row)
 *   PlayerCtlgBodySynSystem (figure_body, jump_impulse, figure_make, area_and_water, state_values)
 *   PlayerCtlgGearSynSystem (movement_gears, gait_scale, the combat speed factors)
 *   PlayerCtlgRoamSynSystem (roam_journey, roam_mix_words)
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
#include <ase/player/systems/initialization/player_ini_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_pin_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_jdg_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_idx_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_frm_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_cmb_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_acc_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_body_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_gear_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_roam_syn_sys.hpp>

namespace ase::player {

/**
 * @brief PlayerCatalogModule - the player catalog from the file to the manager row
 */
struct PlayerCatalogModule {
    static constexpr const char* name() { return "ase-player-catalog"; }
    static constexpr const char* version() { return MODULE_VERSION; }

    void build(ecs::App& app) {
        /**
         * INITIALIZATION (Schedule::Initialization)
         * The catalog data/player_catalog.json: read once as one buffer row per row (PlayerIniSystem), every place
         * pinned by the schema data/player_catalog.schema.json (PlayerCtlgPinSystem), judged whole and laid as one row
         * entity per row (PlayerCtlgJdgSystem: PlayerDatNumComponent, PlayerDatTxtComponent); a faulty catalog lays
         * no row (usecase:101588).
         */
        app.add_system<PlayerIniSystem>(ecs::Schedule::Initialization);
        app.add_system_with<PlayerCtlgPinSystem>(ecs::Schedule::Initialization)
            .run_after("PlayerIniSystem");
        app.add_system_with<PlayerCtlgJdgSystem>(ecs::Schedule::Initialization)
            .run_after("PlayerCtlgPinSystem");
        /**
         * The catalog index: every row PlayerCtlgJdgSystem laid, filed under its place (table hash, row hash) in
         * PlayerCtlgIdxResourceManager, so the catalog syncs find their rows by one lookup per key.
         */
        app.add_system_with<PlayerCtlgIdxSystem>(ecs::Schedule::Initialization)
            .run_after("PlayerCtlgJdgSystem");

        /**
         * RECEPTION (Schedule::Reception)
         * The catalog table spawn_wire (frame places, frame length, drain bound, stand speed, seat range, serial type
         * ids) onto the manager row; the receiver PlayerSpwnRcvSystem names this system in its edge, the seat row
         * and the state blob read it from there.
         */
        app.add_system<PlayerCtlgFrmSynSystem>(ecs::Schedule::Reception);

        /**
         * INGESTION (Schedule::Ingestion)
         * The catalog table combat_restriction (flag_set_min, stun_none) onto the manager row; PlayerCtrlCmbSystem
         * judges the star flags and writes the stun of a figure without a stun with these rows in Dynamics.
         */
        app.add_system<PlayerCtlgCmbSynSystem>(ecs::Schedule::Ingestion);
        /**
         * The catalog table anticheat (max_action_rate, max_combat_rate, max_message_rate, max_transaction_rate,
         * max_inventory_rate) onto the manager row; the five rate detectors of Dynamics judge with these rows.
         */
        app.add_system<PlayerCtlgAccSynSystem>(ecs::Schedule::Ingestion);
        /**
         * The catalog rows of the body (figure_body, jump_impulse, figure_make), the area (area_and_water) and the
         * stored states (state_values) onto the manager row; the body filing, the area bound, the walk frame, the
         * water reading, the spawn and the state systems read them from there.
         */
        app.add_system<PlayerCtlgBodySynSystem>(ecs::Schedule::Ingestion);
        /**
         * The catalog rows of the gears (movement_gears), the gait scale (gait_scale) and the combat speed factors
         * (combat_restriction) onto the manager row; the steering, the gait and the stand systems read them there.
         */
        app.add_system<PlayerCtlgGearSynSystem>(ecs::Schedule::Ingestion);
        /**
         * The catalog rows of the journey (roam_journey) and the mixer words (roam_mix_words) onto the manager row;
         * the walker systems draw from there.
         */
        app.add_system<PlayerCtlgRoamSynSystem>(ecs::Schedule::Ingestion);
    }
};

}  // namespace ase::player
