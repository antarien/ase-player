/**
 * ASE PLAYER - STANDARD MODULE TEST
 *
 * The entry point only: the framework stands in shared/ase-tests/ (cli_simulation.hpp), the adapter
 * in module_test_adapter.hpp (tags resolved from codegen.json, no hand-written list), the checks
 * in data/rts/verification.json. A problem a player saw is added there as a rule.
 *
 * @module      ase-player
 * @layer       3 (Modules)
 * @usecase     usecase:101557 - receive a spawn request
 * @actor       Player Presence Steward (PLAYPRESTE)
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 */

#include <ase/tests/cli_simulation.hpp>
#include <ase/tests/module_test_adapter.hpp>
#include <ase/player/player_module.hpp>

int main(int argc, char** argv) {
    return ase::tests::run<ase::tests::ModuleTestAdapter<ase::player::PlayerModule>>(argc, argv);
}
