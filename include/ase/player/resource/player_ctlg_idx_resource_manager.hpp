#pragma once

/**
 * @brief ASE RESOURCE MANAGER (NOT A COMPONENT!)
 *
 * @file        player_ctlg_idx_resource_manager.hpp
 * @description O(1) index from a place of the catalog data/player_catalog.json (the hash of its table name and the
 *              hash of its row name) to the row entity that carries its number or its text (PlayerDatNumComponent,
 *              PlayerDatTxtComponent), so a catalog sync system finds the few rows it copies by one lookup per
 *              named key instead of a walk over all 73 row entities. Lives OUTSIDE the ECS registry, accessed via
 *              registry.ctx().
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    ecs/resource
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.01.00001 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * WHY THIS EXISTS. The catalog is the one place of the table values of ase-player (WRFL_ASE_CONSTANTS, "Ein
 * Katalogwert hat genau einen Ort"): the systems compute with the numbers of its rows, never with a copy in
 * types.hpp. A row name is unique only inside its table (walk and run stand in movement_gears and in gait_scale),
 * so the key of the index is the pair of table hash and row hash.
 *
 * THE NAME CARRIES THE OWNING SYSTEM: PlayerCtlgIdxSystem fills this index once after PlayerIniSystem laid the rows;
 * the catalog sync systems of the module (PlayerCtlgCmbSynSystem, one per table) read it in every pass.
 *
 * PRESENCE IS NOT CONTENT: get_row() returning InvalidEntityId means "no row at this place"; the reader then says
 * so and writes nothing, it never falls back on a number of its own.
 *
 * FLYWEIGHT PATTERN:
 *   - Systems access via registry.ctx().find<PlayerCtlgIdxResourceManager>()
 *   - Holds an ase::containers::HashMap member (NOT POD) behind PIMPL
 *   - Filled once at start, read afterwards; a mutex guards every access
 *
 * ECS RESOURCE MANAGER HEADER COMPLIANCE
 * [ ] NOT a Component - lives outside ECS registry
 * [ ] Accessed via registry.ctx().get<ResourceManager&>()
 * [ ] Components store ONLY uint32_t IDs
 * [ ] Header contains ONLY declarations (implementations in .cpp!)
 * [ ] Thread-safe method signatures (const where possible)
 * [ ] store_*(), get_*(), remove_*(), has_*() method pattern
 * [ ] clear_all() for shutdown cleanup
 * [ ] Private mutex for thread safety
 * [ ] Private maps for resource storage
 * [ ] NO inline implementations (prevents mass rebuilds!)
 */
#include <cstdint>
#include <memory>

namespace ase::player {

/**
 * @brief O(1) index from a catalog place (table hash, row hash) to its row entity (NOT ECS!)
 *
 * Owned by PlayerCtlgIdxSystem: filled once after the rows are laid, read by the catalog sync systems in every pass.
 */
class PlayerCtlgIdxResourceManager {
public:
    PlayerCtlgIdxResourceManager();
    ~PlayerCtlgIdxResourceManager();

    PlayerCtlgIdxResourceManager(const PlayerCtlgIdxResourceManager&) = delete;
    PlayerCtlgIdxResourceManager& operator=(const PlayerCtlgIdxResourceManager&) = delete;
    PlayerCtlgIdxResourceManager(PlayerCtlgIdxResourceManager&&) = delete;
    PlayerCtlgIdxResourceManager& operator=(PlayerCtlgIdxResourceManager&&) = delete;

    /**
     * @brief File one row entity under its place; a second entity on the same place replaces the first.
     */
    void store_row(uint32_t table_hash, uint32_t key_hash, uint32_t row_entity);

    /**
     * @brief O(1) lookup of the row entity of a place.
     * @return The row entity, or InvalidEntityId when no row stands at the place.
     */
    uint32_t get_row(uint32_t table_hash, uint32_t key_hash) const;

    /**
     * @brief Make room for the rows the catalog carries, counted by the filing system before it files them.
     */
    void reserve(uint32_t rows);

    /**
     * @brief Hold the characters of one catalog text under its hash (flyweight: a component carries only the hash).
     * @param text_hash entt::hashed_string of the text, as PlayerDatTxtComponent.text_hash carries it
     * @param text The characters of the catalog text, as the file holds them
     * @param length How many characters the text has; the stored text ends after them
     */
    void store_text(uint32_t text_hash, const char* text, uint32_t length);

    /**
     * @brief O(1) lookup of a catalog text by its hash.
     * @return The text, ended after its last character, or nullptr when no text stands under the hash.
     */
    const char* get_text(uint32_t text_hash) const;

    /**
     * @brief How many rows the index currently carries.
     */
    uint32_t get_count() const;

    /**
     * @brief Shutdown cleanup - drops every row. Called from the owning system's on_stop.
     */
    void clear_all();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace ase::player
