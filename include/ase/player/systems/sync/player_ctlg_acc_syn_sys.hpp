#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_acc_syn_sys.hpp
 * @brief       PlayerCtlgAccSynSystem - copies the rate bounds of the catalog table anticheat onto the manager row
 * @description SYN split (WRFL_ASE_SYN_PATTERN): this system does the catalog read and nothing else. It looks
 *              up the rows max_action_rate, max_combat_rate, max_message_rate, max_transaction_rate and
 *              max_inventory_rate of the table anticheat (data/player_catalog.json) by their place in
 *              PlayerCtlgIdxResourceManager, one lookup per named key, and lays their numbers on
 *              PlayerInpCtlgAccComponent of every manager row (PlayerMgrTag). The five rate detectors
 *              (PlayerAccActSystem, PlayerAccCmbSystem, PlayerAccComSystem, PlayerAccEcoSystem, PlayerAccInvSystem)
 *              read only that component. The row speed_margin of the same table goes onto
 *              PlayerInpCtlgMrgnComponent, which the movement detector PlayerAccMovSystem reads.
 *
 *              NO ROW IS NO VALUE: without the index or without one of the five rows the component leaves the
 *              manager and the miss is said by name; without the row speed_margin the margin component leaves it
 *              alike; no number of the module stands in for the catalog.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    input
 * @parity      server_only
 * @schedule    Ingestion
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-13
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
 * [ ] ALL THREE METHODS DECLARED: on_start, tick, on_stop
 */

#include <ase/ecs/system.hpp>

namespace ase::player {

/**
 * @brief Copies the rate bounds of the catalog table anticheat onto the manager row
 *
 * @reads    PlayerCtlgIdxResourceManager (registry.ctx()), PlayerDatNumComponent of the rows anticheat.max_action_rate,
 *           anticheat.max_combat_rate, anticheat.max_message_rate, anticheat.max_transaction_rate and
 *           anticheat.max_inventory_rate and anticheat.speed_margin, PlayerMgrTag
 * @writes   PlayerInpCtlgAccComponent and PlayerInpCtlgMrgnComponent on every manager row (each removed when its
 *           row is missing). No Hub traffic.
 */
class PlayerCtlgAccSynSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgAccSynSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
