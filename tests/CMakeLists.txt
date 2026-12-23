#[[
ASE TEST CONFIGURATION

@file        tests/CMakeLists.txt
@brief       Test configuration for ase-player
@description Unit and integration tests with doctest framework.

@module      ase-player
@layer       3 (Module)
@usecase     usecase:101557 - receive a spawn request
@actor       Player Presence Steward (PLAYPRESTE)
@created     2025-01-30
@modified    2026-12-07
@version     00.01.42.00096 [feat]

Copyright (c) Jan Ohlmann. All rights reserved.
Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
SPDX-License-Identifier: LicenseRef-ASE-LIC

CMAKE TEST COMPLIANCE

[ ] add_executable() with explicit test file list
[ ] NO file(GLOB ...) for test files!
[ ] target_link_libraries() with module and doctest::doctest
[ ] set_target_properties() with RUNTIME_OUTPUT_DIRECTORY
[ ] add_test() for CTest integration
[ ] Test executable name: ${PROJECT_NAME}-test
]]

add_executable(${PROJECT_NAME}-test
    #[[
    TEST FILES
    Unit and integration test source files.
    ]]
    test_player.cpp
    test_player_obsv.cpp    # usecase:5130 - play a character: the observation lines once per change (F1522)
)

target_link_libraries(${PROJECT_NAME}-test
    PRIVATE
        ase::player
        ase::containers     # Layer 0 - Vector/Pair SSOT (player enumeration test)
        ase::hub            # the star - the D0703 cases set the cheat lever and read the topic flags
        doctest::doctest
)

#[[ DER doctest-EINSTIEGSPUNKT STEHT HIER, NICHT IN DER QUELLE, UND NUR AN EINER QUELLE.
    `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN` ist als Makrodefinition in einer C++-Quelle baumweit
    verboten; als Uebersetzungsdefinition wirkt es auf der Kommandozeile und damit VOR jedem
    `#include`. Dieses Ziel uebersetzt zwei Quellen, und jede, die das Makro sieht, erzeugt ein
    eigenes `main()`: am ganzen Ziel gesetzt stuenden zwei, und ld bricht ab. Darum traegt es
    allein test_player.cpp (synt_cmake_head_template: eine Quelle am Ziel, mehrere an der einen
    Quelle); test_player_obsv.cpp und jede weitere Quelle liefern nur Faelle. ]]
set_source_files_properties(test_player.cpp PROPERTIES
    COMPILE_DEFINITIONS DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
)

set_target_properties(${PROJECT_NAME}-test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_test(NAME ${PROJECT_NAME}-test COMMAND ${PROJECT_NAME}-test)

#[[
MIGRATE-SERIALIZER TEST TARGET (PLAN_ASE_COMPUTE_PHASE_06_WORLD WS-H.4)
Drives the REAL PlayerMigSerSystem: frozen 42-byte PlayerSnap layout from the live player_st_*
components, monotonic per-player epoch bump (the migrate idempotency source), staged-buffer
re-entry block. Standalone doctest executable next to the module test.
]]
add_executable(${PROJECT_NAME}-mig-test
    #[[
    TEST FILES
    Written 2026-08-23. The source list stood EMPTY here since the target was declared:
    nothing was compiled into it, so the linker found no main and the build failed at
    750/832 with "undefined reference to `main'". The target was intentional - its purpose
    is spelled out above - so the file was written, not the target removed.
    ]]
    test_player_mig.cpp
)

target_link_libraries(${PROJECT_NAME}-mig-test
    PRIVATE
        ase::player
        ase::types        # region_wire.hpp contract constants (PlayerSnap offsets)
        # ase-player links ase::hub PRIVATE, so its include paths do NOT propagate to this
        # target. The test (usecase:100692) reads the staged row HUB_PLR_MIG_STG and adopts the
        # arm row HUB_PLR_MIG_ARM on the figure through ase/hub/api.hpp, so it links the hub itself.
        ase::hub
        doctest::doctest
)

#[[ EIGENER doctest-EINSTIEGSPUNKT FUER DIESES ZIEL. Dasselbe wie beim Ziel oben, und es
    braucht seine eigene Zeile: die Definition ist PRIVATE, also traegt jedes Executable sie
    fuer sich. Ein gemeinsames `main()` gaebe es hier ohnehin nicht — beide Ziele uebersetzen
    getrennte Quellen. Bis heute stand `#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN` in
    test_player_mig.cpp:1, eine in C++ verbotene Makrodefinition. ]]
target_compile_definitions(${PROJECT_NAME}-mig-test PRIVATE
    DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
)

set_target_properties(${PROJECT_NAME}-mig-test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_test(NAME ${PROJECT_NAME}-mig-test COMMAND ${PROJECT_NAME}-mig-test)

#[[
STANDARD MODULE TEST (register B1429, ARCH_ASE_MOD_TESTS)
The generic CLI simulation of ase::tests::run with the ONE adapter ModuleTestAdapter: it composes
PlayerModule alone, resolves the tags from codegen.json and judges data/rts/verification.json.
Exit code 1 when a rule is violated. A problem a player saw is added to verification.json as a rule.
The RTS directory is baked in absolute: `ase tests` starts the binary directly, with no flag.
]]
add_executable(${PROJECT_NAME}-standard-test test_player_standard.cpp)
target_link_libraries(${PROJECT_NAME}-standard-test PRIVATE
    ase::player
    ase::hub
    ase::tests
)
target_compile_definitions(${PROJECT_NAME}-standard-test
    PRIVATE ASE_MODULE_TEST_RTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data/rts"
)
set_target_properties(${PROJECT_NAME}-standard-test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
add_test(NAME ${PROJECT_NAME}-standard-test
    COMMAND ${PROJECT_NAME}-standard-test --rts ${CMAKE_CURRENT_SOURCE_DIR}/../data/rts
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
#[[
THE ACCEPTANCE TEST (usecase:101396 assure engine component quality; register T0711). ase-player-acceptance-test
reads every criterion of modules/ase-player/acceptance/ and hands the scenario it names to judge_unit of the
acceptance kernel (manager_space_full: PlayerLifeSpwnSystem started over a registry filled to its entity mask but for
the criterion's live room). The folder of the criteria reaches it as a compile definition. The runtime follows the
profile, named target by target: a CMake variable in the link list is refused by the headless check of the
acceptance programs.
]]
add_executable(ase-player-acceptance-test test_player_acceptance.cpp)
target_compile_definitions(ase-player-acceptance-test PRIVATE
    DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
    ASE_PLAYER_ACCEPTANCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../acceptance"
    # The shipped catalog, which AC-AVT-PLAYER-0005 reads itself to judge what the loader laid
    ASE_PLAYER_CATALOG_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data"
    ASE_ACCEPTANCE_BUILD="${CMAKE_BINARY_DIR}"
)
target_link_libraries(ase-player-acceptance-test
    PRIVATE
        ase::player
        ase::hub
        ase::json
        ase::tests-acceptance
        doctest::doctest
)
if(ASE_RUNTIME_PROFILE STREQUAL "embedded")
    target_link_libraries(ase-player-acceptance-test PRIVATE ase::kernel-embedded)
else()
    target_link_libraries(ase-player-acceptance-test PRIVATE ase::ecs)
endif()
set_target_properties(ase-player-acceptance-test PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
# THE UNIT HOOK RUNS THIS PROGRAM, NEVER CTEST: tools/ase-forge/ase-harness/lib/unit_acceptance.py builds this target
# alone after a write into its unit or its closure and runs it within ASE_ACCEPTANCE_DEADLINE_S (ARCH_ASE_AUT).
set_target_properties(ase-player-acceptance-test PROPERTIES EXCLUDE_FROM_ALL ON ASE_ACCEPTANCE_DEADLINE_S 300)
