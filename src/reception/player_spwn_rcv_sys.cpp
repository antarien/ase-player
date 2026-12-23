/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_spwn_rcv_sys.cpp
 * @brief       PlayerSpwnRcvSystem - creates a spawn request from the Replica-forwarded backend spawn frame
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    action/transfer/receive
 * @schedule    Reception
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 * @created     2026-07-01
 * @modified    2026-10-31
 * @version     00.01.43.00093 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (PLAYER_SPWN_RCV: backend-driven spawn, no human client)
 *
 *   [ase-cli player spawn → BIN_MSG_PLAYER_SPAWN → Replica → World publisher]
 *          │
 *          │ World kernel demux (KernelWbskDspcSystem) routes byte[0]==77 → LANE_SPW
 *          ▼
 *   ┌───────────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerSpwnRcvSystem                             │
 *   │                                                               │
 *   │  READS:  "NET_CONST_BIN_MSG_PLAYER_SPAWN"_hs (Hub, GLOBAL)    │
 *   │          transport::InboundQueueResourceManager (pop LANE_SPW)│
 *   │                                                               │
 *   │  WRITES: PlayerReqSpwnComponent (one request entity created) │
 *   └───────────────────────────────────────────────────────────────┘
 *          │
 *          │ PlayerLifeSpwnSystem consumes PlayerReqSpwnComponent
 *          ▼
 *   [real ase-player entity spawned (PlayerStId/Pos/Vel/Phys + PlayerSpndTag)]
 *
 * HUB Pattern (transport lane, websocket-FREE)
 *
 * READS (from Hub):
 *   "NET_CONST_BIN_MSG_PLAYER_SPAWN"_hs → the frame code of the spawn frame, global
 *
 * READS (from ctx):
 *   transport::InboundQueueResourceManager: pop LANE_SPW frames
 *
 * WRITES (to ECS):
 *   PlayerReqSpwnComponent: player_id + x + z (one request entity per frame)
 *
 * THE ROUTE IS SET IN THE TICK, NOT IN on_start. The frame code has one home, the hub row, and that
 * row is read every tick; on_start runs before anyone can promise the row is laid. register_route
 * overwrites its one table entry, so setting it again each tick changes nothing but the value.
 *
 * ECS SYSTEM IMPLEMENTATION COMPLIANCE
 *
 * [ ] Layer dependencies checked (only depend on lower layers)
 * [ ] Existing functions checked (ase-math, ase-utils, ase-containers)
 * [ ] Abbreviations defined in types.hpp or documentation
 * [ ] types.hpp created with all constants and enums
 * [ ] STATELESS? No member variables?
 * [ ] Views created on demand, not stored?
 * [ ] NO direct calls to other systems?
 * [ ] Communication only via Components?
 * [ ] Helpers in anonymous namespace (NOT static!)?
 * [ ] Math functions from ase-math (Layer 0)?
 * [ ] NO file-level static/constexpr?
 * [ ] Registered in Module with correct Schedule?
 * [ ] Filename matches convention?
 * [ ] Class name derived correctly from filename?
 * [ ] Using Deferred Deletion Pattern? (Tag + Batch Destroy)
 * [ ] NO destroy() on other entities during iteration?
 * [ ] Cleanup System in Schedule::Conclusion?
 * [ ] NO local arrays/vectors for collection?
 * [ ] 1 File = 1 System?
 * [ ] Folder structure matches convention?
 * [ ] components/, systems/, src/ have IDENTICAL subfolder structure?
 * [ ] Layer dependencies respected (no upward dependencies)?
 * [ ] NO inline nlohmann::json + .dump() in broadcast systems?
 * [ ] Serializer functions in anonymous namespace?
 * [ ] *NetBctReqSystem + *NetBctSndSystem pattern?
 * [ ] Math functions from ase-math? (lerp, clamp, noise)
 * [ ] Containers from ase-containers? (RingBuffer)
 * [ ] Types from ase-types? (Result, Option)
 * [ ] Utils from ase-utils? (UUID, hash)
 * [ ] No duplicate functionality across modules?
 * [ ] ONLY primitive types: int, float, uint32_t, bool, etc.
 * [ ] ONLY ase-math for math (NO std::min, std::max, std::clamp!)
 * [ ] ONLY ase-containers for containers (NO std::vector, std::map, std::unordered_map!)
 * [ ] ONLY ase-types for Result/Option (NO std::optional, std::expected!)
 * [ ] std:: FORBIDDEN except: <cstdint>, <cmath> basics, <cassert>
 * [ ] CAUSAL CHAIN documented (Input → Processing → Output)
 * [ ] HUB Pattern documented (READS/WRITES)
 * [ ] hub::get() for reads
 * [ ] hub::set() for writes
 * [ ] Method order: on_start → tick → on_stop
 * [ ] ALL THREE METHODS implemented
 * [ ] on_start/on_stop: log::debug with system name
 * [ ] log::warn() if value EXISTS but invalid (e.g., health < 0, temp > 1000)
 * [ ] log::error() for EVERY NOT_FOUND check (see ase-log/log.hpp ERR::CAT::*)
 * [ ] Unused params: (void)dt; or commented parameter name
 * [ ] NO switch/case statements? (use Tag-filtered Views (separate View per type)!)
 * [ ] NO if-else chains for type dispatch? (use separate Systems per type!)
 * [ ] NO instanceof/dynamic_cast checks? (use Tags for entity classification!)
 * [ ] NO factory patterns with type enums? (use Component composition!)
 * [ ] NO inheritance hierarchies? (use Component composition!)
 * [ ] NO virtual dispatch for game logic? (only ecs::System base class allowed!)
 * [ ] NO singleton patterns? (use Manager Tags on entities!)
 * [ ] NO state machines with switch? (use Tag-based state + separate Systems!)
 * [ ] ALL behavior driven by Component DATA, not hardcoded logic?
 * [ ] NO hardcoded entity types? (types defined by Component composition!)
 * [ ] NO hardcoded processing order? (order via Schedule + run_after!)
 * [ ] NO hardcoded value ranges? (ranges in types.hpp constants!)
 * [ ] NO hardcoded special cases? (special cases = Tags + dedicated Systems!)
 * [ ] Formulas use Component fields, not magic numbers?
 * [ ] New behavior = new Component + new System, NOT if-else in existing code?
 * [ ] NO `find_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO `check_*()`/`has_*()`/`is_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO `get_*()` with View/Query? (use DUAL-PATTERN)
 * [ ] NO struct in namespace {}? (use Component)
 * [ ] NO collect-then-process? (use single-pass)
 * [ ] NO View/Query in Helper? (only pure math)
 * [ ] NO `bool has_*` for type categories in Components? (use Tags!)
 * [ ] NO `bool is_*` for type categories in Components? (use Tags!)
 * [ ] NO `uint8_t *_type` field with if-chain dispatch? (use Tag-filtered Views!)
 * [ ] Type determined by Tag composition, not boolean field?
 * [ ] N-item support via Entity-per-Item + Tags, not type booleans?
 * [ ] Tag-filtered Views per type, not if-chain in single loop?
 * [ ] NO Entity-per-Character pattern when loading strings?
 * [ ] String loading uses char[N] fixed arrays or Pointer Pattern?
 * [ ] String hashing via entt::hashed_string for lookup keys?
 * [ ] String data stored as single attribute, not per-character entities?
 * [ ] NO std::shared_ptr in Components? (use Flyweight Pattern!)
 * [ ] NO void* in Components? (use Flyweight Pattern!)
 * [ ] NO static std::unordered_map for resource storage? (use ResourceManager via ctx!)
 * [ ] External resources (shared_ptr, handles) accessed via registry.ctx().get<ResourceManager&>()?
 * [ ] ResourceManager registered in on_start() via registry.ctx().emplace<ResourceManager&>()?
 * [ ] Components store ONLY uint32_t IDs referencing external resources?
 */

// INCLUDES - ONLY THESE ARE ALLOWED!
// FORBIDDEN: <vector>, <map>, <unordered_map>, <optional>, <algorithm>
// ALLOWED:   <cstdint>, <cmath>, <cassert>, ase-* headers

// Own header FIRST
#include <ase/player/systems/reception/player_spwn_rcv_sys.hpp>
// Transport inbound lane (L1 via ctx — the L2 demux fills LANE_SPW; websocket-FREE)
#include <ase/transport/inbound_queue_resource_manager.hpp>
#include <ase/transport/types.hpp>
// Module constants (the frame offsets, the bounds and the range of a frame code)
#include <ase/player/types.hpp>
// Spawn request component (same module — PlayerLifeSpwnSystem consumes it)
#include <ase/player/components/request/player_req_spwn_comp.hpp>
// The errand companion of a spawn request - present only when the frame asked for a walker
#include <ase/player/components/request/player_req_roam_comp.hpp>
// The rows of the catalog table spawn_wire on the manager (PlayerCtlgFrmSynSystem)
#include <ase/player/components/input/player_inp_ctlg_frm_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_rcv_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
// Hub API for the frame code, ase-types for its sentinel and range checks
#include <ase/hub/api.hpp>
#include <ase/types/types.hpp>
// Logging
#include <ase/log/log.hpp>

#include <cstdint>
#include <cstring>

namespace ase::player {
using namespace entt::literals;

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO View/Query in helpers; pure binary deserialization only.
 */
namespace {

// No helper needed — the spawn frame is a fixed-offset POD decode done inline under the bounds check.

}  // namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerSpwnRcvSystem::on_start(ecs::Registry& registry) {
    log::debug("[PlayerSpwnRcvSystem] Started");

    // Emplace the inbound queue if the demux on_start has not run yet (order-independent), as the
    // World reception drainers do. The route onto the lane is set in tick, from the hub row.
    if (registry.ctx().find<transport::InboundQueueResourceManager>() == nullptr) {
        registry.ctx().emplace<transport::InboundQueueResourceManager>();
    }
}

void PlayerSpwnRcvSystem::tick(ecs::Registry& registry, float /*dt*/) {
    auto* queue = registry.ctx().find<transport::InboundQueueResourceManager>();
    if (queue == nullptr) return;

    // The frame code of the spawn frame. Without a valid code there is no route and nothing to drain.
    const float spawn_code = hub::get(registry, hub::GLOBAL, "NET_CONST_BIN_MSG_PLAYER_SPAWN"_hs);
    if (types::is_not_found(spawn_code)) {
        log::error(log::ERR::CAT::HUB_GLOBAL_MISSING, "PlayerSpwnRcvSystem", "NET_CONST_BIN_MSG_PLAYER_SPAWN");
        return;
    }
    // A code is the type byte of its frame and never 0.
    const float code_max = static_cast<float>(UINT8_MAX);
    if (!types::is_in_rng_f(spawn_code, 1.0f, code_max)) {
        log::warn(log::WRN::CAT::VALUE_OUT_OF_RANGE, "PlayerSpwnRcvSystem", hub::GLOBAL,
                  "NET_CONST_BIN_MSG_PLAYER_SPAWN", spawn_code, 1.0f, code_max);
        return;
    }
    const uint8_t spawn_type = static_cast<uint8_t>(spawn_code);

    // Set the forwarded spawn wire-type onto the shared inbound lane so the L2 demux routes it here.
    queue->register_route(spawn_type, transport::LANE_SPW);
    if (!queue->has_inbound(transport::LANE_SPW)) return;

    /**
     * The places of the frame fields, its length, the drain bound and the stand speed are the rows of the catalog
     * table spawn_wire on the manager (PlayerCtlgFrmSynSystem). Without them no frame is read: the sync says the miss.
     * A layout the buffers cannot hold - an id longer than the id field of the request, a field beyond the frame, a
     * frame beyond the lane buffer - is refused whole, never read past its end.
     */
    const PlayerInpCtlgFrmComponent* frm = nullptr;
    const PlayerInpCtlgRcvComponent* rcv = nullptr;
    for (auto [manager, frm_row, rcv_row] :
         registry.view<PlayerMgrTag, PlayerInpCtlgFrmComponent, PlayerInpCtlgRcvComponent>().each()) {
        (void)manager;
        frm = &frm_row;
        rcv = &rcv_row;
    }
    if (frm == nullptr || rcv == nullptr) {
        return;
    }
    const uint32_t id_cap = static_cast<uint32_t>(sizeof(PlayerReqSpwnComponent{}.player_id));
    const bool fits = frm->id_len > 0u && frm->id_len <= id_cap && frm->id_off + frm->id_len <= rcv->frame_size &&
                      frm->x_off + PLY_CTLG_FLOAT_BYTES <= rcv->frame_size &&
                      frm->z_off + PLY_CTLG_FLOAT_BYTES <= rcv->frame_size &&
                      frm->speed_off + PLY_CTLG_FLOAT_BYTES <= rcv->frame_size &&
                      rcv->frame_size <= transport::LANE_BUF_SZ;
    if (!fits) {
        log::warn(log::WRN::CAT::VALUE_OUT_OF_RANGE, "PlayerSpwnRcvSystem", hub::GLOBAL, "spawn_wire.frame_size",
                  static_cast<float>(rcv->frame_size), static_cast<float>(id_cap),
                  static_cast<float>(transport::LANE_BUF_SZ));
        return;
    }

    char buf[transport::LANE_BUF_SZ] = {};
    uint32_t msg_len = 0;
    uint32_t drained = 0;

    while (drained < rcv->batch_max &&
           queue->pop_inbound(transport::LANE_SPW, buf, transport::LANE_BUF_SZ, msg_len)) {
        ++drained;
        if (msg_len < rcv->frame_size) {
            msg_len = 0;
            continue;
        }
        if (static_cast<uint8_t>(buf[0]) != spawn_type) {
            log::warn(log::WRN::CAT::INPUT_REJECTED, "PlayerSpwnRcvSystem", "inbound_type",
                      static_cast<float>(static_cast<uint8_t>(buf[0])));
            msg_len = 0;
            continue;
        }

        // Create the spawn request the same shape the REST/integration path documents: player_id[64] + x + z.
        // PlayerLifeSpwnSystem (same module, Dynamics) consumes it next tick and creates the real entity.
        auto request_entity = registry.create();
        auto& request = registry.emplace<PlayerReqSpwnComponent>(request_entity);
        std::memcpy(request.player_id, buf + frm->id_off, frm->id_len);
        request.player_id[frm->id_len - 1u] = '\0';
        std::memcpy(&request.x, buf + frm->x_off, PLY_CTLG_FLOAT_BYTES);
        std::memcpy(&request.z, buf + frm->z_off, PLY_CTLG_FLOAT_BYTES);

        // THE ERRAND IS A COMPANION, NOT A FIELD. A frame that asks for a walker gets a second
        // component on the SAME request entity; a frame that asks for a plain spawn gets none, and
        // the spawn stays exactly what it always was. That is what keeps "no speed given" apart
        // from "speed given as zero" without either of them needing a sentinel.
        float roam_speed = rcv->speed_none;
        std::memcpy(&roam_speed, buf + frm->speed_off, PLY_CTLG_FLOAT_BYTES);
        if (roam_speed > rcv->speed_none) {
            auto& errand = registry.emplace<PlayerReqRoamComponent>(request_entity);
            errand.speed = roam_speed;
        }

        log::info("[PlayerSpwnRcv] backend spawn request created (player_id={} x={} z={} speed={})",
                  request.player_id, request.x, request.z, roam_speed);
        msg_len = 0;
    }
}

void PlayerSpwnRcvSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerSpwnRcvSystem] Stopped");
}

}  // namespace ase::player
