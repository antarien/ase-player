/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_log_obsv_sys.cpp
 * @brief       PlayerLogObsvSystem - Log player state counts periodically
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:5130 - play a character
 * @actor       SS/PC
 * @category    error/logging/output
 * @schedule    Observation
 * @created     2026-01-22
 * @modified    2026-12-02
 * @version     00.01.42.00094 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (CAUSA_PLR_LOG_OBSV: Player State Observation Logging)
 *
 *   [Player Components + Tags]
 *          │
 *          │ state data (id, status, tags)
 *          ▼
 *   ┌─────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerLogObsvSystem           │
 *   │                                             │
 *   │  READS:                                     │
 *   │    → PlayerMgrTag (manager entity)          │
 *   │    → PlayerStaIdntComponent (count players)    │
 *   │    → PlayerStaStsComponent (state counts)    │
 *   │    → PlayerSpndTag (spawned count)       │
 *   │    → PlayerDrtyTag (dirty count)           │
 *   │    → PlayerChnkChgdTag (chunk changes)  │
 *   │    → PlayerStndWatrTag (figures in water)   │
 *   │                                             │
 *   │  WRITES:                                    │
 *   │    → log::debug (periodic output)           │
 *   └─────────────────────────────────────────────┘
 *          │
 *          │ debug log output
 *          ▼
 *   Console/Log File
 *
 * HUB Pattern (MIG_ASE_HUB_API O(1))
 *
 * READS (from Hub):
 *   (none - the schedule Observation, 1 Hz, is the heartbeat)
 *
 * WRITES (to Hub for other modules):
 *   (none - this is an observation/logging system)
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
 * [ ] Safe deletion (first collect, then delete)?
 * [ ] Not deleting other entities during iteration?
 * [ ] Not invalidating references during iteration?
 */

// INCLUDES - ONLY THESE ARE ALLOWED!
// FORBIDDEN: <vector>, <map>, <unordered_map>, <optional>, <algorithm>
// ALLOWED:   <cstdint>, <cmath>, <cassert>, ase-* headers

// Own header FIRST
#include <ase/player/systems/log/player_log_obsv_sys.hpp>
// Components from same module
#include <ase/player/components/tag/player_mgr_tag.hpp>
// The state rows of the catalog on the manager (PlayerCtlgBodySynSystem)
#include <ase/player/components/input/player_inp_ctlg_sts_comp.hpp>
#include <ase/player/components/state/player_sta_idnt_comp.hpp>
#include <ase/player/components/state/player_sta_sts_comp.hpp>
#include <ase/player/components/tag/player_drty_tag.hpp>
#include <ase/player/components/tag/player_chnk_chgd_tag.hpp>
#include <ase/player/components/tag/player_spnd_tag.hpp>
#include <ase/player/components/tag/player_gait_stnd_tag.hpp>
#include <ase/player/components/tag/player_gait_walk_tag.hpp>
#include <ase/player/components/tag/player_gait_run_tag.hpp>
#include <ase/player/components/tag/player_stnd_watr_tag.hpp>
#include <ase/player/components/state/player_stat_obsv_acct_comp.hpp>
#include <ase/player/components/state/player_stat_obsv_gait_comp.hpp>
#include <ase/player/components/state/player_stat_obsv_medm_comp.hpp>
// types.hpp for constants
#include <ase/player/types.hpp>
// Logging
#include <ase/log/log.hpp>

#include <entt/core/hashed_string.hpp>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (Hub)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * IMPORTANT: Use anonymous namespace, NOT static keyword!
 *   namespace { void helper() {...} }   // CORRECT
 *   static void helper() {...}          // WRONG!
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

// No helper functions - the heartbeat line carries counters, never names.

}  // anonymous namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED — NO EXCEPTIONS!

void PlayerLogObsvSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerLogObsvSystem] Started");
}

void PlayerLogObsvSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;  // Der Takt kommt aus Observation (1 Hz), nie aus einer dt-Summe.
    /**
     * STEP 1: Gibt es die Manager-Zeile? PlayerMgrTag markiert die EINE Singleton-Entity.
     *
     * Das ist eine FRAGE, keine Aufzaehlung. Der Rumpf braucht nur die EXISTENZ der
     * Manager-Zeile, nie die Zeile selbst; eine Schleife mit weiteren Sichten in ihrem Rumpf
     * waere strukturell M mal N, und dass M hier eins ist, stuende nirgends im Code.
     */
    auto managers = registry.view<PlayerMgrTag>();
    if (managers.begin() == managers.end()) {
        return;
    }
    const auto mgr = *managers.begin();

    /**
     * KEIN TIMER, KEIN AENDERUNGS-TRIGGER, KEIN INTERVALL-WERT: dieses System laeuft in
     * Observation (1 Hz) - der Schedule IST der Herzschlag. Eine Drosselung per Zeitgeber auf
     * dem Manager waere eine Kruecke fuer eine falsche Herzzahl.
     *
     * STEP 2: Count total players
     */
    uint32_t player_count = 0;
    for (auto e : registry.view<PlayerStaIdntComponent>()) {
        (void)e;
        ++player_count;
    }

    /**
     * STEP 3: Count the gait from its tags (PlayerStaGaitSystem) - one view per gait, no number
     * compared. Standing, walking and running are not values of sts any more.
     */
    uint32_t idle_count = 0;
    for (auto e : registry.view<PlayerGaitStndTag>()) {
        (void)e;
        ++idle_count;
    }

    uint32_t walking_count = 0;
    for (auto e : registry.view<PlayerGaitWalkTag>()) {
        (void)e;
        ++walking_count;
    }

    uint32_t running_count = 0;
    for (auto e : registry.view<PlayerGaitRunTag>()) {
        (void)e;
        ++running_count;
    }

    /**
     * STEP 3b: Count the airborne media using individual counters (NO arrays!)
     * Each medium is counted by its stored state number, the catalog rows state_values.jumping and falling on the
     * manager (PlayerCtlgBodySynSystem); without them both counts stay 0 in this pass.
     */
    uint32_t jumping_count = 0;
    uint32_t falling_count = 0;
    const PlayerInpCtlgStsComponent* states = nullptr;
    for (auto [manager, row] : registry.view<PlayerMgrTag, PlayerInpCtlgStsComponent>().each()) {
        (void)manager;
        states = &row;
    }

    for (auto [e, status] : registry.view<PlayerStaStsComponent>().each()) {
        (void)e;
        jumping_count += states != nullptr && status.sts == states->jumping ? 1u : 0u;
        falling_count += states != nullptr && status.sts == states->falling ? 1u : 0u;
    }

    /**
     * STEP 4: Count tag-based states. The figures in the world carry this module's own
     * PlayerSpndTag; PlayerHubSpndSystem publishes the same set as the hub row HUB_PLR_SPND.
     */
    uint32_t spawned_count = 0;
    for (auto e : registry.view<PlayerSpndTag>()) {
        (void)e;
        ++spawned_count;
    }

    uint32_t dirty_count = 0;
    for (auto e : registry.view<PlayerDrtyTag>()) {
        (void)e;
        ++dirty_count;
    }

    uint32_t chunk_changed_count = 0;
    for (auto e : registry.view<PlayerChnkChgdTag>()) {
        (void)e;
        ++chunk_changed_count;
    }

    /**
     * STEP 4b: Figures standing in water (PlayerStndWatrTag, laid by PlayerStaStsSystem from the depth
     * ase-gis files under the figure; CAUSA_ASE_HYDRO, "Wasser je Ort", item 6)
     */
    uint32_t water_count = 0;
    for (auto e : registry.view<PlayerStndWatrTag>()) {
        (void)e;
        ++water_count;
    }

    /**
     * STEP 5: Output debug log - je Thema eine Zeile je WECHSEL, nie je Herzschlag (register F1522,
     * PLAN_ASE_VIVARIUM_PHASE_13_LOG). Im Fensterlauf 2026-12-02 11:55 schrieben 87 Herzschlaege 174 Zeilen,
     * und die Zaehlung wechselte einmal (fall 1 → 0); ihr einziger Leser ist diese Zeile. Die zuletzt
     * gemeldete Zaehlung steht auf dem Manager (PlayerStatObsvGait/Medm/Acct), ein Herzschlag mit derselben
     * Zaehlung zaehlt nur beats hoch, ein Wechsel nennt die neue Zaehlung ganz und die Herzschlaege, die die
     * alte hielt. Gang und Medium stehen in der ersten Zeile, die Buchfuehrung in der zweiten: log::debug
     * traegt hoechstens neun Werte (log_fmt9 in ase-log).
     */
    auto& gait = registry.get_or_emplace<PlayerStatObsvGaitComponent>(mgr);
    auto& medm = registry.get_or_emplace<PlayerStatObsvMedmComponent>(mgr);
    if (medm.beats != 0u && gait.players == player_count && gait.idle == idle_count &&
        gait.walk == walking_count && gait.run == running_count && gait.jump == jumping_count &&
        medm.fall == falling_count && medm.water == water_count) {
        medm.beats += 1u;
    } else {
        log::debug("\x1b[38;5;141m[ase-player]\x1b[0m [PlayerLogObsvSystem] "
                   "players:{} -> idle:{} -> walk:{} -> run:{} -> jump:{} -> fall:{} -> water:{} "
                   "(the counts before held {} heartbeat(s))",
                   player_count, idle_count, walking_count, running_count,
                   jumping_count, falling_count, water_count, medm.beats);
        gait = PlayerStatObsvGaitComponent{player_count, idle_count, walking_count, running_count, jumping_count};
        medm = PlayerStatObsvMedmComponent{falling_count, water_count, 1u};
    }

    auto& acct = registry.get_or_emplace<PlayerStatObsvAcctComponent>(mgr);
    if (acct.beats != 0u && acct.dirty == dirty_count && acct.spawned == spawned_count &&
        acct.chunk_changed == chunk_changed_count) {
        acct.beats += 1u;
        return;
    }
    log::debug("\x1b[38;5;141m[ase-player]\x1b[0m [PlayerLogObsvSystem] "
               "dirty:{} -> spawned:{} -> chk_chg:{} (the counts before held {} heartbeat(s))",
               dirty_count, spawned_count, chunk_changed_count, acct.beats);
    acct = PlayerStatObsvAcctComponent{dirty_count, spawned_count, chunk_changed_count, 1u};
}

void PlayerLogObsvSystem::on_stop(ecs::Registry& registry) {
    // The counts that stand at the stop, with the heartbeats they held: the last case of each line, whole.
    for (auto [mgr, gait, medm] :
         registry.view<PlayerMgrTag, PlayerStatObsvGaitComponent, PlayerStatObsvMedmComponent>().each()) {
        (void)mgr;
        log::debug("[PlayerLogObsvSystem] stopped on players:{} -> idle:{} -> walk:{} -> run:{} -> jump:{} -> "
                   "fall:{} -> water:{}, held {} heartbeat(s)", gait.players, gait.idle, gait.walk, gait.run,
                   gait.jump, medm.fall, medm.water, medm.beats);
    }
    for (auto [mgr, acct] : registry.view<PlayerMgrTag, PlayerStatObsvAcctComponent>().each()) {
        (void)mgr;
        log::debug("[PlayerLogObsvSystem] stopped on dirty:{} -> spawned:{} -> chk_chg:{}, held {} heartbeat(s)",
                   acct.dirty, acct.spawned, acct.chunk_changed, acct.beats);
    }
    log::debug("[PlayerLogObsvSystem] Stopped");
}

}  // namespace ase::player
