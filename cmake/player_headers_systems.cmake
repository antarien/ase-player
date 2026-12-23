#[[
ASE MODULE BUILD GROUP

@file        player_headers_systems.cmake
@brief       The system headers of ase-player, attached to the module target
@description Every system header of ase-player, grouped by the system category folder under systems/.
             Included by the CMakeLists.txt of the module after add_library(); include() runs in the
             scope of its caller, so ${PROJECT_NAME} is the module target and every relative path
             resolves against the module directory.

@module      ase-player
@layer       3 (Module)
@usecase     usecase:100051 - resolve module dependencies
@actor       Build Edge Resolver (BLDEDGE)
@created     2026-12-12
@modified    2026-12-12
@version     00.00.01.00003 [feat]

Copyright (c) Jan Ohlmann. All rights reserved.
Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
SPDX-License-Identifier: LicenseRef-ASE-LIC
]]

target_sources(${PROJECT_NAME} PRIVATE
    #[[
    HEADER FILES - SYSTEMS (control/)
    Player input and movement control systems.
    ]]
    include/ase/player/systems/control/player_ctrl_inp_sys.hpp
    include/ase/player/systems/control/player_ctrl_mov_sys.hpp
    include/ase/player/systems/control/player_ctrl_turn_sys.hpp
    include/ase/player/systems/control/player_ctrl_cmb_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (hub/)
    Hub communication systems for cross-module data.
    ]]
    include/ase/player/systems/hub/player_hub_pos_sys.hpp
    include/ase/player/systems/hub/player_hub_spnd_sys.hpp
    include/ase/player/systems/hub/player_hub_chr_pub_sys.hpp
    include/ase/player/systems/hub/player_hub_slot_pub_sys.hpp
    include/ase/player/systems/hub/player_hub_spwn_sys.hpp
    include/ase/player/systems/hub/player_hub_turn_sys.hpp
    include/ase/player/systems/hub/player_hub_motn_sys.hpp
    include/ase/player/systems/hub/player_hub_roam_sys.hpp
    include/ase/player/systems/hub/player_hub_sess_reg_sys.hpp
    include/ase/player/systems/hub/player_hub_sess_strt_sys.hpp
    include/ase/player/systems/hub/player_hub_walk_sys.hpp
    include/ase/player/systems/hub/player_hub_life_ask_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (anticheat/)
    Engine-level anti-cheat authorities (SERVER-ONLY, Phase 13 / Task 13.10 + AP-3):
    movement plus the archetype contract-topic detectors.
    ]]
    include/ase/player/systems/anticheat/player_acc_mov_sys.hpp
    include/ase/player/systems/anticheat/player_acc_act_sys.hpp
    include/ase/player/systems/anticheat/player_acc_cmb_sys.hpp
    include/ase/player/systems/anticheat/player_acc_com_sys.hpp
    include/ase/player/systems/anticheat/player_acc_eco_sys.hpp
    include/ase/player/systems/anticheat/player_acc_inv_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (lifecycle/)
    Player spawn and despawn management systems.
    ]]
    include/ase/player/systems/lifecycle/player_life_desp_sys.hpp
    include/ase/player/systems/lifecycle/player_life_roam_ini_sys.hpp
    include/ase/player/systems/lifecycle/player_life_spwn_sys.hpp
    include/ase/player/systems/initialization/player_ini_sys.hpp
    include/ase/player/systems/initialization/player_ctlg_pin_sys.hpp
    include/ase/player/systems/initialization/player_ctlg_jdg_sys.hpp
    include/ase/player/systems/initialization/player_ctlg_idx_sys.hpp
    include/ase/player/systems/migration/player_mig_aply_sys.hpp
    include/ase/player/systems/migration/player_mig_des_sys.hpp
    include/ase/player/systems/migration/player_mig_ser_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (reception/)
    Backend-driven spawn: drain the Replica-forwarded BIN_MSG_PLAYER_SPAWN=77 (LANE_SPW) into a
    PlayerReqSpwnComponent (Phase 13 Task 13.10).
    ]]
    include/ase/player/systems/reception/player_spwn_rcv_sys.hpp
    include/ase/player/systems/reception/player_spwn_idn_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (log/)
    Logging and diagnostics systems.
    ]]
    include/ase/player/systems/log/player_log_obsv_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (persistence/)
    Player persistence systems.
    ]]
    include/ase/player/systems/persistence/player_pst_ser_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (simulation/)
    Player physics simulation + backend cheat-induction systems (Phase 13 AP-3 archetype levers).
    ]]
    include/ase/player/systems/simulation/player_sim_cht_sys.hpp
    include/ase/player/systems/simulation/player_sim_act_sys.hpp
    include/ase/player/systems/simulation/player_sim_com_sys.hpp
    include/ase/player/systems/simulation/player_sim_eco_sys.hpp
    include/ase/player/systems/simulation/player_sim_tlpt_sys.hpp
    include/ase/player/systems/simulation/player_sim_knbk_sys.hpp
    include/ase/player/systems/simulation/player_sim_wand_sys.hpp
    include/ase/player/systems/simulation/player_sim_rest_sys.hpp
    include/ase/player/systems/simulation/player_sim_wrld_sys.hpp
    include/ase/player/systems/simulation/player_sim_bndy_sys.hpp
    include/ase/player/systems/simulation/player_sim_stnd_sys.hpp
    include/ase/player/systems/simulation/player_sim_walk_sys.hpp
    include/ase/player/systems/simulation/player_sim_roam_inp_sys.hpp
    include/ase/player/systems/simulation/player_sim_sess_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (state/)
    Player state management systems.
    ]]
    include/ase/player/systems/state/player_sta_chnk_sys.hpp
    include/ase/player/systems/state/player_sta_sts_sys.hpp
    include/ase/player/systems/state/player_sta_gait_sys.hpp

    #[[
    HEADER FILES - SYSTEMS (sync/)
    Input synchronization systems; the catalog syncs copy the rows of one catalog table each.
    ]]
    include/ase/player/systems/sync/player_sync_inp_sys.hpp
    include/ase/player/systems/sync/player_sync_tlpt_sys.hpp
    include/ase/player/systems/sync/player_chnk_cnst_syn_sys.hpp
    include/ase/player/systems/sync/player_cmb_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_cmb_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_acc_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_frm_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_body_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_gear_syn_sys.hpp
    include/ase/player/systems/sync/player_ctlg_roam_syn_sys.hpp
    include/ase/player/systems/sync/player_area_syn_sys.hpp
    include/ase/player/systems/sync/player_hub_stnd_sync_sys.hpp
    include/ase/player/systems/sync/player_hub_watr_sync_sys.hpp

    #[[
    HEADER FILES - RESOURCE
    The catalog index (Flyweight in registry.ctx()), owned by PlayerCtlgIdxSystem.
    ]]
    include/ase/player/resource/player_ctlg_idx_resource_manager.hpp
)
