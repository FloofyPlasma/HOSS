#ifndef HOSS_ENTITYFACTORY_HPP
#define HOSS_ENTITYFACTORY_HPP

#include <hoss/Entity.hpp>

#include <functional>
#include <memory>
#include <string_view>
#include <unordered_map>

namespace hoss {

class EntityFactory {
public:
  using FactoryFn = std::function<std::unique_ptr<Entity>()>;

  static void Register(std::string_view classname, FactoryFn fn);

  [[nodiscard]] static std::unique_ptr<Entity>
  Create(std::string_view classname);

  [[nodiscard]] static bool IsRegistered(std::string_view classname);

private:
  static std::unordered_map<std::string, FactoryFn>& Registry();
};

template <typename TEntity> struct EntityRegistrar {
  explicit EntityRegistrar(std::string_view classname) {
    EntityFactory::Register(classname, []() -> std::unique_ptr<Entity> {
      return std::make_unique<TEntity>();
    });
  }
};

#define REGISTER_ENTITY(Type, Name)                                            \
  static hoss::EntityRegistrar<Type> s_registrar_##Type(Name)

} // namespace hoss

#endif // HOSS_ENTITYFACTORY_HPP
