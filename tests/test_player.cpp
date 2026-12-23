// The doctest entry point is a compile definition of this target, set in tests/CMakeLists.txt —
// it reaches the translation unit before every #include, so doctest still generates exactly one
// main() here. A #define in the source would be a macro definition in C++, which is forbidden.
//
// Copyright (c) Jan Ohlmann. All rights reserved.
// Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
// SPDX-License-Identifier: LicenseRef-ASE-LIC
#include <doctest/doctest.h>

/**
 * ASE Player Module Tests (ECS)
 *
 * @usecase     usecase:101557 - receive a spawn request
 *
 * doctest CHECK/REQUIRE only - never assert(). All five compile_commands.json of the servers
 * carry -O3 -DNDEBUG, and under NDEBUG assert(expr) expands to ((void)0): the expression is never
 * compiled, so an assert may name fields that no longer exist and the build stays green.
 *
 * WHAT IS DRIVEN HERE: the REAL systems of the module. The lifecycle chain answers spawn and
 * despawn requests, the teleport lever moves a figure, the session start pulses once. Every
 * system that splits world metres into chunk and local reads the chunk edge from the manager
 * row; the test lays TER_CONST_CHUNK_SIZE on the hub and lets PlayerChnkCnstSynSystem carry it
 * there, the way the server does in Ingestion.
 *
 * THE GROUND IS NOT COMPUTED HERE. ase-player holds no gravity and no ground (CAUSA_ASE_PHYSICS,
 * DoD 07-K): the spawn lays the figure at y = 0, PlayerSimWalkSystem files the step, ase-physics
 * answers the place on HUB_PHYS_STAND, and PlayerSimStndSystem takes that answer back. This suite
 * stands in for ase-physics with answer_as_physics(): it lays exactly the PlayerInpStndComponent and
 * PlayerInpStndVlcyComponent that PlayerHubStndSyncSystem lays from the row, for a body that stands
 * where it was filed and was granted the speed it wished. The
 * fall into a dug hole is covered by the host test of ase-physics.
 *
 * A CHECK THAT TURNS RED ON A REAL RUN IS A FINDING, NOT A REGRESSION. Do not weaken the check.
 */

#include <ase/player/player.hpp>
// The lifecycle chain: birth, errand, death - three systems in Dynamics.
#include <ase/player/systems/lifecycle/player_life_spwn_sys.hpp>
#include <ase/player/systems/lifecycle/player_life_roam_ini_sys.hpp>
#include <ase/player/systems/lifecycle/player_life_desp_sys.hpp>
// The teleport lever and the session-start pulse (register D0703)
#include <ase/player/systems/sync/player_sync_tlpt_sys.hpp>
#include <ase/player/systems/simulation/player_sim_tlpt_sys.hpp>
// The step filed to ase-physics and its answer taken back (07.13)
#include <ase/player/systems/simulation/player_sim_walk_sys.hpp>
#include <ase/player/systems/simulation/player_sim_stnd_sys.hpp>
#include <ase/player/components/input/player_inp_stnd_comp.hpp>
#include <ase/player/components/input/player_inp_stnd_vlcy_comp.hpp>
#include <ase/player/components/state/player_sta_frm_comp.hpp>
#include <ase/player/components/state/player_sta_plcm_comp.hpp>
#include <ase/player/components/buffer/player_buf_walk_comp.hpp>
#include <ase/player/components/state/player_sta_vel_wish_comp.hpp>
#include <ase/player/components/state/player_sta_gait_comp.hpp>
#include <ase/player/components/tag/player_stnd_grnd_tag.hpp>
#include <ase/player/components/tag/player_walk_rplc_tag.hpp>
#include <ase/player/systems/anticheat/player_acc_mov_sys.hpp>
#include <ase/player/systems/hub/player_hub_sess_strt_sys.hpp>
#include <ase/player/systems/state/player_sta_gait_sys.hpp>
#include <ase/player/components/tag/player_gait_stnd_tag.hpp>
#include <ase/player/components/tag/player_gait_walk_tag.hpp>
#include <ase/player/components/tag/player_gait_run_tag.hpp>
// The motion row of the star (07.8): course, horizontal velocity and gait mark per figure
#include <ase/player/systems/hub/player_hub_motn_sys.hpp>
#include <ase/player/components/tag/player_spnd_tag.hpp>
// The loaded area of a figure (07.7): the disc of its plate, and the rim that keeps it inside
#include <ase/player/systems/sync/player_area_syn_sys.hpp>
#include <ase/player/systems/simulation/player_sim_bndy_sys.hpp>
#include <ase/player/components/input/player_inp_area_comp.hpp>
#include <ase/player/components/input/player_inp_grnd_comp.hpp>
#include <ase/player/components/state/player_sta_wrld_comp.hpp>
#include <ase/player/components/tag/player_area_bndy_tag.hpp>
// The chunk edge of the terrain protocol, laid on the manager row by its sync system
#include <ase/player/systems/sync/player_chnk_cnst_syn_sys.hpp>
#include <ase/player/components/input/player_inp_chnk_cnst_comp.hpp>
#include <ase/player/components/tag/player_mgr_tag.hpp>
#include <ase/player/components/input/player_inp_tlpt_comp.hpp>
#include <ase/player/components/tag/player_sess_strt_tag.hpp>
#include <ase/player/components/tag/player_sess_done_tag.hpp>
// The turn on the spot (fig.turn): the host row laid out, then turned out at the turn rate
#include <ase/player/systems/hub/player_hub_turn_sys.hpp>
#include <ase/player/systems/control/player_ctrl_turn_sys.hpp>
#include <ase/player/components/input/player_inp_turn_comp.hpp>
#include <ase/player/components/input/player_inp_ext_comp.hpp>
// The wish of the legs and the pace beside it (usecase:101588)
#include <ase/player/systems/control/player_ctrl_mov_sys.hpp>
// The heading of a walking figure on the shortest arc, the span of the sprint level (B0943)
#include <ase/player/systems/control/player_ctrl_inp_sys.hpp>
#include <ase/player/systems/sync/player_sync_inp_sys.hpp>
#include <ase/player/components/input/player_inp_cam_comp.hpp>
#include <ase/player/components/input/player_inp_cmb_comp.hpp>
#include <ase/player/components/request/player_req_turn_comp.hpp>
#include <ase/player/components/state/player_sta_yaw_comp.hpp>
#include <ase/player/components/tag/player_drty_tag.hpp>
// Water under the figure (usecase:101588, CAUSA_ASE_HYDRO item 6, B0358)
#include <ase/player/systems/sync/player_hub_watr_sync_sys.hpp>
#include <ase/player/systems/state/player_sta_sts_sys.hpp>
#include <ase/player/components/input/player_inp_watr_comp.hpp>
#include <ase/player/components/state/player_sta_idnt_comp.hpp>
#include <ase/player/components/tag/player_stnd_watr_tag.hpp>
// The seat of a new figure (usecase:101637, D2467)
#include <ase/player/systems/hub/player_hub_slot_pub_sys.hpp>
#include <ase/player/components/request/player_req_slot_comp.hpp>
#include <ase/player/components/request/player_req_spwn_res_comp.hpp>
#include <ase/player/components/state/player_sta_slot_comp.hpp>
#include <ase/player/components/tag/player_slot_pnd_tag.hpp>
// The shipped catalog through the real chain: every number a case checks against is a row of data/player_catalog.json
#include <ase/player/components/data/player_dat_num_comp.hpp>
#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>
#include <ase/player/systems/initialization/player_ini_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_pin_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_jdg_sys.hpp>
#include <ase/player/systems/initialization/player_ctlg_idx_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_gear_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_body_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_acc_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_frm_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_cmb_syn_sys.hpp>
#include <ase/player/systems/sync/player_ctlg_roam_syn_sys.hpp>
#include <ase/math/math.hpp>
#include <ase/hub/api.hpp>
#include <entt/core/hashed_string.hpp>
#include <ase/ecs/system.hpp>
#include <ase/ecs/app.hpp>
#include <ase/ecs/internal/dependency_sorter.hpp>
#include <ase/containers/vector.hpp>
#include <ase/containers/hash_map.hpp>
#include <cstring>
// A NaN yaw of the host (std::nanf): the turn row that carries it must turn nothing
#include <cmath>
// Names in INFO lines as text: doctest prints a raw `const char*` as an ADDRESS unless
// DOCTEST_CONFIG_TREAT_CHAR_STAR_AS_STRING is set, and the message would name no system.
#include <string>

using namespace ase;
using namespace ase::player;

namespace {

constexpr uint32_t LIFECYCLE_STAGE_COUNT = 3u;

/**
 * The chunk edge the terrain protocol sets (TER_CONST_CHUNK_SIZE in hub_constants.json). The test
 * lays it on the hub; every recombination of chunk and local below multiplies with this value.
 */
constexpr float TEST_CHUNK_EDGE_M = 32.0f;

/**
 * Lays the chunk edge on the hub and lets the REAL PlayerChnkCnstSynSystem fill the input row of
 * the manager. Without it every player system that splits world metres finds no edge and leaves
 * the pass, and the spawn request stays unanswered.
 */
void lay_player_catalog(ase::ecs::Registry& registry);

void lay_chunk_edge(ase::ecs::Registry& registry) {
    using namespace entt::literals;
    // The manager row carries the catalog as the server lays it in Initialization: every system under test reads
    // its gears, its area margin, its state values and its seat bounds there and leaves the pass without them.
    lay_player_catalog(registry);
    bool has_mgr = false;
    for (auto mgr : registry.view<PlayerMgrTag>()) {
        (void)mgr;
        has_mgr = true;
    }
    if (!has_mgr) {
        registry.emplace<PlayerMgrTag>(registry.create());
    }
    hub::set(registry, hub::GLOBAL, "TER_CONST_CHUNK_SIZE"_hs, TEST_CHUNK_EDGE_M);
    PlayerChnkCnstSynSystem edge_sync;
    edge_sync.tick(registry, 0.0f);
}

/**
 * The shipped catalog laid as the module lays it: PlayerIniSystem reads data/player_catalog.json, the pins, the
 * judgment and the index follow, and the gear, body and anticheat syncs lay the rows on the manager that the systems
 * under test read. Every number a case checks against comes from these rows (player_row), never from a constant of
 * the source: the file is the one place of the gears, the gait scale, the area margin and the state values.
 */
void lay_player_catalog(ase::ecs::Registry& registry) {
    if (registry.ctx().find<PlayerCtlgIdxResourceManager>() != nullptr) {
        return;  // laid once per registry: a second chain would lay every row twice
    }
    bool has_mgr = false;
    for (auto mgr : registry.view<PlayerMgrTag>()) {
        (void)mgr;
        has_mgr = true;
    }
    if (!has_mgr) {
        registry.emplace<PlayerMgrTag>(registry.create());
    }
    PlayerIniSystem ini;
    PlayerCtlgPinSystem pin;
    PlayerCtlgJdgSystem jdg;
    PlayerCtlgIdxSystem idx;
    ini.on_start(registry);
    pin.on_start(registry);
    jdg.on_start(registry);
    idx.on_start(registry);
    for (uint32_t pass = 0u; pass < 2u; ++pass) {
        ini.tick(registry, 1.0f);
        pin.tick(registry, 1.0f);
        jdg.tick(registry, 1.0f);
        idx.tick(registry, 1.0f);
    }
    PlayerCtlgGearSynSystem gear;
    PlayerCtlgBodySynSystem body;
    PlayerCtlgAccSynSystem acc;
    PlayerCtlgFrmSynSystem frm;
    PlayerCtlgCmbSynSystem cmb;
    PlayerCtlgRoamSynSystem roam;
    gear.on_start(registry);
    body.on_start(registry);
    acc.on_start(registry);
    frm.on_start(registry);
    cmb.on_start(registry);
    roam.on_start(registry);
    gear.tick(registry, 1.0f);
    body.tick(registry, 1.0f);
    acc.tick(registry, 1.0f);
    frm.tick(registry, 1.0f);
    cmb.tick(registry, 1.0f);
    roam.tick(registry, 1.0f);
}

/** The number of the catalog row at table and key; NaN when the registry holds no such row, so every check fails. */
float player_row(ase::ecs::Registry& registry, const char* table, const char* key) {
    const auto* index = registry.ctx().find<PlayerCtlgIdxResourceManager>();
    if (index == nullptr) {
        return std::nanf("");
    }
    const auto row = static_cast<ase::ecs::Entity>(
        index->get_row(static_cast<uint32_t>(entt::hashed_string::value(table)),
                       static_cast<uint32_t>(entt::hashed_string::value(key))));
    const auto* number = registry.valid(row) ? registry.try_get<PlayerDatNumComponent>(row) : nullptr;
    return number != nullptr ? number->value : std::nanf("");
}

/**
 * The lifecycle chain as player_module.hpp registers it in Dynamics: PlayerLifeSpwnSystem answers
 * spawn requests, PlayerLifeRoamIniSystem sends a newborn walker on its errand, and
 * PlayerLifeDespSystem answers despawn requests. A helper that ticked only the first one would
 * leave every despawn request unanswered.
 *
 * The names of the stages it ticked land in `ran`, in tick order - the order case at the end of
 * this file reads them from there, so the list it checks is the list that runs.
 */
void run_lifecycle(ase::ecs::Registry& registry, const char* (&ran)[LIFECYCLE_STAGE_COUNT]) {
    PlayerLifeSpwnSystem spwn;
    PlayerLifeRoamIniSystem roam;
    PlayerLifeDespSystem desp;
    ase::ecs::System* const stages[LIFECYCLE_STAGE_COUNT] = {&spwn, &roam, &desp};
    for (uint32_t i = 0; i < LIFECYCLE_STAGE_COUNT; ++i) {
        ran[i] = stages[i]->name();
        stages[i]->tick(registry, 0.0f);
    }
}

void run_lifecycle(ase::ecs::Registry& registry) {
    const char* ran[LIFECYCLE_STAGE_COUNT] = {};
    run_lifecycle(registry, ran);
}

// Process spawn request synchronously by running the lifecycle chain
ase::ecs::Entity do_spawn_request(
    ase::ecs::Registry& registry,
    const char* player_id,
    float x, float z
) {
    auto request_entity = registry.create();
    auto& request = registry.emplace<PlayerReqSpwnComponent>(request_entity);
    std::strncpy(request.player_id, player_id, sizeof(request.player_id) - 1);
    request.player_id[sizeof(request.player_id) - 1] = '\0';
    request.x = x;
    request.z = z;

    lay_chunk_edge(registry);
    run_lifecycle(registry);

    ase::ecs::Entity spawned_entity = ase::ecs::NullEntity;
    auto* result = registry.try_get<PlayerReqSpwnResComponent>(request_entity);
    if (result && result->success) {
        spawned_entity = result->spawned_entity;
    }

    registry.destroy(request_entity);
    return spawned_entity;
}

bool do_despawn_request(
    ase::ecs::Registry& registry,
    const char* player_id
) {
    auto request_entity = registry.create();
    auto& request = registry.emplace<PlayerReqDespComponent>(request_entity);
    std::strncpy(request.player_id, player_id, sizeof(request.player_id) - 1);
    request.player_id[sizeof(request.player_id) - 1] = '\0';

    run_lifecycle(registry);

    bool success = false;
    auto* result = registry.try_get<PlayerReqDespResComponent>(request_entity);
    if (result) {
        success = result->success;
    }

    registry.destroy(request_entity);
    return success;
}

ase::ecs::Entity do_find_player(ase::ecs::Registry& registry, const char* player_id) {
    auto view = registry.view<PlayerStaIdntComponent>();
    for (auto [entity, identity] : view.each()) {
        if (std::strcmp(identity.player_id, player_id) == 0) {
            return entity;
        }
    }
    return ase::ecs::NullEntity;
}

ase::containers::Vector<ase::containers::Pair<std::string, ase::ecs::Entity>> do_get_all_players(ase::ecs::Registry& registry) {
    ase::containers::Vector<ase::containers::Pair<std::string, ase::ecs::Entity>> result;
    auto view = registry.view<PlayerStaIdntComponent>();
    for (auto [entity, identity] : view.each()) {
        result.emplace_back(identity.player_id, entity);
    }
    return result;
}

/**
 * Stands in for ase-physics and PlayerHubStndSyncSystem: the body stands exactly where the figure
 * filed it in its last PlayerBufWalkComponent, on its ground, after the placement it follows from.
 * `vel_y` and `grounded` let a case answer a falling body. No view: one named figure.
 */
void answer_as_physics(ase::ecs::Registry& registry, ase::ecs::Entity figure, float vel_y, bool grounded) {
    const auto& walk = registry.get<PlayerBufWalkComponent>(figure);
    const auto& placement = registry.get<PlayerStaPlcmComponent>(figure);
    auto& stand = registry.get_or_emplace<PlayerInpStndComponent>(figure);
    stand.x = walk.x;
    stand.y = walk.y;
    stand.z = walk.z;
    stand.vel_y = vel_y;
    stand.seq = placement.seq;
    auto& granted = registry.get_or_emplace<PlayerInpStndVlcyComponent>(figure);
    granted.vel_x = walk.vel_x;
    granted.vel_z = walk.vel_z;
    if (grounded) {
        registry.emplace_or_replace<PlayerStndGrndTag>(figure);
        return;
    }
    registry.remove<PlayerStndGrndTag>(figure);
}

}  // anonymous namespace

/**
 * THE GEARS AND THE STATE VALUES, FROM THE SHIPPED CATALOG
 *
 * The gears and the state values are rows of data/player_catalog.json (movement_gears, state_values), laid by the
 * real start chain: a gear order the file breaks, or a state value it moves, turns this case red at the run.
 */

TEST_CASE("usecase:101588: the shipped gears climb and the state values stand where the wire carries them") {
    ase::ecs::Registry registry;
    lay_player_catalog(registry);
    const float walk = player_row(registry, "movement_gears", "walk_mps");
    const float run = player_row(registry, "movement_gears", "run_mps");
    // RED when: a gear row is missing or the walking gear stands still - every figure would ask no pace.
    CHECK(walk > 0.0f);
    // RED when: the running gear is no faster than the walking gear - the sprint level would slow the figure down.
    CHECK(run > walk);
    // RED when: the jump row is missing or pushes nothing - a jump request would lift no body.
    CHECK(player_row(registry, "movement_gears", "jump_impulse") > 0.0f);
    // RED when: a state value moves - the client reads ground 0, jumping 3 and falling 4 off the state row.
    CHECK(player_row(registry, "state_values", "ground") == doctest::Approx(0.0f));
    CHECK(player_row(registry, "state_values", "jumping") == doctest::Approx(3.0f));
    CHECK(player_row(registry, "state_values", "falling") == doctest::Approx(4.0f));
}

/**
 * COMPONENT TESTS, AT RUNTIME
 */

TEST_CASE("player components hold the values written into them") {
    ase::ecs::Registry registry;
    auto entity = registry.create();

    // Add PlayerStaIdntComponent
    auto& identity = registry.emplace<PlayerStaIdntComponent>(entity);
    std::strncpy(identity.player_id, "test_player_1", sizeof(identity.player_id) - 1);
    identity.player_id[sizeof(identity.player_id) - 1] = '\0';
    identity.spawned_at_ms = 1000;
    identity.last_input_ms = identity.spawned_at_ms;
    CHECK(std::strcmp(identity.player_id, "test_player_1") == 0);

    // The position is chunk-relative: 10 m lies in cell 0 at local 10
    auto& pos = registry.emplace<PlayerStaPosComponent>(entity);
    pos.chunk_x = 0;
    pos.local_x = 10.0f;
    pos.y = 5.0f;
    pos.chunk_z = 0;
    pos.local_z = 20.0f;
    CHECK(pos.chunk_x == 0);
    CHECK(pos.local_x == 10.0f);
    CHECK(pos.y == 5.0f);
    CHECK(pos.local_z == 20.0f);

    // The view direction lives in its own component
    auto& yaw = registry.emplace<PlayerStaYawComponent>(entity);
    yaw.yaw = 1.57f;
    CHECK(yaw.yaw == 1.57f);

    // Add PlayerStaVelComponent
    auto& vel = registry.emplace<PlayerStaVelComponent>(entity);
    vel.vx = 1.0f;
    vel.vy = -9.8f;
    vel.vz = 0.5f;
    CHECK(vel.vx == 1.0f);
    CHECK(vel.vy == -9.8f);

    // Add PlayerStaPhysComponent
    auto& physics = registry.emplace<PlayerStaPhysComponent>(entity);
    physics.on_ground = false;
    CHECK(!physics.on_ground);

    // Add PlayerStaStsComponent
    auto& state = registry.emplace<PlayerStaStsComponent>(entity);
    state.sts = 4u;  // any state number: the component holds what it is given
    CHECK(state.sts == 4u);

    // Add PlayerStaChkComponent
    auto& chunk = registry.emplace<PlayerStaChkComponent>(entity);
    chunk.chunk_x = 2;
    chunk.chunk_y = 3;
    CHECK(chunk.chunk_x == 2);
    CHECK(chunk.chunk_y == 3);
}

TEST_CASE("spawn via PlayerLifeSpwnSystem") {
    ase::ecs::Registry registry;

    // No terrain setup: the spawn path reads its ground height from the hub, not from a terrain
    // chunk. The movement values come from types.hpp, the chunk edge from the manager row.

    // Spawn player via lifecycle system
    auto entity = do_spawn_request(registry, "spawn_test", 100.0f, 200.0f);
    REQUIRE(entity != ase::ecs::NullEntity);

    // Find player via view query
    auto found = do_find_player(registry, "spawn_test");
    CHECK(found == entity);

    // Verify components
    auto* identity = registry.try_get<PlayerStaIdntComponent>(entity);
    REQUIRE(identity != nullptr);
    CHECK(std::strcmp(identity->player_id, "spawn_test") == 0);

    auto* pos = registry.try_get<PlayerStaPosComponent>(entity);
    REQUIRE(pos != nullptr);

    /**
     * THE POSITION IS CHUNK-RELATIVE, AND THE SPLIT IS LOSSLESS.
     *
     * The producer splits the requested world coordinate into chunk and local with the edge it
     * reads from the manager row, so chunk and local recombine to the request. The check uses the
     * edge the test laid on the hub rather than a chunk number worked out by hand.
     */
    CHECK(static_cast<float>(pos->chunk_x) * TEST_CHUNK_EDGE_M + pos->local_x
          == 100.0f);
    CHECK(static_cast<float>(pos->chunk_z) * TEST_CHUNK_EDGE_M + pos->local_z
          == 200.0f);

    /**
     * THE HEIGHT IS 0, AND THAT IS A FINDING, NOT A WEAKENED CHECK.
     *
     * The spawn system reads no ground: it lays the figure at y = 0, and the height arrives with
     * the first stand answer of ase-physics (see the head of this file and the stand case below).
     */
    CHECK(pos->y == 0.0f);

    auto* physics = registry.try_get<PlayerStaPhysComponent>(entity);
    REQUIRE(physics != nullptr);
    CHECK(physics->on_ground == true);

    // A second spawn under the same id is refused
    auto again = do_spawn_request(registry, "spawn_test", 0.0f, 0.0f);
    CHECK(again == ase::ecs::NullEntity);

    // Find non-existent
    auto notfound = do_find_player(registry, "nonexistent");
    CHECK(notfound == ase::ecs::NullEntity);
}

TEST_CASE("despawn via PlayerLifeSpwnSystem") {
    ase::ecs::Registry registry;

    // Spawn and despawn
    do_spawn_request(registry, "despawn_test", 0.0f, 0.0f);
    REQUIRE(do_find_player(registry, "despawn_test") != ase::ecs::NullEntity);

    bool result = do_despawn_request(registry, "despawn_test");
    CHECK(result == true);
    CHECK(do_find_player(registry, "despawn_test") == ase::ecs::NullEntity);

    // Cannot despawn again
    result = do_despawn_request(registry, "despawn_test");
    CHECK(result == false);
}

TEST_CASE("get_all_players via view") {
    ase::ecs::Registry registry;

    // Spawn multiple players
    do_spawn_request(registry, "player_a", 0.0f, 0.0f);
    do_spawn_request(registry, "player_b", 10.0f, 10.0f);
    do_spawn_request(registry, "player_c", 20.0f, 20.0f);

    auto all = do_get_all_players(registry);
    CHECK(all.size() == 3);
}

TEST_CASE("lifecycle chain: run_lifecycle holds the family the module registers, in its order") {
    // Neither list is written down here: the module's run is sorted out of its registration with
    // the sorter App::startup runs, the driver's run is what run_lifecycle() ticks. The family is
    // every PlayerLife* system of the module's Dynamics run. A stage cut into the chain turns
    // THIS case red, instead of leaving the cases above to ask a system that no longer answers.
    ase::ecs::App module_app;
    module_app.add_module<PlayerModule>();
    const auto cycles =
        ase::ecs::internal::sort_systems_by_dependencies(module_app.system_registry());
    REQUIRE(cycles.empty());
    const auto& module_run = module_app.systems_for(ase::ecs::Schedule::Dynamics);

    constexpr uint32_t FAMILY_CAP = 16u;
    const char* family[FAMILY_CAP] = {};
    uint32_t family_n = 0u;
    for (size_t i = 0; i < module_run.size(); ++i) {
        if (module_run[i] == nullptr) continue;
        const char* name = module_run[i]->name();
        if (std::strncmp(name, "PlayerLife", 10) != 0) continue;
        REQUIRE(family_n < FAMILY_CAP);
        family[family_n++] = name;
    }

    ase::ecs::Registry registry;
    const char* ran[LIFECYCLE_STAGE_COUNT] = {};
    run_lifecycle(registry, ran);

    for (uint32_t i = 0; i < family_n; ++i) {
        bool driven = false;
        for (uint32_t k = 0; k < LIFECYCLE_STAGE_COUNT; ++k) {
            if (ran[k] != nullptr && std::strcmp(family[i], ran[k]) == 0) driven = true;
        }
        INFO("registered by the module, not driven by run_lifecycle: " << std::string(family[i]));
        CHECK(driven);
    }
    REQUIRE(family_n == LIFECYCLE_STAGE_COUNT);
    for (uint32_t i = 0; i < LIFECYCLE_STAGE_COUNT; ++i) {
        INFO("position " << i << ": the module runs " << std::string(family[i])
                         << ", run_lifecycle runs " << std::string(ran[i]));
        CHECK(std::strcmp(family[i], ran[i]) == 0);
    }
}

TEST_CASE("teleport lever moves the position, never the velocity, and the teleport authority sees it") {
    using namespace entt::literals;
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "tele_test", 10.0f, 0.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    const uint32_t lever_owner = entt::hashed_string{"tele_test"}.value();
    const uint32_t owner = static_cast<uint32_t>(entity);

    PlayerSyncTlptSystem sync;
    PlayerSimTlptSystem tlpt;
    PlayerSimWalkSystem walk;
    PlayerSimStndSystem stnd;
    PlayerAccMovSystem acc;

    // The born figure is placed once: PlayerSimWalkSystem lays its frame, ase-physics answers.
    walk.tick(registry, 0.0f);
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);
    const uint32_t first_placement = registry.get<PlayerStaPlcmComponent>(entity).seq;
    acc.tick(registry, 0.0f);  // the detector's first tick only records the baseline

    // RED when: the jump goes through the velocity (the speed authority would fire instead) or the
    // carry across the cell edge is lost (40 m from x = 10 crosses the 32 m edge).
    hub::set(registry, lever_owner, "PLR_CHEAT_TELEPORT"_hs, 40.0f);
    sync.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerInpTlptComponent>(entity));
    CHECK(registry.get<PlayerInpTlptComponent>(entity).jump_m == doctest::Approx(40.0f));
    tlpt.tick(registry, 0.0f);

    // RED when: the jump is not a new placement - the next answer of ase-physics would walk the
    // figure back to where it stood.
    CHECK(registry.all_of<PlayerWalkRplcTag>(entity));
    walk.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerWalkRplcTag>(entity));
    CHECK(registry.get<PlayerStaPlcmComponent>(entity).seq == first_placement + 1u);
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);

    // The carry over the chunk edge is done by PlayerSimStndSystem when it takes the answer back.
    const auto& pos = registry.get<PlayerStaPosComponent>(entity);
    CHECK(static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x ==
          doctest::Approx(50.0f));
    CHECK(pos.local_x >= 0.0f);
    CHECK(pos.local_x < TEST_CHUNK_EDGE_M);
    const auto& vel = registry.get<PlayerStaVelComponent>(entity);
    CHECK(vel.vx == doctest::Approx(0.0f));
    CHECK(vel.vz == doctest::Approx(0.0f));
    acc.tick(registry, 0.0f);
    CHECK(hub::get(registry, owner, "PLAYER_MOVEMENT_SUSPICIOUS"_hs) == doctest::Approx(1.0f));

    // A cleared lever stops the jumps; the next detector pass sees a still player and drops the flag.
    hub::set(registry, lever_owner, "PLR_CHEAT_TELEPORT"_hs, 0.0f);
    sync.tick(registry, 0.0f);
    tlpt.tick(registry, 0.0f);
    walk.tick(registry, 0.0f);
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);
    CHECK(static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x ==
          doctest::Approx(50.0f));
    acc.tick(registry, 0.0f);
    CHECK(hub::get(registry, owner, "PLAYER_MOVEMENT_SUSPICIOUS"_hs) == doctest::Approx(0.0f));
}

TEST_CASE("PlayerSimStndSystem takes the stand answer of ase-physics back, and only the current one") {
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "stand_test", 20.0f, 5.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    PlayerSimWalkSystem walk;
    PlayerSimStndSystem stnd;

    // A born figure has no frame: PASS A of PlayerSimWalkSystem places it on its chunk corner.
    CHECK_FALSE(registry.all_of<PlayerStaFrmComponent>(entity));
    walk.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerStaFrmComponent, PlayerStaPlcmComponent, PlayerBufWalkComponent>(entity));
    CHECK(registry.get<PlayerStaPlcmComponent>(entity).seq == 1u);
    CHECK(registry.get<PlayerBufWalkComponent>(entity).x == doctest::Approx(20.0f));

    // RED when: the height or the fall of the body is not taken back. A body 1.5 m above its frame
    // level, falling, off its ground.
    auto& stand = registry.get_or_emplace<PlayerInpStndComponent>(entity);
    stand.x = 20.0f;
    stand.y = 1.5f;
    stand.z = 5.0f;
    stand.vel_y = -3.0f;
    stand.seq = registry.get<PlayerStaPlcmComponent>(entity).seq;
    (void)registry.get_or_emplace<PlayerInpStndVlcyComponent>(entity);
    stnd.tick(registry, 0.0f);
    const auto& pos = registry.get<PlayerStaPosComponent>(entity);
    CHECK(pos.y == doctest::Approx(1.5f));
    CHECK(registry.get<PlayerStaVelComponent>(entity).vy == doctest::Approx(-3.0f));
    CHECK_FALSE(registry.get<PlayerStaPhysComponent>(entity).on_ground);

    // RED when: the ground contact is computed instead of taken: only the mark of the answer sets it.
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);
    CHECK(registry.get<PlayerStaPhysComponent>(entity).on_ground);

    // RED when: an answer to an older placement moves the figure. The stand follows placement 1, the
    // figure was put somewhere else since.
    registry.get<PlayerStaPlcmComponent>(entity).seq += 1u;
    registry.get<PlayerInpStndComponent>(entity).x = 90.0f;
    stnd.tick(registry, 0.0f);
    CHECK(static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x == doctest::Approx(20.0f));

    // RED when: the answer overwrites a figure that was put somewhere in this frame. The tag stands
    // until PlayerSimWalkSystem lays the frame again.
    registry.get<PlayerInpStndComponent>(entity).seq = registry.get<PlayerStaPlcmComponent>(entity).seq;
    registry.emplace_or_replace<PlayerWalkRplcTag>(entity);
    stnd.tick(registry, 0.0f);
    CHECK(static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x == doctest::Approx(20.0f));

    // The same answer once the tag is gone: 90 m from the frame corner of chunk 0 is chunk 2, 26 m.
    registry.remove<PlayerWalkRplcTag>(entity);
    stnd.tick(registry, 0.0f);
    CHECK(pos.chunk_x == 2);
    CHECK(pos.local_x == doctest::Approx(26.0f));
}

TEST_CASE("usecase:101588: a figure on a plate stands on the ground, the plate height counts once (P.1)") {
    // PLAN_ASE_VIVARIUM_PHASE_11_TERR P.1, the hover bug: the frame origin of ase-physics stands at world height 0
    // (PhysicsInpWalkFrmComponent) and HUB_PHYS_STAND_Y is a world height (PhysicsHubStndPubSystem). The plate
    // level 0.31 is the plate height of the run of 2026-11-27 (lvl 0.30966005), rounded.
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "plate_height_test", 20.0f, 5.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    const float plate_level = 0.31f;
    auto& pos = registry.get<PlayerStaPosComponent>(entity);
    pos.y = plate_level;
    auto& area = registry.emplace<PlayerInpAreaComponent>(entity);
    area.level = plate_level;
    area.x = 20.0f;
    area.z = 5.0f;
    area.plate = static_cast<uint32_t>(registry.create());
    PlayerSimWalkSystem walk;
    PlayerSimStndSystem stnd;

    walk.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerStaFrmComponent, PlayerBufWalkComponent>(entity));
    CHECK(registry.get<PlayerStaFrmComponent>(entity).level == doctest::Approx(plate_level));
    // RED when: the height is filed above the plate level. ase-physics would register the body at 0 m and stand
    // it on the world ground of 0.31 m.
    CHECK(registry.get<PlayerBufWalkComponent>(entity).y == doctest::Approx(plate_level));

    // ase-physics stands the body on the ground of the plate, a world height: the sole is the body origin.
    answer_as_physics(registry, entity, 0.0f, true);
    registry.get<PlayerInpStndComponent>(entity).y = plate_level;
    stnd.tick(registry, 0.0f);

    // RED when: the answer is added to the plate level - the figure hovers by exactly the plate height (0.62 m).
    CHECK(math::abs(pos.y - plate_level) <= 0.002f);
    CHECK(registry.get<PlayerStaPhysComponent>(entity).on_ground);

    // A second step keeps the height: filed and taken back, it never grows by the level.
    walk.tick(registry, 0.0f);
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);
    CHECK(math::abs(pos.y - plate_level) <= 0.002f);
}

TEST_CASE("usecase:101588: the figure takes the speed ase-physics granted and files its own wish, never the answer") {
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "wade_test", 20.0f, 5.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    // RED when: the spawn lays no wish - PlayerCtrlMovSystem and PASS E of PlayerSimWalkSystem would skip the figure.
    REQUIRE(registry.all_of<PlayerStaVelWishComponent>(entity));
    PlayerSimWalkSystem walk;
    PlayerSimStndSystem stnd;
    walk.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerStaPlcmComponent, PlayerBufWalkComponent>(entity));

    // The figure wishes 2 m/s east and none north; the speed the body has is a value of its own.
    auto& wish = registry.get<PlayerStaVelWishComponent>(entity);
    auto& vel = registry.get<PlayerStaVelComponent>(entity);
    wish.vx = 2.0f;
    wish.vz = 0.0f;
    walk.tick(registry, 0.0f);
    CHECK(registry.get<PlayerBufWalkComponent>(entity).vel_x == doctest::Approx(2.0f));

    // RED when: the level speed of the answer is dropped. ase-physics granted half the wish east, and the brook
    // carried the figure 0.4 m/s north (PhysicsCurrSystem STEP 4, half the capsule under water).
    answer_as_physics(registry, entity, 0.0f, true);
    auto& granted = registry.get<PlayerInpStndVlcyComponent>(entity);
    granted.vel_x = 1.0f;
    granted.vel_z = 0.4f;
    stnd.tick(registry, 0.0f);
    CHECK(vel.vx == doctest::Approx(1.0f));
    CHECK(vel.vz == doctest::Approx(0.4f));
    // RED when: the answer of the ground overwrites the wish - the legs would ask for what the water allowed.
    CHECK(wish.vx == doctest::Approx(2.0f));
    CHECK(wish.vz == doctest::Approx(0.0f));

    // RED when: the next filed step is the granted speed instead of the wish (B0818). Filed back, the answer
    // would be asked for again, and the gait and the motion row would read the stick instead of the body.
    walk.tick(registry, 0.0f);
    CHECK(registry.get<PlayerBufWalkComponent>(entity).vel_x == doctest::Approx(2.0f));
    CHECK(registry.get<PlayerBufWalkComponent>(entity).vel_z == doctest::Approx(0.0f));
    CHECK(vel.vx == doctest::Approx(1.0f));
    CHECK(vel.vz == doctest::Approx(0.4f));

    // RED when: a speed of an answer to an older placement is taken. The figure was put somewhere else since.
    registry.get<PlayerStaPlcmComponent>(entity).seq += 1u;
    granted.vel_x = 0.0f;
    stnd.tick(registry, 0.0f);
    CHECK(vel.vx == doctest::Approx(1.0f));
}

TEST_CASE("usecase:5932: a figure walking into a stone stays where ase-physics held it and keeps its wish (P.7)") {
    // PLAN_ASE_VIVARIUM_PHASE_11_TERR P.7, A-18: PhysicsWalkHullSystem holds the capsule in front of the hull of a
    // camp stone and takes the speed into it; HUB_PHYS_STAND carries that place and speed. ase-player has no system
    // of its own for it: PlayerSimStndSystem takes the held place over, and the wish of the legs stays.
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "stone_test", 20.0f, 5.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    PlayerSimWalkSystem walk;
    PlayerSimStndSystem stnd;
    walk.tick(registry, 0.0f);
    auto& wish = registry.get<PlayerStaVelWishComponent>(entity);
    auto& vel = registry.get<PlayerStaVelComponent>(entity);
    auto& pos = registry.get<PlayerStaPosComponent>(entity);
    wish.vx = 2.0f;
    wish.vz = 0.5f;
    walk.tick(registry, 0.0f);

    // The free step: ase-physics stands the body where the figure filed it.
    answer_as_physics(registry, entity, 0.0f, true);
    stnd.tick(registry, 0.0f);
    const float free_x = static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x;

    // The stone: ase-physics held the body 0.3 m short of the filed place and took the speed east, the speed north
    // along the face stays.
    const float held_short = 0.3f;
    walk.tick(registry, 0.0f);
    answer_as_physics(registry, entity, 0.0f, true);
    registry.get<PlayerInpStndComponent>(entity).x -= held_short;
    auto& granted = registry.get<PlayerInpStndVlcyComponent>(entity);
    granted.vel_x = 0.0f;
    granted.vel_z = 0.5f;
    stnd.tick(registry, 0.0f);

    // RED when: the figure takes its own filed place over the held one - it would stand inside the stone.
    CHECK(static_cast<float>(pos.chunk_x) * TEST_CHUNK_EDGE_M + pos.local_x == doctest::Approx(free_x - held_short));
    // RED when: the speed into the stone survives - the gait would show a run against a wall.
    CHECK(vel.vx == doctest::Approx(0.0f));
    CHECK(vel.vz == doctest::Approx(0.5f));
    // RED when: the hold of the stone overwrites the wish - the figure could not walk on once the way is free.
    CHECK(wish.vx == doctest::Approx(2.0f));
    CHECK(wish.vz == doctest::Approx(0.5f));
}

TEST_CASE("usecase:101588: the pace is the speed of the whole stick, whatever share of it the stick gives") {
    ase::ecs::Registry registry;
    auto figure = registry.create();
    auto& input = registry.emplace<PlayerInpExtComponent>(figure);
    registry.emplace<PlayerInpCamComponent>(figure);
    auto& combat = registry.emplace<PlayerInpCmbComponent>(figure);
    registry.emplace<PlayerStaPosComponent>(figure);
    auto& wish = registry.emplace<PlayerStaVelWishComponent>(figure);
    registry.emplace<PlayerStaPhysComponent>(figure);
    PlayerCtrlMovSystem legs;
    lay_player_catalog(registry);
    const float walk = player_row(registry, "movement_gears", "walk_mps");
    const float run = player_row(registry, "movement_gears", "run_mps");

    // RED when: the pace is the speed of the stick. A quarter stick asks a quarter of the walk, its pace stays whole.
    input.inp_fwd = 0.25f;
    legs.tick(registry, 0.0f);
    CHECK(wish.vz == doctest::Approx(-0.25f * walk));
    CHECK(wish.pace == doctest::Approx(walk));

    // RED when: the pace leaves the figure as it stands still - a reader would take the rest for a figure without legs.
    input.inp_fwd = 0.0f;
    legs.tick(registry, 0.0f);
    CHECK(wish.vz == doctest::Approx(0.0f));
    CHECK(wish.pace == doctest::Approx(walk));

    // RED when: sprint or the slow of the combat star is missing in the pace the AI eases off by.
    input.inp_fwd = 1.0f;
    input.inp_sprint = 1.0f;
    combat.slow_intensity = 0.5f;
    legs.tick(registry, 0.0f);
    CHECK(wish.pace == doctest::Approx(0.5f * run));
    CHECK(wish.vz == doctest::Approx(-0.5f * run));
}

TEST_CASE("usecase:101588: the sprint is a level, every share of it asks its own pace between walk and run") {
    ase::ecs::Registry registry;
    auto figure = registry.create();
    auto& input = registry.emplace<PlayerInpExtComponent>(figure);
    registry.emplace<PlayerInpCamComponent>(figure);
    registry.emplace<PlayerInpCmbComponent>(figure);
    registry.emplace<PlayerStaPosComponent>(figure);
    auto& wish = registry.emplace<PlayerStaVelWishComponent>(figure);
    registry.emplace<PlayerStaPhysComponent>(figure);
    PlayerCtrlMovSystem legs;
    lay_player_catalog(registry);
    const float walk = player_row(registry, "movement_gears", "walk_mps");
    const float run = player_row(registry, "movement_gears", "run_mps");
    const float gap = run - walk;
    input.inp_fwd = 1.0f;

    // RED when: the sprint is a switch at one half (B0943). A thumb a quarter past the walk border asked the walk,
    // one a hair past the half the whole run: the figure jumped from 4 to 8 m/s between two frames.
    input.inp_sprint = 0.25f;
    legs.tick(registry, 0.0f);
    CHECK(wish.pace == doctest::Approx(walk + 0.25f * gap));
    CHECK(wish.vz == doctest::Approx(-(walk + 0.25f * gap)));
    input.inp_sprint = 0.75f;
    legs.tick(registry, 0.0f);
    CHECK(wish.pace == doctest::Approx(walk + 0.75f * gap));

    // RED when: the two ends move. The AI, the errand walker and the web route send 0 and 1 and get the two speeds.
    input.inp_sprint = 0.0f;
    legs.tick(registry, 0.0f);
    CHECK(wish.pace == doctest::Approx(walk));
    input.inp_sprint = 1.0f;
    legs.tick(registry, 0.0f);
    CHECK(wish.pace == doctest::Approx(run));

}

TEST_CASE("usecase:101554: a sprint level out of the share span of the star is taken as the walk") {
    using namespace entt::literals;
    ase::ecs::Registry registry;
    auto figure = registry.create();
    registry.emplace<PlayerStaPosComponent>(figure);
    registry.emplace<PlayerStaYawComponent>(figure);
    const uint32_t owner = static_cast<uint32_t>(figure);
    hub::set(registry, hub::GLOBAL, "HUB_CONST_SHARE_MIN"_hs, 0.0f);
    hub::set(registry, hub::GLOBAL, "HUB_CONST_SHARE_MAX"_hs, 1.0f);
    PlayerSyncInpSystem sync;

    // RED when: the level is cut to a switch on the way in. A half sprint reaches the legs as a half.
    hub::set(registry, owner, "PLR_INP_SPRINT"_hs, 0.5f);
    sync.tick(registry, 0.0f);
    CHECK(registry.get<PlayerInpExtComponent>(figure).inp_sprint == doctest::Approx(0.5f));

    // RED when: a level past the span is taken as it stands: at 3 the legs would ask four times the gap to the run.
    hub::set(registry, owner, "PLR_INP_SPRINT"_hs, 3.0f);
    sync.tick(registry, 0.0f);
    CHECK(registry.get<PlayerInpExtComponent>(figure).inp_sprint == doctest::Approx(0.0f));
    hub::set(registry, owner, "PLR_INP_SPRINT"_hs, -1.0f);
    sync.tick(registry, 0.0f);
    CHECK(registry.get<PlayerInpExtComponent>(figure).inp_sprint == doctest::Approx(0.0f));
}

TEST_CASE("usecase:101588: a walking figure turns to the way it walks, on the shortest arc, by game time alone") {
    ase::ecs::Registry registry;
    auto figure = registry.create();
    registry.emplace<PlayerStaIdntComponent>(figure);
    auto& heading = registry.emplace<PlayerStaYawComponent>(figure);
    auto& input = registry.emplace<PlayerInpExtComponent>(figure);
    auto& camera = registry.emplace<PlayerInpCamComponent>(figure);
    PlayerCtrlInpSystem inp;
    lay_player_catalog(registry);
    const float dt = 1.0f / 30.0f;
    const float share = 1.0f - math::exp(-player_row(registry, "movement_gears", "turn_rate") * dt);

    // RED when: the heading of a walk to the side stays on the camera (B0943). The stick to the right walks the
    // figure along +x (PlayerCtrlMovSystem STEP 4), whose course is -PI/2; a forward gait drawn crabbing sideways.
    heading.yaw = 0.0f;
    camera.cam_yaw = 0.0f;
    input.inp_str = 1.0f;
    inp.tick(registry, dt);
    CHECK(heading.yaw == doctest::Approx(math::TWO_PI - share * math::HALF_PI).epsilon(1e-4));
    CHECK(registry.all_of<PlayerDrtyTag>(figure));
    for (int tick = 0; tick < 120; ++tick) {
        inp.tick(registry, dt);
    }
    CHECK(heading.yaw == doctest::Approx(1.5f * math::PI).epsilon(1e-4));

    // RED when: the step hangs on the count of the ticks. Two half ticks turn as far as one whole tick.
    heading.yaw = 0.0f;
    inp.tick(registry, dt);
    const float whole = heading.yaw;
    heading.yaw = 0.0f;
    inp.tick(registry, 0.5f * dt);
    inp.tick(registry, 0.5f * dt);
    CHECK(heading.yaw == doctest::Approx(whole).epsilon(1e-4));

    // RED when: the turn goes the long way round. From 6.0 to a camera course of 0.2 the short way crosses 2*PI.
    heading.yaw = 6.0f;
    camera.cam_yaw = 0.2f;
    input.inp_str = 0.0f;
    input.inp_fwd = 1.0f;
    inp.tick(registry, dt);
    const float arc = 0.2f + math::TWO_PI - 6.0f;
    const float turned = 6.0f + share * arc;
    CHECK(heading.yaw == doctest::Approx(turned < math::TWO_PI ? turned : turned - math::TWO_PI).epsilon(1e-4));

    // RED when: a standing figure is turned. Without a stick the heading belongs to the turn on the spot.
    registry.remove<PlayerDrtyTag>(figure);
    input.inp_fwd = 0.0f;
    const float held = heading.yaw;
    inp.tick(registry, dt);
    CHECK(heading.yaw == doctest::Approx(held));
    CHECK_FALSE(registry.all_of<PlayerDrtyTag>(figure));
}

TEST_CASE("session start is a pulse: up for one pass, down in the next, never announced twice") {
    using namespace entt::literals;
    ase::ecs::Registry registry;
    auto entity = do_spawn_request(registry, "sess_test", 0.0f, 0.0f);
    REQUIRE(entity != ase::ecs::NullEntity);
    const uint32_t owner = static_cast<uint32_t>(entity);
    PlayerHubSessStrtSystem sess;

    sess.tick(registry, 0.0f);
    CHECK(hub::get(registry, owner, "PLAYER_SESSION_START"_hs) == doctest::Approx(1.0f));
    CHECK(registry.all_of<PlayerSessStrtTag>(entity));
    CHECK_FALSE(registry.all_of<PlayerSessDoneTag>(entity));

    // RED when: the flag is held — the Replica would re-fire CoordinationDetector every heartbeat.
    sess.tick(registry, 0.0f);
    CHECK(hub::get(registry, owner, "PLAYER_SESSION_START"_hs) == doctest::Approx(0.0f));
    CHECK(registry.all_of<PlayerSessDoneTag>(entity));

    // RED when: a finished player is announced again.
    sess.tick(registry, 0.0f);
    CHECK(hub::get(registry, owner, "PLAYER_SESSION_START"_hs) == doctest::Approx(0.0f));
}

TEST_CASE("the gait follows the horizontal speed: one tag per figure, moved when the band changes") {
    ase::ecs::Registry registry;
    auto entity = registry.create();
    registry.emplace<PlayerStaIdntComponent>(entity);
    auto& vel = registry.emplace<PlayerStaVelComponent>(entity);
    PlayerStaGaitSystem gait;
    lay_player_catalog(registry);
    // The two bounds of the bands, from the rows the gait system reads: the stand bound is movement_gears.min_speed,
    // the walk bound lies at the share gait_scale.gear_midpoint between the walking and the running gear.
    const float stand_max = player_row(registry, "movement_gears", "min_speed");
    const float walk_gear = player_row(registry, "movement_gears", "walk_mps");
    const float walk_max =
        walk_gear + player_row(registry, "gait_scale", "gear_midpoint") *
                        (player_row(registry, "movement_gears", "run_mps") - walk_gear);

    // RED when: a resting figure gets no gait tag, or two.
    vel.vx = 0.0f;
    vel.vz = 0.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitStndTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitWalkTag, PlayerGaitRunTag>(entity));

    // the walking gear lies in the walking band (PLAN_ASE_VIVARIUM_LANDSCAPE step 3: walk 1.4, run 3.5 m/s, walk bound
    // midway at 2.45 m/s; the old 3 m/s of the 4 / 8 m/s gears is a run now).
    vel.vx = player_row(registry, "movement_gears", "walk_mps");
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitWalkTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitStndTag, PlayerGaitRunTag>(entity));

    // RED when: the vertical speed counts - a fall at walk pace stays a walk.
    vel.vy = -20.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitWalkTag>(entity));

    // |(5, 5)| = 7.07 m/s lies above the walk bound (midway between the gears).
    vel.vx = 5.0f;
    vel.vz = 5.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitRunTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitStndTag, PlayerGaitWalkTag>(entity));

    // RED when: a bound belongs to two bands - the figure would flip tags tick after tick.
    vel.vx = walk_max;
    vel.vz = 0.0f;
    gait.tick(registry, 0.0f);
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitWalkTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitStndTag, PlayerGaitRunTag>(entity));

    vel.vx = stand_max;
    gait.tick(registry, 0.0f);
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitWalkTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitStndTag, PlayerGaitRunTag>(entity));

    // Back to rest: the walk tag goes, the stand tag comes.
    vel.vx = 0.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerGaitStndTag>(entity));
    CHECK_FALSE(registry.any_of<PlayerGaitWalkTag, PlayerGaitRunTag>(entity));
}

TEST_CASE("the place between the gears follows the speed, so the clips of the host follow the engine gears (P0773)") {
    ase::ecs::Registry registry;
    auto entity = registry.create();
    registry.emplace<PlayerStaIdntComponent>(entity);
    auto& vel = registry.emplace<PlayerStaVelComponent>(entity);
    PlayerStaGaitSystem gait;
    lay_player_catalog(registry);
    const float walk = player_row(registry, "movement_gears", "walk_mps");
    const float run = player_row(registry, "movement_gears", "run_mps");
    const float point_stand = player_row(registry, "gait_scale", "stand");
    const float point_walk = player_row(registry, "gait_scale", "walk");
    const float point_run = player_row(registry, "gait_scale", "run");
    const float stand_max = player_row(registry, "movement_gears", "min_speed");
    const float walk_max = walk + player_row(registry, "gait_scale", "gear_midpoint") * (run - walk);

    // RED-WHEN: PlayerStaGaitSystem lays no PlayerStaGaitComponent, or lays the point of the gait tag instead of
    // the place of the speed - half the walking gear would then show the full walking stride (pos 1, not 0.5).
    vel.vx = 0.5f * walk;
    gait.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerStaGaitComponent>(entity));
    CHECK(registry.get<PlayerStaGaitComponent>(entity).pos == doctest::Approx(0.5f * point_walk));

    // The walking gear is the walk point, whatever the axis split of the speed.
    vel.vx = 0.6f * walk;
    vel.vz = 0.8f * walk;
    gait.tick(registry, 0.0f);
    CHECK(registry.get<PlayerStaGaitComponent>(entity).pos == doctest::Approx(point_walk));

    // RED-WHEN: the place jumps with the tag at the walk bound - just below and just above it lie side by side.
    vel.vx = walk_max;
    vel.vz = 0.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.get<PlayerStaGaitComponent>(entity).pos ==
          doctest::Approx(0.5f * (point_walk + point_run)));

    // The running gear is the run point; the vertical speed never counts.
    vel.vx = run;
    vel.vy = -20.0f;
    gait.tick(registry, 0.0f);
    CHECK(registry.get<PlayerStaGaitComponent>(entity).pos == doctest::Approx(point_run));

    // RED-WHEN: a rest of speed below the standing band, the speed a braked body keeps, places it off the stand point.
    vel.vx = 0.5f * stand_max;
    gait.tick(registry, 0.0f);
    CHECK(registry.get<PlayerStaGaitComponent>(entity).pos == doctest::Approx(point_stand));
}

TEST_CASE("the motion row states course, horizontal velocity and exactly one gait mark of a figure") {
    using namespace entt::literals;
    ase::ecs::Registry registry;
    lay_player_catalog(registry);
    auto figure = registry.create();
    registry.emplace<PlayerSpndTag>(figure);
    registry.emplace<PlayerStaIdntComponent>(figure);
    auto& yaw = registry.emplace<PlayerStaYawComponent>(figure);
    auto& vel = registry.emplace<PlayerStaVelComponent>(figure);
    const uint32_t owner = static_cast<uint32_t>(figure);
    PlayerStaGaitSystem gait;
    PlayerHubMotnSystem motion;

    // A figure that stands: the row exists, the fields carry the state, the stand mark is up.
    yaw.yaw = 1.25f;
    gait.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK(hub::row_has(registry, figure, "HUB_PLR_MOTN"_hs));
    CHECK(hub::get_f64(registry, owner, "HUB_PLR_MOTN_YAW"_hs, -1.0) == doctest::Approx(1.25));
    CHECK(hub::row_has(registry, figure, "HUB_PLR_GAIT_STND"_hs));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_GAIT_WALK"_hs));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_GAIT_RUN"_hs));

    // RED when: the axes are not exchanged - the star's horizontal pair is (vx, vz), vy is height.
    // |(1.0, 0.75)| = 1.25 m/s walks under the landscape walk bound 2.45 m/s (PLAN_ASE_VIVARIUM_LANDSCAPE step 3).
    vel.vx = 1.0f;
    vel.vy = -9.0f;
    vel.vz = 0.75f;
    gait.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK(hub::get_f64(registry, owner, "HUB_PLR_MOTN_VEL_X"_hs, 0.0) == doctest::Approx(1.0));
    CHECK(hub::get_f64(registry, owner, "HUB_PLR_MOTN_VEL_Y"_hs, 0.0) == doctest::Approx(0.75));

    // RED when: the previous gait mark stays - the host would see two gaits on one figure.
    CHECK(hub::row_has(registry, figure, "HUB_PLR_GAIT_WALK"_hs));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_GAIT_STND"_hs));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_GAIT_RUN"_hs));

    vel.vx = 5.0f;
    vel.vz = 5.0f;
    gait.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK(hub::row_has(registry, figure, "HUB_PLR_GAIT_RUN"_hs));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_GAIT_WALK"_hs));

    // RED when: the speed the whole stick asks for stays off the row - the stick of the AI (AvatarWalkClcSystem)
    // could not tell how fast it sends its figure, and would send it past the bank it walks to.
    registry.emplace<PlayerStaVelWishComponent>(figure).pace = 4.0f;
    motion.tick(registry, 0.0f);
    CHECK(hub::get_f64(registry, owner, "HUB_PLR_MOTN_PACE"_hs, -1.0) == doctest::Approx(4.0));

    // RED-WHEN: the place between the gears stays off the row - the host mixes its clips by the mark alone and
    // shows the running stride at the run bound, whatever the speed (P0773).
    CHECK(hub::get_f64(registry, owner, "HUB_PLR_MOTN_GAIT"_hs, -1.0) ==
          doctest::Approx(static_cast<double>(registry.get<PlayerStaGaitComponent>(figure).pos)));

    // RED when: an entity without PlayerSpndTag reaches the star - it is no figure of the roster.
    auto stranger = registry.create();
    registry.emplace<PlayerStaYawComponent>(stranger);
    registry.emplace<PlayerStaVelComponent>(stranger);
    motion.tick(registry, 0.0f);
    CHECK_FALSE(hub::row_has(registry, stranger, "HUB_PLR_MOTN"_hs));
}

TEST_CASE("a bound figure reads the anchor on its plate and the raster edges on itself, and no answer is no area") {
    // usecase:101612 - keep figure in loaded area. The anchor stands on the plate of the binding (SPT_POS_X,
    // SPT_POS_Y, SPT_POS_Z of ase-spatial; B0447: several plates in one 32 m chunk never mix), the edges of the
    // walk stand on the figure as the answer ase-gis gives ase-physics (row HUB_GIS_GRND, CAUSA_ASE_GIS B0541).
    using namespace entt::literals;
    ase::ecs::Registry registry;
    auto figure = registry.create();
    registry.emplace<PlayerSpndTag>(figure);
    auto& wrld = registry.emplace<PlayerStaWrldComponent>(figure);
    wrld.x = -3.0f;
    wrld.y = 6.0f;
    wrld.z = 1.5f;
    const uint32_t figure_id = static_cast<uint32_t>(figure);
    auto plate = registry.create();
    const uint32_t plate_id = static_cast<uint32_t>(plate);
    PlayerAreaSynSystem area_sync;

    // RED when: a figure that nobody bound to a plate walks bounded.
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));

    // The binding as ase-pl-avatar files it from the host port avatar.area.v1: the plate field first,
    // the kind last.
    hub::set_u32(registry, figure_id, "HUB_PLR_AREA_PLATE"_hs, plate_id);
    hub::row_tag(registry, figure, "HUB_PLR_AREA"_hs);
    area_sync.tick(registry, 0.0f);

    // RED when: a plate whose anchor ase-spatial has not filed yet passes as an area.
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(figure));

    // The anchor as SpatialIdxRegSystem files it on the plate itself: z is the height axis, y the north.
    hub::set(registry, plate_id, "SPT_POS_Z"_hs, 1.5f);
    hub::set(registry, plate_id, "SPT_POS_X"_hs, -4.0f);
    hub::set(registry, plate_id, "SPT_POS_Y"_hs, 7.0f);
    area_sync.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerInpAreaComponent>(figure));
    const auto& bound = registry.get<PlayerInpAreaComponent>(figure);
    CHECK(bound.level == doctest::Approx(1.5f));
    CHECK(bound.x == doctest::Approx(-4.0f));
    CHECK(bound.z == doctest::Approx(7.0f));
    CHECK(bound.plate == plate_id);

    // RED when: an anchor without a raster answer bounds the walk - the bound is the raster, never the anchor.
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));

    // The answer of ase-gis on the figure: the chunk borders of the loaded raster around it.
    hub::row_adopt(registry, figure, "HUB_GIS_GRND"_hs);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_WEST"_hs, -32.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_EAST"_hs, 32.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_SOUTH"_hs, 0.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_NORTH"_hs, 64.0f);
    area_sync.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerInpGrndComponent>(figure));
    const auto& edges = registry.get<PlayerInpGrndComponent>(figure);
    CHECK(edges.west == doctest::Approx(-32.0f));
    CHECK(edges.east == doctest::Approx(32.0f));
    CHECK(edges.south == doctest::Approx(0.0f));
    CHECK(edges.north == doctest::Approx(64.0f));

    // RED when: the edges keep last pass's values after ase-gis withdrew its answer.
    hub::row_withdraw(registry, figure, "HUB_GIS_GRND"_hs);
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));
    CHECK(registry.all_of<PlayerInpAreaComponent>(figure));

    // RED when: an answer missing a field passes as a bound. A row field is taken away with remove_field;
    // hub::remove takes a value of the star and leaves the field of the answer row standing.
    hub::row_adopt(registry, figure, "HUB_GIS_GRND"_hs);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_WEST"_hs, -32.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_EAST"_hs, 32.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_SOUTH"_hs, 0.0f);
    hub::set_f32(registry, figure_id, "HUB_GIS_GRND_NORTH"_hs, 64.0f);
    area_sync.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerInpGrndComponent>(figure));
    REQUIRE(hub::remove_field(registry, figure_id, "HUB_GIS_GRND_WEST"_hs));
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));

    // RED when: the anchor of an earlier plate stays after the binding moved to a plate without an anchor.
    auto next_plate = registry.create();
    hub::set_u32(registry, figure_id, "HUB_PLR_AREA_PLATE"_hs, static_cast<uint32_t>(next_plate));
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(figure));
    hub::set_u32(registry, figure_id, "HUB_PLR_AREA_PLATE"_hs, plate_id);
    area_sync.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerInpAreaComponent>(figure));

    // RED when: an entity without PlayerSpndTag gets an area - it is no figure of the roster.
    auto stranger = registry.create();
    registry.emplace<PlayerStaWrldComponent>(stranger);
    hub::set_u32(registry, static_cast<uint32_t>(stranger), "HUB_PLR_AREA_PLATE"_hs, plate_id);
    hub::row_tag(registry, stranger, "HUB_PLR_AREA"_hs);
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(stranger));

    // RED when: anchor or edges outlive the binding.
    hub::row_untag(registry, figure, "HUB_PLR_AREA"_hs);
    area_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));
    CHECK(registry.valid(figure));
}

TEST_CASE("the rim sets a figure back inside the chunk borders of its loaded raster and takes only the outward velocity") {
    // usecase:101612 - keep figure in loaded area. The bound is the rim of the loaded chunks, never a circle
    // around the body (CAUSA_ASE_GIS B0541): each axis is held on its own between two chunk borders.
    ase::ecs::Registry registry;
    lay_chunk_edge(registry);
    lay_player_catalog(registry);
    const float edge = player_row(registry, "area_and_water", "area_edge_m");  // the margin the rim keeps
    auto figure = registry.create();
    auto& grnd = registry.emplace<PlayerInpGrndComponent>(figure);
    auto& pos = registry.emplace<PlayerStaPosComponent>(figure);
    auto& vel = registry.emplace<PlayerStaVelComponent>(figure);
    auto& wish = registry.emplace<PlayerStaVelWishComponent>(figure);
    registry.emplace<PlayerStaPhysComponent>(figure);
    grnd.west = 0.0f;
    grnd.east = TEST_CHUNK_EDGE_M;
    grnd.south = 0.0f;
    grnd.north = TEST_CHUNK_EDGE_M;
    PlayerSimBndySystem rim;

    // Inside the borders the figure walks free: place, velocity and wish stay as they are.
    pos.chunk_x = 0;
    pos.local_x = 6.0f;
    pos.chunk_z = 0;
    pos.local_z = 5.0f;
    vel.vx = 3.0f;
    vel.vz = 1.0f;
    wish.vx = 3.0f;
    wish.vz = 1.0f;
    rim.tick(registry, 0.0f);
    CHECK(pos.local_x == doctest::Approx(6.0f));
    CHECK(vel.vx == doctest::Approx(3.0f));
    CHECK(wish.vx == doctest::Approx(3.0f));

    // World place (40, 5) lies beyond the east border: set back onto it, less the margin, carried back into the
    // chunk that holds it. RED when the chunk address keeps the old cell or the local metres leave [0, edge).
    pos.chunk_x = 1;
    pos.local_x = 8.0f;
    rim.tick(registry, 0.0f);
    CHECK(pos.chunk_x == 0);
    CHECK(pos.local_x == doctest::Approx(TEST_CHUNK_EDGE_M - edge));
    CHECK(pos.chunk_z == 0);
    CHECK(pos.local_z == doctest::Approx(5.0f));
    // RED when: the whole velocity goes - the figure would stick to the rim instead of sliding along it.
    CHECK(vel.vx == doctest::Approx(0.0f));
    CHECK(vel.vz == doctest::Approx(1.0f));
    // RED when: the outward wish stays - the body would press on against the glass of ase-physics (B0821).
    CHECK(wish.vx == doctest::Approx(0.0f));
    CHECK(wish.vz == doctest::Approx(1.0f));
    // RED when: the set-back asks for a new placement - the body would lose its floor in every frame (B0821).
    CHECK_FALSE(registry.all_of<PlayerWalkRplcTag>(figure));

    // RED when: an inward velocity or wish is taken - the figure could not walk back into its area.
    pos.chunk_x = 1;
    pos.local_x = 8.0f;
    vel.vx = -2.0f;
    wish.vx = -2.0f;
    rim.tick(registry, 0.0f);
    CHECK(vel.vx == doctest::Approx(-2.0f));
    CHECK(wish.vx == doctest::Approx(-2.0f));

    // A raster loaded west of zero: the bounded place lies in chunk -1. RED when the cell is truncated
    // towards zero instead of floored.
    grnd.west = -TEST_CHUNK_EDGE_M;
    grnd.east = 0.0f;
    pos.chunk_x = -2;
    pos.local_x = 10.0f;
    pos.chunk_z = 0;
    pos.local_z = 5.0f;
    rim.tick(registry, 0.0f);
    CHECK(pos.chunk_x == -1);
    CHECK(pos.local_x == doctest::Approx(edge));
    CHECK(pos.local_x >= 0.0f);
    CHECK(pos.local_x < TEST_CHUNK_EDGE_M);
    CHECK(pos.local_z == doctest::Approx(5.0f));

    // RED when: a figure without raster edges is bounded - the bound is a value of the raster, never of the module.
    auto free_walker = registry.create();
    auto& free_pos = registry.emplace<PlayerStaPosComponent>(free_walker);
    registry.emplace<PlayerStaVelComponent>(free_walker);
    free_pos.chunk_x = 9;
    free_pos.local_x = 1.0f;
    rim.tick(registry, 0.0f);
    CHECK(free_pos.chunk_x == 9);
    CHECK(free_pos.local_x == doctest::Approx(1.0f));
}

TEST_CASE("the rim box stands where the glass of ase-physics holds a capsule wider than the edge margin") {
    // usecase:101612 - keep figure in loaded area. PhysicsWalkBndySystem holds the centre of the capsule one radius
    // inside the edge; with a radius above the catalog margin area_edge_m the box must move in by the radius, or it
    // never trips and the figure reports the speed of a run the held body does not make (register B0915).
    ase::ecs::Registry registry;
    lay_chunk_edge(registry);
    lay_player_catalog(registry);
    const float edge = player_row(registry, "area_and_water", "area_edge_m");  // the margin the rim keeps
    auto figure = registry.create();
    auto& grnd = registry.emplace<PlayerInpGrndComponent>(figure);
    auto& pos = registry.emplace<PlayerStaPosComponent>(figure);
    auto& vel = registry.emplace<PlayerStaVelComponent>(figure);
    auto& wish = registry.emplace<PlayerStaVelWishComponent>(figure);
    registry.emplace<PlayerStaPhysComponent>(figure);
    const float radius = edge + 0.136f;  // the shoulder radius of the vivarium rig, wider than the margin
    grnd.west = 0.0f;
    grnd.east = TEST_CHUNK_EDGE_M;
    grnd.south = 0.0f;
    grnd.north = TEST_CHUNK_EDGE_M;
    grnd.radius = radius;
    PlayerSimBndySystem rim;

    // The glass holds the body at north minus the radius; this frame's run moved the place a step beyond it.
    // RED when the box keeps the margin: the place lies inside that box, nothing is set back, the speed stays.
    pos.chunk_x = 0;
    pos.local_x = 5.0f;
    pos.chunk_z = 0;
    pos.local_z = TEST_CHUNK_EDGE_M - radius + 0.13f;
    vel.vx = 0.0f;
    vel.vz = 7.9f;
    wish.vx = 0.0f;
    wish.vz = 7.9f;
    rim.tick(registry, 0.0f);
    CHECK(pos.local_z == doctest::Approx(TEST_CHUNK_EDGE_M - radius));
    CHECK(vel.vz == doctest::Approx(0.0f));
    CHECK(wish.vz == doctest::Approx(0.0f));
    CHECK(registry.all_of<PlayerAreaBndyTag>(figure));

    // RED when: a radius under the margin narrows the box - the edge margin stays the least distance from the rim.
    grnd.radius = edge * 0.5f;
    pos.chunk_z = 1;
    pos.local_z = 1.0f;
    vel.vz = 2.0f;
    rim.tick(registry, 0.0f);
    CHECK(pos.chunk_z == 0);
    CHECK(pos.local_z == doctest::Approx(TEST_CHUNK_EDGE_M - edge));
}

TEST_CASE("the rim state stands on the figure while it is set back and reaches the star as HUB_PLR_MOTN_BNDY") {
    using namespace entt::literals;
    ase::ecs::Registry registry;
    lay_chunk_edge(registry);
    auto figure = registry.create();
    registry.emplace<PlayerSpndTag>(figure);
    registry.emplace<PlayerStaYawComponent>(figure);
    registry.emplace<PlayerInpAreaComponent>(figure);
    auto& grnd = registry.emplace<PlayerInpGrndComponent>(figure);
    auto& pos = registry.emplace<PlayerStaPosComponent>(figure);
    registry.emplace<PlayerStaVelComponent>(figure);
    registry.emplace<PlayerStaPhysComponent>(figure);
    grnd.west = 0.0f;
    grnd.east = TEST_CHUNK_EDGE_M;
    grnd.south = 0.0f;
    grnd.north = TEST_CHUNK_EDGE_M;
    PlayerSimBndySystem rim;
    PlayerHubMotnSystem motion;

    // Inside the borders: no rim state, no mark.
    pos.chunk_x = 0;
    pos.local_x = 6.0f;
    pos.local_z = 5.0f;
    rim.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerAreaBndyTag>(figure));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_MOTN_BNDY"_hs));

    // RED when: the figure is set back without a rim state - the host could never write RAND DES AREALS.
    pos.chunk_x = 1;
    pos.local_x = 8.0f;
    rim.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerAreaBndyTag>(figure));
    CHECK(hub::row_has(registry, figure, "HUB_PLR_MOTN_BNDY"_hs));

    // RED when: the mark stays after the figure walked back inside - the line would stand for good.
    pos.chunk_x = 0;
    pos.local_x = 6.0f;
    rim.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerAreaBndyTag>(figure));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_MOTN_BNDY"_hs));

    // RED when: a figure that loses its area keeps the rim state of an earlier frame. PlayerAreaSynSystem takes
    // all off together: the figure was never bound to a plate (no row HUB_PLR_AREA).
    pos.chunk_x = 1;
    pos.local_x = 8.0f;
    rim.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerAreaBndyTag>(figure));
    PlayerAreaSynSystem area_sync;
    area_sync.tick(registry, 0.0f);
    motion.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpAreaComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerInpGrndComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerAreaBndyTag>(figure));
    CHECK_FALSE(hub::row_has(registry, figure, "HUB_PLR_MOTN_BNDY"_hs));
}

TEST_CASE("the area bounds the place only: height, fall and ground contact stay as ase-physics left them") {
    // The floor of the area is the plane ase-physics stands the walking body on (PhysicsGrndCalcSystem,
    // PhysicsCntcSystem, tested in modules/ase-physics/tests/test_physics_ground.cpp); the rim of the area only
    // bounds the horizontal place. RED when the rim lifts a figure onto the level, stops its fall or sets its
    // ground contact - a second floor that disagrees with the one the host draws.
    ase::ecs::Registry registry;
    lay_chunk_edge(registry);
    auto figure = registry.create();
    auto& area = registry.emplace<PlayerInpAreaComponent>(figure);
    auto& grnd = registry.emplace<PlayerInpGrndComponent>(figure);
    auto& pos = registry.emplace<PlayerStaPosComponent>(figure);
    auto& vel = registry.emplace<PlayerStaVelComponent>(figure);
    auto& physics = registry.emplace<PlayerStaPhysComponent>(figure);
    area.level = 12.0f;
    area.x = 5.0f;
    area.z = 5.0f;
    grnd.west = 0.0f;
    grnd.east = TEST_CHUNK_EDGE_M;
    grnd.south = 0.0f;
    grnd.north = TEST_CHUNK_EDGE_M;
    pos.local_x = 5.0f;
    pos.local_z = 5.0f;
    PlayerSimBndySystem rim;

    // Below the level, falling: the rim leaves the height and the fall to the physics.
    pos.y = 11.0f;
    vel.vy = -4.0f;
    physics.on_ground = false;
    rim.tick(registry, 0.0f);
    CHECK(pos.y == doctest::Approx(11.0f));
    CHECK(vel.vy == doctest::Approx(-4.0f));
    CHECK_FALSE(physics.on_ground);

    // Rising from below: the rise stays.
    pos.y = 11.5f;
    vel.vy = 3.0f;
    rim.tick(registry, 0.0f);
    CHECK(pos.y == doctest::Approx(11.5f));
    CHECK(vel.vy == doctest::Approx(3.0f));

    // Standing above the level with ground contact: the contact stays.
    pos.y = 14.0f;
    vel.vy = 0.0f;
    physics.on_ground = true;
    rim.tick(registry, 0.0f);
    CHECK(pos.y == doctest::Approx(14.0f));
    CHECK(vel.vy == doctest::Approx(0.0f));
    CHECK(physics.on_ground);

    // Inside the borders the horizontal place stays too.
    CHECK(pos.local_x == doctest::Approx(5.0f));
    CHECK(pos.local_z == doctest::Approx(5.0f));
}

TEST_CASE("a turn row of the host becomes one turn input per row and is released whatever its outcome") {
    using namespace entt::literals;
    ecs::Registry registry;
    PlayerHubTurnSystem hub_turn;

    const ecs::Entity figure = registry.create();
    registry.emplace<PlayerStaYawComponent>(figure);
    const uint32_t figure_id = static_cast<uint32_t>(figure);

    auto file_turn = [&registry](uint32_t named, float yaw) {
        const ecs::Entity row = hub::row_create(registry, "HUB_PLR_TURN_REQ"_hs);
        hub::set_u32(registry, static_cast<uint32_t>(row), "HUB_PLR_TURN_FIGURE"_hs, named);
        hub::set_f32(registry, static_cast<uint32_t>(row), "HUB_PLR_TURN_YAW"_hs, yaw);
        hub::row_tag(registry, row, "HUB_PLR_TURN"_hs);
    };
    auto inputs_of = [&registry](ecs::Entity named, float& sum) {
        uint32_t count = 0u;
        sum = 0.0f;
        for (auto [request, input] : registry.view<PlayerInpTurnComponent>().each()) {
            (void)request;
            if (input.figure == named) {
                ++count;
                sum += input.yaw;
            }
        }
        return count;
    };
    auto clear_inputs = [&registry]() {
        auto view = registry.view<PlayerInpTurnComponent>();
        registry.destroy(view.begin(), view.end());
    };

    // Two rows: two inputs, both rows released, nothing laid on the figure itself.
    file_turn(figure_id, 0.5f);
    file_turn(figure_id, -0.25f);
    REQUIRE(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 2u);
    hub_turn.tick(registry, 0.0f);
    float sum = 0.0f;
    CHECK(inputs_of(figure, sum) == 2u);
    CHECK(sum == doctest::Approx(0.25f));
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);
    CHECK_FALSE(registry.all_of<PlayerInpTurnComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));
    clear_inputs();

    // A row without its yaw turns nothing and is released.
    const ecs::Entity bare = hub::row_create(registry, "HUB_PLR_TURN_REQ"_hs);
    hub::set_u32(registry, static_cast<uint32_t>(bare), "HUB_PLR_TURN_FIGURE"_hs, figure_id);
    hub::row_tag(registry, bare, "HUB_PLR_TURN"_hs);
    hub_turn.tick(registry, 0.0f);
    CHECK(inputs_of(figure, sum) == 0u);
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);

    // A NaN yaw turns nothing and is released.
    file_turn(figure_id, std::nanf(""));
    hub_turn.tick(registry, 0.0f);
    CHECK(inputs_of(figure, sum) == 0u);
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);

    // A figure that is gone turns nothing and its row is released.
    const ecs::Entity gone = registry.create();
    const uint32_t gone_id = static_cast<uint32_t>(gone);
    registry.destroy(gone);
    file_turn(gone_id, 0.5f);
    hub_turn.tick(registry, 0.0f);
    CHECK(registry.view<PlayerInpTurnComponent>().size() == 0u);
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);
}

TEST_CASE("a standing figure turns out its open course at the turn speed and wraps the heading") {
    ecs::Registry registry;
    PlayerCtrlTurnSystem turn;
    lay_player_catalog(registry);
    // One tick turns at most half a radian.
    const float dt = 0.5f / player_row(registry, "movement_gears", "turn_rate");

    const ecs::Entity figure = registry.create();
    auto& heading = registry.emplace<PlayerStaYawComponent>(figure);
    heading.yaw = 1.0f;

    auto file_input = [&registry, figure](float yaw) {
        const ecs::Entity request = registry.create();
        auto& input = registry.emplace<PlayerInpTurnComponent>(request);
        input.figure = figure;
        input.yaw = yaw;
    };

    // A turn inside one tick: turned at once, the request gone, the figure marked dirty.
    file_input(0.25f);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(1.25f));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));
    CHECK(registry.all_of<PlayerDrtyTag>(figure));
    CHECK(registry.view<PlayerInpTurnComponent>().size() == 0u);

    // A turn beyond one tick: half a radian now, the rest stays open for the next tick.
    registry.remove<PlayerDrtyTag>(figure);
    file_input(1.0f);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(1.75f));
    REQUIRE(registry.all_of<PlayerReqTurnComponent>(figure));
    CHECK(registry.get<PlayerReqTurnComponent>(figure).open_yaw == doctest::Approx(0.5f));
    CHECK(registry.all_of<PlayerDrtyTag>(figure));
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(2.25f));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));

    // Two inputs in one tick add up onto one course.
    file_input(0.125f);
    file_input(0.25f);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(2.625f));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));

    // Across the full circle upward: the heading wraps back into [0, 2π).
    registry.get<PlayerStaYawComponent>(figure).yaw = math::TWO_PI - 0.125f;
    file_input(0.25f);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(0.125f));

    // Across zero downward: the heading wraps below the full circle.
    file_input(-0.25f);
    turn.tick(registry, dt);
    const float wrapped = registry.get<PlayerStaYawComponent>(figure).yaw;
    CHECK(wrapped == doctest::Approx(math::TWO_PI - 0.125f));
    CHECK(wrapped < math::TWO_PI);
    CHECK(wrapped >= 0.0f);
}

TEST_CASE("a walking figure keeps the heading of the camera and drops its open course") {
    ecs::Registry registry;
    PlayerCtrlTurnSystem turn;
    lay_player_catalog(registry);
    const float dt = 0.5f / player_row(registry, "movement_gears", "turn_rate");

    const ecs::Entity figure = registry.create();
    registry.emplace<PlayerStaYawComponent>(figure).yaw = 1.0f;
    registry.emplace<PlayerInpExtComponent>(figure).inp_fwd = 1.0f;

    const ecs::Entity request = registry.create();
    auto& input = registry.emplace<PlayerInpTurnComponent>(request);
    input.figure = figure;
    input.yaw = 0.25f;

    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(1.0f));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));
    CHECK_FALSE(registry.valid(request));

    // A figure without a heading takes no course, and an input for a figure that is gone goes too.
    const ecs::Entity headless = registry.create();
    const ecs::Entity to_headless = registry.create();
    auto& headless_input = registry.emplace<PlayerInpTurnComponent>(to_headless);
    headless_input.figure = headless;
    headless_input.yaw = 0.25f;
    const ecs::Entity gone = registry.create();
    registry.destroy(gone);
    const ecs::Entity to_gone = registry.create();
    auto& gone_input = registry.emplace<PlayerInpTurnComponent>(to_gone);
    gone_input.figure = gone;
    gone_input.yaw = 0.25f;

    turn.tick(registry, dt);
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(headless));
    CHECK(registry.view<PlayerInpTurnComponent>().size() == 0u);
}

TEST_CASE("fig.turn end to end: a turn row of the host turns the figure through both systems") {
    using namespace entt::literals;
    ecs::Registry registry;
    PlayerHubTurnSystem hub_turn;
    PlayerCtrlTurnSystem turn;
    lay_player_catalog(registry);
    const float dt = 0.5f / player_row(registry, "movement_gears", "turn_rate");

    const ecs::Entity figure = registry.create();
    registry.emplace<PlayerStaYawComponent>(figure).yaw = 0.5f;

    const ecs::Entity row = hub::row_create(registry, "HUB_PLR_TURN_REQ"_hs);
    hub::set_u32(registry, static_cast<uint32_t>(row), "HUB_PLR_TURN_FIGURE"_hs, static_cast<uint32_t>(figure));
    hub::set_f32(registry, static_cast<uint32_t>(row), "HUB_PLR_TURN_YAW"_hs, 0.75f);
    hub::row_tag(registry, row, "HUB_PLR_TURN"_hs);

    // Reception lays the row out, Dynamics turns the first half radian of it.
    hub_turn.tick(registry, dt);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(1.0f));
    CHECK(registry.all_of<PlayerDrtyTag>(figure));
    CHECK(registry.all_of<PlayerReqTurnComponent>(figure));
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);

    // The next pass turns the rest; no row is left and no course is open.
    hub_turn.tick(registry, dt);
    turn.tick(registry, dt);
    CHECK(registry.get<PlayerStaYawComponent>(figure).yaw == doctest::Approx(1.25f));
    CHECK_FALSE(registry.all_of<PlayerReqTurnComponent>(figure));
    CHECK(hub::row_count(registry, "HUB_PLR_TURN_REQ"_hs) == 0u);
}

TEST_CASE("usecase:101588 water under the figure: the measured cell depth lays the water tag, its loss takes it") {
    using namespace entt::literals;
    ecs::Registry registry;
    PlayerHubWatrSyncSystem water_sync;
    PlayerStaStsSystem status;
    lay_player_catalog(registry);
    const float dry = player_row(registry, "area_and_water", "water_dry");  // the depth at which a cell is dry

    const ecs::Entity figure = registry.create();
    registry.emplace<PlayerSpndTag>(figure);
    registry.emplace<PlayerStaIdntComponent>(figure);
    const uint32_t figure_id = static_cast<uint32_t>(figure);

    // RED when: a figure whose cell ase-gis has not mapped yet stands in water.
    water_sync.tick(registry, 0.0f);
    status.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpWatrComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerStndWatrTag>(figure));

    // GisQryHydHubWrtSystem writes the depth of the chunk cell under the figure.
    hub::set(registry, figure_id, "GIS_HYD_CELL_DEPTH"_hs, 0.8f);
    water_sync.tick(registry, 0.0f);
    status.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerInpWatrComponent>(figure));
    CHECK(registry.get<PlayerInpWatrComponent>(figure).depth_m == doctest::Approx(0.8f));
    CHECK(registry.all_of<PlayerStndWatrTag>(figure));

    // RED when: the depth is read once and frozen - the next measurement must reach the figure.
    hub::set(registry, figure_id, "GIS_HYD_CELL_DEPTH"_hs, dry);
    water_sync.tick(registry, 0.0f);
    status.tick(registry, 0.0f);
    CHECK(registry.get<PlayerInpWatrComponent>(figure).depth_m == doctest::Approx(dry));
    CHECK_FALSE(registry.all_of<PlayerStndWatrTag>(figure));

    // RED when: a figure keeps the water of a measurement that no longer stands.
    hub::set(registry, figure_id, "GIS_HYD_CELL_DEPTH"_hs, 1.2f);
    water_sync.tick(registry, 0.0f);
    status.tick(registry, 0.0f);
    CHECK(registry.all_of<PlayerStndWatrTag>(figure));
    hub::remove(registry, figure_id, "GIS_HYD_CELL_DEPTH"_hs);
    water_sync.tick(registry, 0.0f);
    status.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpWatrComponent>(figure));
    CHECK_FALSE(registry.all_of<PlayerStndWatrTag>(figure));

    // RED when: a negative depth passes the range check and lays a component.
    hub::set(registry, figure_id, "GIS_HYD_CELL_DEPTH"_hs, -1.0f);
    water_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpWatrComponent>(figure));

    // RED when: an entity outside the roster (no PlayerSpndTag) gets a depth.
    const ecs::Entity stranger = registry.create();
    hub::set(registry, static_cast<uint32_t>(stranger), "GIS_HYD_CELL_DEPTH"_hs, 2.0f);
    water_sync.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerInpWatrComponent>(stranger));
}

TEST_CASE("usecase:101637 seat a figure: an answered host request files the seat on the figure, nothing else does") {
    using namespace entt::literals;
    ecs::Registry registry;
    PlayerHubSlotPubSystem seat;
    lay_player_catalog(registry);

    const ecs::Entity figure = registry.create();
    const uint32_t figure_id = static_cast<uint32_t>(figure);

    // An answered request with a seat: the figure carries the seat and the star holds PLR_SEAT.
    const ecs::Entity request = registry.create();
    registry.emplace<PlayerReqSlotComponent>(request).seat = 3u;
    auto& answer = registry.emplace<PlayerReqSpwnResComponent>(request);
    answer.spawned_entity = figure;
    answer.success = true;
    seat.tick(registry, 0.0f);
    REQUIRE(registry.all_of<PlayerStaSlotComponent>(figure));
    CHECK(registry.get<PlayerStaSlotComponent>(figure).seat == 3u);
    CHECK(hub::get(registry, figure_id, "PLR_SEAT"_hs) == doctest::Approx(3.0f));

    // RED when: the seat row stays on the request and is filed again in the next pass.
    CHECK_FALSE(registry.all_of<PlayerReqSlotComponent>(request));
    CHECK(registry.view<PlayerSlotPndTag>().size() == 0u);

    // RED when: a request that brought no figure seats the figure it names.
    const ecs::Entity other = registry.create();
    const ecs::Entity refused = registry.create();
    registry.emplace<PlayerReqSlotComponent>(refused).seat = 5u;
    auto& no = registry.emplace<PlayerReqSpwnResComponent>(refused);
    no.spawned_entity = other;
    no.success = false;
    seat.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerStaSlotComponent>(other));
    CHECK_FALSE(hub::exists(registry, static_cast<uint32_t>(other), "PLR_SEAT"_hs));
    CHECK_FALSE(registry.all_of<PlayerReqSlotComponent>(refused));

    // RED when: a seat past the range a float carries exactly is rounded onto the figure.
    const ecs::Entity wide = registry.create();
    const ecs::Entity past = registry.create();
    // the first seat past the limit, the row spawn_wire.seat_limit of the catalog (2^24, exact in a float)
    registry.emplace<PlayerReqSlotComponent>(past).seat =
        static_cast<uint32_t>(player_row(registry, "spawn_wire", "seat_limit"));
    auto& far = registry.emplace<PlayerReqSpwnResComponent>(past);
    far.spawned_entity = wide;
    far.success = true;
    seat.tick(registry, 0.0f);
    CHECK_FALSE(registry.all_of<PlayerStaSlotComponent>(wide));
    CHECK_FALSE(hub::exists(registry, static_cast<uint32_t>(wide), "PLR_SEAT"_hs));
    CHECK_FALSE(registry.all_of<PlayerReqSlotComponent>(past));

    // RED when: an answer naming a figure that no longer lives lays a seat row on a dead id.
    const ecs::Entity gone = registry.create();
    registry.destroy(gone);
    const ecs::Entity stale = registry.create();
    registry.emplace<PlayerReqSlotComponent>(stale).seat = 7u;
    auto& dead = registry.emplace<PlayerReqSpwnResComponent>(stale);
    dead.spawned_entity = gone;
    dead.success = true;
    seat.tick(registry, 0.0f);
    CHECK_FALSE(hub::exists(registry, static_cast<uint32_t>(gone), "PLR_SEAT"_hs));
    CHECK_FALSE(registry.all_of<PlayerReqSlotComponent>(stale));

    // The first figure keeps its seat through the passes that followed.
    CHECK(registry.get<PlayerStaSlotComponent>(figure).seat == 3u);
}
