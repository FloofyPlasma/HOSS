#include <hoss/EntityFactory.hpp>
#include <hoss/World.hpp>

#include <spdlog/spdlog.h>

#include "EntityPool.hpp"

namespace hoss {

World::World() : m_pool(std::make_unique<EntityPool>()) {
  spdlog::info("World: created (capacity: {} entities)",
               EntityPool::MAX_ENTITIES);
}

World::~World() = default;

Handle<Entity> World::SpawnInternal(std::unique_ptr<Entity> entity) {
  entity->m_world = this;

  Handle<Entity> handle = m_pool->Add(std::move(entity));

  if (!handle.IsAssigned())
    return Handle<Entity>::Null();

  Entity* live = m_pool->Resolve(handle);
  if (live)
    live->Spawn();

  return handle;
}

Handle<Entity> World::SpawnByName(std::string_view classname) {
  auto entity = EntityFactory::Create(classname);

  if (!entity) {
    spdlog::error("World: failed to spawn unknown entity '{}'", classname);
    return Handle<Entity>::Null();
  }

  return SpawnInternal(std::move(entity));
}

Entity* World::Resolve(Handle<Entity> handle) const {
  return m_pool->Resolve(handle);
}

void World::Update(float dt) {
  m_pool->ForEach(dt, [](Entity& entity, float delta_time) {
    if (!entity.IsPendingDestroy())
      entity.Think(delta_time);
  });

  m_pool->FlushPendingDestroy();
}

std::uint32_t World::EntityCount() const { return m_pool->Count(); }

} // namespace hoss
