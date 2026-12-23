#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_ctlg_pin_sys.hpp
 * @brief       PlayerCtlgPinSystem - read the schema of the player catalog and pin every place of the read rows
 * @description Initialization-schedule reader of ase-player: after PlayerIniSystem laid one buffer row per row of
 *              data/player_catalog.json, this system reads data/player_catalog.schema.json through the one file edge
 *              of the star and pins every place the schema names (table and position): the row name the place must
 *              carry and the fixed text of a text place (PlayerBufCtlgPinComponent), the bound of a number place
 *              (PlayerBufCtlgRuleComponent). A place the catalog lacks gets a buffer row of its own without fields, so
 *              PlayerCtlgJdgSystem sees and refuses it; a row standing at no place of the schema gets no pin and is
 *              refused as well. The schema is the published contract of the catalog: no constant repeats a name, a
 *              text or a bound of it.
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

class PlayerCtlgPinSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerCtlgPinSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
