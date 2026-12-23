#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctrl_cmb_sys.hpp
 * @brief       PlayerCtrlCmbSystem - weighs the combat star's restriction of a figure against the catalog
 * @description The calc half of the combat restriction (WRFL_ASE_SYN_PATTERN). It reads the range tested
 *              star values of every figure (PlayerInpCmbRawComponent, PlayerInpCmbKnbkRawComponent), the
 *              share range of the star (PlayerInpCmbShrComponent) and the catalog rows of
 *              combat_restriction (PlayerInpCtlgCmbComponent, flag_set_min and stun_none) and writes the
 *              slow, frost and stuns the mover reads (PlayerInpCmbComponent); it lays the knockback row
 *              (PlayerInpCmbKnbkComponent) while the flag is set and all three displacements are found,
 *              and removes it otherwise.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @design      DSGN_030
 * @category    action/control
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
 * WHY server_only: its inputs come from PlayerCmbSynSystem, a server-only sync of the combat star; the
 * web client gets the moved position, never the restriction.
 *
 * ARCHITECTURE (SYN Pattern - Calc System):
 *
 *   PlayerInpCmbRawComponent, PlayerInpCmbKnbkRawComponent  →PlayerCtrlCmbSystem  →PlayerInpCmbComponent
 *   PlayerInpCmbShrComponent, PlayerInpCtlgCmbComponent        (weighs flags,        →PlayerInpCmbKnbkComponent
 *   (manager row)                                               stuns, knockback)     (laid or removed)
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
 * @brief Weighs the combat star's restriction of every figure against the catalog rows
 *
 * @schedule Dynamics, before PlayerCtrlMovSystem - the mover scales the target speed by this pass's rows
 * @reads    PlayerInpCmbRawComponent, PlayerInpCmbKnbkRawComponent (per figure, from PlayerCmbSynSystem);
 *           PlayerInpCmbShrComponent (share_min, share_max), PlayerInpCtlgCmbComponent (flag_set_min,
 *           stun_none) on the manager row (PlayerMgrTag)
 * @writes   PlayerInpCmbComponent; PlayerInpCmbKnbkComponent (laid while a knockback runs, removed otherwise)
 */
class PlayerCtrlCmbSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtrlCmbSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
