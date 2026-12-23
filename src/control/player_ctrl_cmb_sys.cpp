/**
 * ASE ECS SYSTEM IMPLEMENTATION
 *
 * @file        player_ctrl_cmb_sys.cpp
 * @brief       PlayerCtrlCmbSystem - weighs the combat star's restriction of a figure against the catalog
 * @description SYN PATTERN, calc half: weighs the range tested star values of every figure against the
 *              catalog rows of combat_restriction and the star's share range, and writes the slow, frost,
 *              stuns and knockback the mover PlayerCtrlMovSystem and the knockback step PlayerSimKnbkSystem
 *              read. No Hub access.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    action/control
 * @parity      server_only
 * @schedule    Dynamics
 * @usecase     usecase:101588 - move player figure over ground
 * @actor       SS/PC
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * CAUSAL CHAIN (star values as read → movement restriction of the player figure)
 *
 *   [PlayerInpCmbRawComponent, PlayerInpCmbKnbkRawComponent per figure — PlayerCmbSynSystem, Ingestion]
 *   [PlayerInpCmbShrComponent — PlayerCmbSynSystem; PlayerInpCtlgCmbComponent — PlayerCtlgCmbSynSystem]
 *          │
 *          ▼
 *   ┌──────────────────────────────────────────────────────────┐
 *   │  THIS SYSTEM: PlayerCtrlCmbSystem                        │
 *   │                                                          │
 *   │  READS:                                                  │
 *   │    → raw slow, frost, stuns, knockback (per figure)      │
 *   │    → share range, flag bound, stun of no stun (manager)  │
 *   │                                                          │
 *   │  WRITES:                                                 │
 *   │    → PlayerInpCmbComponent (every figure, every pass)    │
 *   │    → PlayerInpCmbKnbkComponent (only while knocked back) │
 *   └──────────────────────────────────────────────────────────┘
 *          │
 *          ▼
 *   PlayerCtrlMovSystem scales the target speed; PlayerSimKnbkSystem moves the position
 *
 * NOT AFFLICTED IS THE NORMAL STATE. A raw value of FloatNotFound (the star carries none, or the sync
 * reported it out of range) writes the lower share bound for slow and frost and the catalog row
 * combat_restriction.stun_none for a stun. The slow intensity counts only while the slow flag stands in
 * [flag_set_min, share_max]. The knockback row stands only while the knockback flag stands in that range
 * and all three displacements are found.
 *
 * WITHOUT THE MANAGER ROWS NOTHING IS WRITTEN: the share range and the catalog rows stand on the manager
 * row; the syncs that lay them report a missing source themselves, and the rows of the last pass stand.
 *
 * HUB Pattern (MIG_ASE_HUB_API O(1)):
 *
 * READS (from Hub): none
 * WRITES (to Hub): none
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
// FORBIDDEN: <vector>, <map>, <unordered_map>, <optional>, <algorithm>, <chrono>
// ALLOWED:   <cstdint>, <cmath>, <cassert>, ase-* headers

// Own header FIRST
#include <ase/player/systems/control/player_ctrl_cmb_sys.hpp>
// Components from same module ONLY
#include <ase/player/components/input/player_inp_cmb_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_knbk_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_knbk_raw_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_raw_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_shr_comp.hpp>
#include <ase/player/components/input/player_inp_ctlg_cmb_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
// ase-types (Layer 0) for the sentinel and range predicates
#include <ase/types/types.hpp>
// Logging
#include <ase/log/log.hpp>

#include <cstdint>

namespace ase::player {
using namespace entt::literals;  // For "_hs hashed strings (Hub)

/**
 * Anonymous namespace for helper FUNCTIONS (NOT static!)
 * NO STRUCTS HERE! Structs = Data = Components!
 */
namespace {

// No helper functions: every weighing stands in tick() on the rows it reads.

}  // namespace

// SYSTEM IMPLEMENTATION (ORDER: on_start → tick → on_stop)
// ALL THREE METHODS MUST BE IMPLEMENTED - NO EXCEPTIONS!

void PlayerCtrlCmbSystem::on_start(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtrlCmbSystem] Started");
}

void PlayerCtrlCmbSystem::tick(ecs::Registry& registry, float dt) {
    (void)dt;
    // The share range and the catalog rows stand on the manager row; read before the figures are walked.
    auto managers = registry.view<PlayerMgrTag, PlayerInpCtlgCmbComponent, PlayerInpCmbShrComponent>();
    if (managers.begin() == managers.end()) {
        return;
    }
    const ecs::Entity manager = *managers.begin();
    const auto& ctlg = managers.get<PlayerInpCtlgCmbComponent>(manager);
    const auto& shr = managers.get<PlayerInpCmbShrComponent>(manager);

    for (auto [entity, raw, knbk_raw] :
         registry.view<PlayerInpCmbRawComponent, PlayerInpCmbKnbkRawComponent>().each()) {
        auto& cmb = registry.get_or_emplace<PlayerInpCmbComponent>(entity);

        // Slow: the intensity counts only while the slow flag is set.
        const bool slow_set = ase::types::is_in_rng_f(raw.slow_active, ctlg.flag_set_min, shr.share_max);
        cmb.slow_intensity =
            (slow_set && ase::types::is_val_float(raw.slow_intensity)) ? raw.slow_intensity : shr.share_min;

        // Frost: a movement reduction of its own, multiplied with the slow by the mover.
        cmb.freeze_slow = ase::types::is_val_float(raw.freeze_slow) ? raw.freeze_slow : shr.share_min;

        // Stuns: seconds remaining; a positive value holds the figure in place.
        cmb.landing_stun = ase::types::is_pos_float(raw.landing_stun) ? raw.landing_stun : ctlg.stun_none;
        cmb.patzer_stun = ase::types::is_pos_float(raw.patzer_stun) ? raw.patzer_stun : ctlg.stun_none;

        // Knockback: the row stands only while the flag is set and all three displacements are found.
        const bool knbk_set = ase::types::is_in_rng_f(knbk_raw.active, ctlg.flag_set_min, shr.share_max) &&
                              ase::types::is_val_float(knbk_raw.disp_x) &&
                              ase::types::is_val_float(knbk_raw.disp_y) &&
                              ase::types::is_val_float(knbk_raw.disp_z);
        if (!knbk_set) {
            registry.remove<PlayerInpCmbKnbkComponent>(entity);
            continue;  // no knockback runs on this figure in this frame
        }
        auto& knbk = registry.emplace_or_replace<PlayerInpCmbKnbkComponent>(entity);
        knbk.disp_x = knbk_raw.disp_x;
        knbk.disp_y = knbk_raw.disp_y;
        knbk.disp_z = knbk_raw.disp_z;
    }
}

void PlayerCtrlCmbSystem::on_stop(ecs::Registry& /*registry*/) {
    log::debug("[PlayerCtrlCmbSystem] Stopped");
}

}  // namespace ase::player
