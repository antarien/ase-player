#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_cmb_syn_sys.hpp
 * @brief       PlayerCtlgCmbSynSystem - copies the catalog table combat_restriction onto the manager row
 * @description SYN split (WRFL_ASE_SYN_PATTERN): this system does the catalog read and nothing else. It looks
 *              up the rows flag_set_min and stun_none of the table combat_restriction (data/player_catalog.json)
 *              by their place in PlayerCtlgIdxResourceManager, one lookup per named key, and lays their numbers
 *              on PlayerInpCtlgCmbComponent of every manager row (PlayerMgrTag). PlayerCtrlCmbSystem reads only
 *              that component.
 *
 *              NO ROW IS NO VALUE: without the index or without one of the two rows the component leaves the
 *              manager and the miss is said by name; no number of the module stands in for the catalog.
 *
 * @module      ase-player
 * @layer       3 (Modules)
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
 * [ ] ALL THREE METHODS DECLARED: on_start, tick, on_stop
 */

#include <ase/ecs/system.hpp>

namespace ase::player {

/**
 * @brief Copies the catalog table combat_restriction onto the manager row
 *
 * @reads    PlayerCtlgIdxResourceManager (registry.ctx()), PlayerDatNumComponent of the rows
 *           combat_restriction.flag_set_min and combat_restriction.stun_none, PlayerMgrTag
 * @writes   PlayerInpCtlgCmbComponent on every manager row (removed when a row is missing). No Hub traffic.
 */
class PlayerCtlgCmbSynSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgCmbSynSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
