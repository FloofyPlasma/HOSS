#ifndef HOSS_MAPLOADER_HPP
#define HOSS_MAPLOADER_HPP

#include <hoss/Keyvalues.hpp>

#include <expected>
#include <string>
#include <string_view>

namespace hoss {
class World;

struct MapLoadError {
  std::string message;
};

[[nodiscard]] std::expected<void, MapLoadError> LoadMap(World& world,
                                                        std::string_view path);

[[nodiscard]] std::expected<void, MapLoadError>
LoadMap(World& world, const kv::KvDocument& doc);

} // namespace hoss

#endif // HOSS_MAPLOADER_HPP
