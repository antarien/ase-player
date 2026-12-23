/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_pst_ser_sys.cpp
 * @brief       PlayerPstSerSystem - Player persistence serialization
 * @description Serializes dirty players into a JSON request of ase-serial. The durable player
 *              record is written on the Replica by ReplicaPlrMigPstSystem, which reads no Hub value
 *              of this system (CAUSA_ASE_REPLICATION).
 *              Naming: Player + Pst(Persist) + Ser(Serialize) + System
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:5130 - play a character
 * @actor       SS/PC
 * @category    entity/actor/player
 * @schedule    Preservation
 * @created     2026-01-22
 * @modified    2026-11-04
 * @version     00.01.42.00094 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (CAUSA_PLR_PST_SER: Player Persistence Serialization)
 *
 *   [PlayerPstDtyTag + PlayerSpndTag]
 *          │
 *          │ player dirty, needs persistence
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerPstSerSystem            │
 *   │                                             │
 *   │  READS:                                     │
 *   │    - PlayerPstDtyTag (dirty flag)           │
 *   │    - PlayerSpndTag (spawned flag)        │
 *   │    - PlayerStaIdntComponent (identity)         │
 *   │    - PlayerStaPosComponent (position)        │
 *   │    - PlayerStaVelComponent (velocity)        │
 *   │    - PlayerStaStsComponent (status)          │
 *   │                                             │
 *   │  WRITES:                                    │
 *   │    - PlayerBufPstComponent (persistence buf)│
 *   │    - SerialBufJsnComponent (JSON buffer)    │
 *   │    - SerialJsnPndTag (serialization pnd)    │
 *   │    - SerialJsnResourceManager (source blob) │
 *   │    - Removes PlayerPstDtyTag                │
 *   └─────────────────────────────────────────────┘
 *          │
 *          │ persistence request queued
 *          ▼
 *   SerialJsnSystem (serializes data)
 *
 * HUB Pattern (MIG_ASE_HUB_API v2.0):
 *
 * READS (from Components):
 *   PlayerStaIdntComponent → Player identity
 *   PlayerStaPosComponent → Position data
 *   PlayerSpndTag → the figures in the world, this module's own marker
 *
 * WRITES (to Hub): none. The request travels as SerialBufJsnComponent + SerialJsnPndTag to
 *   ase-serial; ReplicaPlrMigPstSystem writes the durable record on the Replica.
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
#include <ase/player/systems/persistence/player_pst_ser_sys.hpp>
// Components from same module
#include <ase/player/components/state/player_sta_idnt_comp.hpp>
#include <ase/player/components/state/player_sta_pos_comp.hpp>
#include <ase/player/components/state/player_sta_vel_comp.hpp>
#include <ase/player/components/state/player_sta_sts_comp.hpp>
#include <ase/player/components/buffer/player_buf_pst_comp.hpp>
#include <ase/player/components/tag/player_pst_dty_tag.hpp>
#include <ase/player/components/tag/player_spnd_tag.hpp>
// The serial type ids of the catalog table spawn_wire on the manager (PlayerCtlgFrmSynSystem)
#include <ase/player/components/input/player_inp_ctlg_ser_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/types.hpp>
// Serialization (Layer 2)
#include <ase/serial/serial.hpp>
// Logging
#include <ase/log/log.hpp>

namespace ase::player {
using namespace entt::literals;

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * IMPORTANT: Use anonymous namespace, NOT static keyword!
 *   OK: namespace { void helper() {...} }   // CORRECT
 *   NO: static void helper() {...}          // WRONG!
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerPstSerSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerPstSerSystem] Started");
}

void PlayerPstSerSystem::tick(ecs::Registry& registry, float /*dt*/) {
    /**
     * STEP 1: Process dirty players that need persistence
     * Single-pass processing without collect-then-process. The figures in the world carry this
     * module's own PlayerSpndTag; the hub row HUB_PLR_SPND is the same set for other modules.
     */
    auto view = registry.view<
        PlayerPstDtyTag,
        PlayerSpndTag,
        PlayerStaIdntComponent,
        PlayerStaPosComponent,
        PlayerStaVelComponent,
        PlayerStaStsComponent
    >();

    /**
     * Blob store owning the source data addresses for ase-serial.
     * ctx().emplace is idempotent (EnTT try_emplace), so the start order does not matter.
     */
    auto& blobs = registry.ctx().emplace<serial::SerialJsnResourceManager>();

    /* The serial type of the state blob is the row spawn_wire.serial_typ_state on the manager
       (PlayerCtlgFrmSynSystem); without it no player is serialized in this pass and its dirty mark stays. */
    const PlayerInpCtlgSerComponent* types_row = nullptr;
    for (auto [manager, row] : registry.view<PlayerMgrTag, PlayerInpCtlgSerComponent>().each()) {
        (void)manager;
        types_row = &row;
    }
    if (types_row == nullptr) {
        return;
    }

    /**
     * Use iterator pattern for entity creation during iteration
     */
    auto it = view.begin();
    auto end_it = view.end();
    while (it != end_it) {
        auto entity = *it;
        ++it;

        auto& id = registry.get<PlayerStaIdntComponent>(entity);
        auto& pos = registry.get<PlayerStaPosComponent>(entity);

        /**
         * STEP 2: Create serialization request entity
         */
        auto ser = registry.create();

        auto& jsn_buf = registry.emplace<serial::SerialBufJsnComponent>(ser);
        jsn_buf.src_id = blobs.store_blob(&pos, sizeof(PlayerStaPosComponent));
        jsn_buf.src_typ = static_cast<serial::TypId>(types_row->typ_state);
        jsn_buf.src_siz = sizeof(PlayerStaPosComponent);
        jsn_buf.st = serial::SERIAL_ST_PND;

        registry.emplace<serial::SerialJsnPndTag>(ser);

        /**
         * STEP 3: Update persistence buffer with the player_id BLOB ID
         *
         * Die Kennung wandert nicht als Adresse in die Komponente, sondern als Blob-Kennung
         * desselben Verwalters, der oben schon die Quelldaten benennt. Erst die Laenge messen,
         * dann hinterlegen: store_blob weist eine Kennung nur einem NICHT leeren Puffer zu.
         */
        auto& buf = registry.get_or_emplace<PlayerBufPstComponent>(entity);
        buf.plr_id_len = 0;
        while (buf.plr_id_len < sizeof(id.player_id) && id.player_id[buf.plr_id_len] != '\0') {
            ++buf.plr_id_len;
        }
        buf.plr_id_ref = blobs.store_blob(id.player_id, buf.plr_id_len);

        /**
         * STEP 4: Remove dirty tag (processed)
         */
        registry.remove<PlayerPstDtyTag>(entity);

        log::debug("[PlayerPstSerSystem] Queued player for persistence");
    }
}

void PlayerPstSerSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerPstSerSystem] Stopped");
}

}  // namespace ase::player
