#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_jdg_sys.hpp
 * @brief       PlayerCtlgJdgSystem - judge the read player catalog rows whole before the first row entity exists
 * @description Initialization-schedule judge of ase-player: takes the buffer row entities PlayerIniSystem laid from
 *              data/player_catalog.json (PlayerBufCtlgComponent) and judges the catalog whole. A number row holds the
 *              rule it carries itself (lo, hi, lo_open, whole), a text row carries its name and a text, and the order
 *              across rows holds: walk below run below rush, the stand speed below the walk gear, every shortest span
 *              below its longest, the spawn frame fields one after another, two different serial type ids, room in
 *              the session key for its prefix and digits, the rim inside the area margin and the dry depth below the
 *              deepest water. A sound catalog turns every buffer row into its row entity (PlayerDatNumComponent or
 *              PlayerDatTxtComponent) on the same entity; a faulty one is said once and every buffer row is destroyed
 *              in one batch, so no half catalog stands.
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    state/lifecycle/initialization
 * @parity      server_only
 * @schedule    Initialization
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

class PlayerCtlgJdgSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgJdgSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
