/**
 * ASE ECS TEST
 *
 * @file        test_player_obsv.cpp
 * @brief       The observation lines of ase-player stand once per change of their counts, never once per heartbeat
 * @description PlayerLogObsvSystem wrote its two count lines in every Observation heartbeat: 174 lines from 87
 *              heartbeats in the vivarium window run of 2026-12-02 11:55, while the counts changed once
 *              (PLAN_ASE_VIVARIUM_PHASE_13_LOG, register F1522). The heartbeat asks, the change answers, as in the
 *              metabolism log (CAUSA_ASE_METABOLISM, F1448). Checked here over the REAL system:
 *                - entry: the first heartbeat logs both lines whole
 *                - repeat: heartbeats with the same counts log nothing and are counted on the manager
 *                - change: a figure that starts to walk logs the first line whole with the heartbeats the
 *                  counts before held; the second line, unchanged, stays silent
 *                - end: the stop names the counts that stand with their heartbeats
 *              The process logger is swapped for one whose sink keeps every line for the length of the case.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @category    process/analysis/statistics
 * @usecase     usecase:5130 - play a character
 * @actor       SS/PC
 * @register    F1522
 * @created     2026-12-02
 * @modified    2026-12-02
 * @version     00.00.00.00000 [seed]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * doctest CHECK/REQUIRE only - never assert() (Release/NDEBUG no-op). The case joins the doctest target
 * ase-player-test beside test_player.cpp; the standard test (test_player_standard.cpp) is the framework
 * entry and carries no case.
 */

#include <doctest/doctest.h>

#include <ase/player/components/state/player_sta_idnt_comp.hpp>
#include <ase/player/components/state/player_stat_obsv_medm_comp.hpp>
#include <ase/player/components/tag/player_gait_stnd_tag.hpp>
#include <ase/player/components/tag/player_gait_walk_tag.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/components/tag/player_spnd_tag.hpp>
#include <ase/player/systems/log/player_log_obsv_sys.hpp>

#include <ase/ecs/system.hpp>

#include <ase/log/log.hpp>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/spdlog.h>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

using namespace ase::player;
using namespace ase::ecs;

namespace {

constexpr float OBSV_BEAT_DT = 1.0f;     // one Observation heartbeat
constexpr uint32_t OBSV_REPEATS = 5u;    // heartbeats with the same counts after the entry

/** Collects the lines the system logs, to count how often a line stands. */
class ObsvLineProbe {
public:
    ObsvLineProbe() : kept_(ase::log::internal::logger_slot()) {
        auto sink = std::make_shared<spdlog::sinks::callback_sink_mt>([this](const spdlog::details::log_msg& msg) {
            lines_.emplace_back(msg.payload.data(), msg.payload.size());
        });
        auto logger = std::make_shared<spdlog::logger>("player-obsv-probe", sink);
        logger->set_level(spdlog::level::trace);
        ase::log::internal::logger_slot() = logger;
    }
    ~ObsvLineProbe() { ase::log::internal::logger_slot() = kept_; }
    ObsvLineProbe(const ObsvLineProbe&) = delete;
    ObsvLineProbe& operator=(const ObsvLineProbe&) = delete;

    /** The lines that contain `part`. */
    uint32_t holding(const std::string& part) const {
        uint32_t found = 0u;
        for (const std::string& line : lines_) {
            found += line.find(part) != std::string::npos ? 1u : 0u;
        }
        return found;
    }

private:
    std::shared_ptr<spdlog::logger> kept_;
    std::vector<std::string> lines_;
};

}  // anonymous namespace

TEST_CASE("F1522: the observation lines stand once per change of their counts, with the heartbeats held") {
    /* RED when: a heartbeat with the same counts writes a line again (174 lines from 87 heartbeats in the window
     * run), a change does not name the heartbeats the counts before held, an unchanged line speaks at a change of
     * the other, or the stop is silent. */
    ObsvLineProbe probe;
    Registry reg;
    const auto manager = reg.create();
    reg.emplace<PlayerMgrTag>(manager);
    const auto figure = reg.create();
    reg.emplace<PlayerStaIdntComponent>(figure);
    reg.emplace<PlayerGaitStndTag>(figure);
    reg.emplace<PlayerSpndTag>(figure);

    PlayerLogObsvSystem obsv;
    obsv.on_start(reg);

    // Entry: both lines whole.
    obsv.tick(reg, OBSV_BEAT_DT);
    CHECK(probe.holding("players:1 -> idle:1 -> walk:0") == 1u);
    CHECK(probe.holding("dirty:0 -> spawned:1 -> chk_chg:0") == 1u);

    // Repeat: the same counts log nothing and are counted.
    for (uint32_t beat = 0u; beat < OBSV_REPEATS; ++beat) {
        obsv.tick(reg, OBSV_BEAT_DT);
    }
    CHECK(probe.holding("[PlayerLogObsvSystem] players:") == 1u);
    CHECK(probe.holding("[PlayerLogObsvSystem] dirty:") == 1u);
    CHECK(reg.get<PlayerStatObsvMedmComponent>(manager).beats == 1u + OBSV_REPEATS);

    // Change: the figure walks; the first line names it with the heartbeats before, the second stays silent.
    reg.remove<PlayerGaitStndTag>(figure);
    reg.emplace<PlayerGaitWalkTag>(figure);
    obsv.tick(reg, OBSV_BEAT_DT);
    CHECK(probe.holding("players:1 -> idle:0 -> walk:1 -> run:0 -> jump:0 -> fall:0 -> water:0 "
                        "(the counts before held 6 heartbeat(s))") == 1u);
    CHECK(probe.holding("[PlayerLogObsvSystem] dirty:") == 1u);

    // End: the counts that stand, with their heartbeats.
    obsv.on_stop(reg);
    CHECK(probe.holding("stopped on players:1 -> idle:0 -> walk:1") == 1u);
    CHECK(probe.holding("stopped on dirty:0 -> spawned:1 -> chk_chg:0, held 7 heartbeat(s)") == 1u);
}
