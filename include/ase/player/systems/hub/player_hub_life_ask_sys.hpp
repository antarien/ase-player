#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_hub_life_ask_sys.hpp
 * @brief       PlayerHubLifeAskSystem - files the life ask HUB_LIFE_ALIV_PLR for every figure born in this pass
 * @description A figure that enters the world lives, and whoever lives is observed: ase-lifecycle adopts it into
 *              HUB_LIFE_ALIV from the ask row HUB_LIFE_ALIV_PLR. This system files that ask for every figure that
 *              carries PlayerLifeAskTag and takes the mark off; it computes nothing.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @category    hub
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
 * ARCHITECTURE:
 *
 *   PlayerLifeAskTag     →PlayerHubLifeAskSystem  →hub row HUB_LIFE_ALIV_PLR (field HUB_LIFE_ALIV_PLR_BODY)
 *   (set by the spawn)    (files the ask)           (adopted by LifecycleHubAlivPlyrRcvSystem)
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
 * @brief Files the life ask HUB_LIFE_ALIV_PLR for every figure born in this pass
 *
 * @schedule Dynamics - after PlayerLifeSpwnSystem, so a figure spawned this tick files its ask in the same tick and
 *           ase-lifecycle adopts it in Ingestion of the next one.
 * @reads    PlayerLifeAskTag
 * @writes   hub row HUB_LIFE_ALIV_PLR with the field HUB_LIFE_ALIV_PLR_BODY; takes PlayerLifeAskTag off
 */
class PlayerHubLifeAskSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerHubLifeAskSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
