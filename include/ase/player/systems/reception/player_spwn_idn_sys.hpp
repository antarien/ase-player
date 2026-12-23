#pragma once

/**
 * ASE ECS SYSTEM HEADER
 *
 * @file        player_spwn_idn_sys.hpp
 * @brief       PlayerSpwnIdnSystem - builds the player id of every host spawn request from the seat prefix and the seat
 * @description The calc half of the host spawn (WRFL_ASE_SYN_PATTERN). PlayerHubSpwnSystem files a request per host
 *              spawn row with its seat (PlayerReqSlotComponent) and its place and computes nothing; this system
 *              writes the player id of every open host request (PlayerSpwnHubTag, no answer yet): the text of the
 *              catalog row wire_names.seat_prefix (PlayerInpCtlgIdntComponent.prefix_hash, resolved through
 *              PlayerCtlgIdxResourceManager) followed by the seat number. PlayerLifeSpwnSystem then spawns the figure
 *              under that id.
 *
 *              spwn = spawn, idn = identity
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @design      DSGN_021
 * @category    action/transfer/receive
 * @schedule    Reception
 * @parity      server_only
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY server_only: the host spawn rows reach only the World tier; the client sees the figure, never its request.
 *
 * ARCHITECTURE (SYN Pattern - Calc System):
 *
 *   PlayerReqSpwnComponent + PlayerReqSlotComponent  →PlayerSpwnIdnSystem  →PlayerReqSpwnComponent.player_id
 *   PlayerInpCtlgIdntComponent (manager)               (prefix + seat)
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
 * @brief Builds the player id of every open host spawn request from the seat prefix and the seat
 *
 * @schedule Reception, after PlayerHubSpwnSystem - the requests of this pass stand filed
 * @reads    PlayerReqSlotComponent (seat), PlayerSpwnHubTag, PlayerReqSpwnResComponent (excluded: answered);
 *           PlayerInpCtlgIdntComponent (prefix_hash) on the manager row (PlayerMgrTag); PlayerCtlgIdxResourceManager
 * @writes   PlayerReqSpwnComponent.player_id
 */
class PlayerSpwnIdnSystem : public ecs::System {
public:
    const char* name() const override { return "PlayerSpwnIdnSystem"; }
    void on_start(ecs::Registry& registry) override;
    void tick(ecs::Registry& registry, float dt) override;
    void on_stop(ecs::Registry& registry) override;
};

}  // namespace ase::player
