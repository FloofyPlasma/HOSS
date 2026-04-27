#include <hoss/EntityFactory.hpp>

#include <spdlog/spdlog.h>

namespace hoss {
std::unordered_map<std::string, EntityFactory::FactoryFn>&
EntityFactory::Registry() {
  static std::unordered_map<std::string, FactoryFn> registry;
  return registry;
}

void EntityFactory::Register(std::string_view classname, FactoryFn fn) {
  auto& registry = Registry();

  if (registry.contains(std::string(classname))) {
    spdlog::warn("EntityFactory: '{}' is already registered, and will be "
                 "overwritten",
                 classname);
  }

  registry.emplace(classname, std::move(fn));
  spdlog::debug("EntityFactory: registered '{}'", classname);
}

std::unique_ptr<Entity> EntityFactory::Create(std::string_view classname) {
  auto& registry = Registry();
  auto it = registry.find(std::string(classname));

  if (it == registry.end()) {
    spdlog::error("EntityFactory: unknown classname '{}'", classname);
    return nullptr;
  }

  return it->second();
}

bool EntityFactory::IsRegistered(std::string_view classname) {
  return Registry().contains(std::string(classname));
}
} // namespace hoss
