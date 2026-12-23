/**
 * ASE RESOURCE MANAGER IMPLEMENTATION (OOP-ECS Bridge)
 *
 * @file        player_ctlg_idx_resource_manager.cpp
 * @brief       PlayerCtlgIdxResourceManager - O(1) index from a catalog place to its row entity
 * @description ase::containers::HashMap behind PIMPL (the form of EquipmentCtlgIdxResourceManager), keyed by the
 *              table hash in the high word and the row hash in the low word. Filled once by PlayerCtlgIdxSystem,
 *              read by the catalog sync systems of ase-player.
 *
 * @module      ase-player
 * @layer       3 (Module)
 * @category    ecs/resource
 * @usecase     usecase:101588 - move player figure over ground
 * @created     2026-12-12
 * @modified    2026-12-12
 * @version     00.00.02.00003 [feat]
 *
 * Copyright (c) Jan Ohlmann. All rights reserved.
 * Licensed to ANTARES SIMULACAO LTDA. Use is governed by LICENSE.md and PJV.md in this repository.
 * SPDX-License-Identifier: LicenseRef-ASE-LIC
 *
 * ECS RESOURCE MANAGER IMPLEMENTATION COMPLIANCE
 *
 * [ ] NOT a Component - lives outside ECS registry
 * [ ] Accessed via registry.ctx().get<ResourceManager&>()
 * [ ] Components store ONLY uint32_t IDs
 * [ ] Thread-safe via std::mutex
 * [ ] Proper cleanup in clear_all() - closes/stops BEFORE clearing
 * [ ] No ECS anti-patterns (this is intentionally OOP bridge code)
 * [ ] Implementations in .cpp to avoid mass rebuilds
 * [ ] Header contains ONLY declarations
 * [ ] Layer dependencies checked (only depend on lower layers)
 * [ ] NO file-level static/constexpr (constants in types.hpp)
 * [ ] Filename matches convention
 * [ ] 1 File = 1 ResourceManager
 * [ ] Folder structure matches convention (src/{category}/)
 * [ ] Layer dependencies respected (no upward dependencies)
 * [ ] NO std::shared_ptr in Components - stored HERE via Flyweight Pattern
 * [ ] External resources (shared_ptr, handles) accessed via registry.ctx()
 * [ ] ResourceManager registered in on_start() via registry.ctx().emplace<>()
 * [ ] clear_all() closes resources in REVERSE dependency order
 * [ ] clear_all() called from IniSystem::on_stop() or ShutdownSystem
 */

#include <ase/player/resource/player_ctlg_idx_resource_manager.hpp>

#include <ase/player/types.hpp>

#include <ase/types/types.hpp>

#include <ase/containers/hash_map.hpp>
#include <ase/containers/int_hash.hpp>
#include <ase/containers/vector.hpp>

#include <mutex>

namespace ase::player {

namespace {

/**
 * The place of a row as one word: the table hash in the high half, the row hash in the low half. A row name repeats
 * across tables (walk, run, rush), the pair never does.
 */
uint64_t place_key(uint32_t table_hash, uint32_t key_hash) {
    return (static_cast<uint64_t>(table_hash) << 32u) | static_cast<uint64_t>(key_hash);
}

}  // namespace

struct PlayerCtlgIdxResourceManager::Impl {
    // Place to its row entity. IntMixHash keeps the low bits of the bucket from deciding alone, as in every
    // integer-keyed map of the house.
    ase::containers::HashMap<uint64_t, uint32_t, ase::containers::IntMixHash> place_to_row;
    // Text hash to the characters of the catalog text, ended after its last one (the text of the file, held once)
    ase::containers::HashMap<uint32_t, ase::containers::Vector<char>, ase::containers::IntMixHash> hash_to_text;
    mutable std::mutex mutex;
};

PlayerCtlgIdxResourceManager::PlayerCtlgIdxResourceManager()
    : impl_(std::make_unique<Impl>()) {}

void PlayerCtlgIdxResourceManager::reserve(uint32_t rows) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->place_to_row.reserve(rows);
}

void PlayerCtlgIdxResourceManager::store_text(uint32_t text_hash, const char* text, uint32_t length) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto& held = impl_->hash_to_text[text_hash];
    held.assign(text, text + length);
    held.push_back('\0');
}

const char* PlayerCtlgIdxResourceManager::get_text(uint32_t text_hash) const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    const auto found = impl_->hash_to_text.find(text_hash);
    return found == impl_->hash_to_text.end() ? nullptr : found->second.data();
}

PlayerCtlgIdxResourceManager::~PlayerCtlgIdxResourceManager() = default;

void PlayerCtlgIdxResourceManager::store_row(uint32_t table_hash, uint32_t key_hash, uint32_t row_entity) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->place_to_row[place_key(table_hash, key_hash)] = row_entity;
}

uint32_t PlayerCtlgIdxResourceManager::get_row(uint32_t table_hash, uint32_t key_hash) const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    const auto found = impl_->place_to_row.find(place_key(table_hash, key_hash));
    if (found == impl_->place_to_row.end()) {
        return ase::types::InvalidEntityId;
    }
    return found->second;
}

uint32_t PlayerCtlgIdxResourceManager::get_count() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return static_cast<uint32_t>(impl_->place_to_row.size());
}

void PlayerCtlgIdxResourceManager::clear_all() {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->place_to_row.clear();
    impl_->hash_to_text.clear();
}

}  // namespace ase::player
