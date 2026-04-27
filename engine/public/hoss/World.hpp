#ifndef HOSS_WORLD_HPP
#define HOSS_WORLD_HPP

#include <hoss/Entity.hpp>
#include <hoss/Handle.hpp>

#include <memory>
#include <string_view>

namespace hoss {
class EntityPool;

class World {
public:
  World();
  ~World();

  World(const World&) = delete;
  World& operator=(const World&) = delete;

  template <typename TEntity, typename... TArgs>
  Handle<Entity> Spawn(TArgs&&... args) {
    auto entity = std::make_unique<TEntity>(std::forward<TArgs>(args)...);
    return SpawnInternal(std::move(entity));
  }

  Handle<Entity> SpawnByName(std::string_view classname);

  [[nodiscard]] Entity* Resolve(Handle<Entity> handle) const;

  template <typename TEntity>
  [[nodiscard]] TEntity* Resolve(Handle<Entity> handle) const {
    return dynamic_cast<TEntity*>(Resolve(handle));
  }

  void Update(float dt);

  [[nodiscard]] std::uint32_t EntityCount() const;

private:
  Handle<Entity> SpawnInternal(std::unique_ptr<Entity> entity);

  std::unique_ptr<EntityPool> m_pool;
};
} // namespace hoss

#endif // HOSS_WORLD_HPP
