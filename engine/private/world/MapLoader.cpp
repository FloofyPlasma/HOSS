#include <hoss/Entity.hpp>
#include <hoss/Keyvalues.hpp>
#include <hoss/MapLoader.hpp>
#include <hoss/World.hpp>

#include <expected>

namespace hoss {
std::expected<void, MapLoadError> LoadMap(World& world,
                                          const kv::KvDocument& doc) {
  using NameMap = Entity::NameMap;

  NameMap name_map;

  struct SpawnedEntry {
    Handle<Entity> handle;
    const kv::KvNode* node = nullptr;
  };

  std::vector<SpawnedEntry> spawned;
  int skipped = 0;

  for (const auto* entity_node : doc.GetRoots("entity")) {
    const auto classname = entity_node->Get("classname");
    if (classname.empty()) {
      spdlog::warn("MapLoader: entity missing classname, skipping");
      ++skipped;
      continue;
    }

    auto handle = world.SpawnByName(classname);
    if (!handle.IsAssigned()) {
      spdlog::warn("MapLoader: unknown classname '{}', skipping", classname);
      ++skipped;
      continue;
    }

    Entity* entity = world.Resolve(handle);
    if (!entity)
      continue;

    entity->ApplyKvPass1(*entity_node);

    if (!entity->GetTargetName().empty())
      name_map.emplace(std::string(entity->GetTargetName()), handle);

    spawned.push_back({handle, entity_node});
  }

  for (const auto& entry : spawned) {
    Entity* entity = world.Resolve(entry.handle);
    if (entity)
      entity->ApplyKvPass2(*entry.node, name_map);
  }

  spdlog::info("MapLoader: laoded {} entities ({} skipped)", spawned.size(),
               skipped);

  return {};
}

std::expected<void, MapLoadError> LoadMap(World& world, std::string_view path) {
  auto result = kv::ParseFile(path);
  if (!result) {
    return std::unexpected(
        MapLoadError{"Failed to parse map: " + result.error().Format()});
  }

  return LoadMap(world, *result);
}
} // namespace hoss
