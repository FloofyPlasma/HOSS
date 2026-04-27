#include "EntityPool.hpp"

#include <spdlog/spdlog.h>

namespace hoss {

std::uint32_t EntityPool::FindFreeSlot() const {
  for (std::uint32_t i = 0; i < MAX_ENTITIES; ++i) {
    if (!m_slots[i].entity)
      return i;
  }

  return INVALID_SLOT;
}

Handle<Entity> EntityPool::Add(std::unique_ptr<Entity> entity) {
  const std::uint32_t index = FindFreeSlot();

  if (index == INVALID_SLOT) {
    spdlog::error("EntityPool: pool is full ({} entities)", MAX_ENTITIES);
    return Handle<Entity>::Null();
  }

  Slot& slot = m_slots[index];

  Handle<Entity> handle;
  handle.index = index;
  handle.generation = slot.generation;

  entity->m_handle = handle;

  slot.entity = std::move(entity);
  ++m_count;

  return handle;
}

Entity* EntityPool::Resolve(Handle<Entity> handle) const {
  if (!handle.IsAssigned())
    return nullptr;

  if (handle.index >= MAX_ENTITIES)
    return nullptr;

  const Slot& slot = m_slots[handle.index];

  if (slot.generation != handle.generation)
    return nullptr;

  return slot.entity.get();
}

void EntityPool::Remove(Handle<Entity> handle) {
  Entity* entity = Resolve(handle);
  if (!entity)
    return;

  entity->OnDestroy();

  Slot& slot = m_slots[handle.index];
  slot.entity.reset();

  ++slot.generation;

  --m_count;
}

void EntityPool::FlushPendingDestroy() {
  for (std::uint32_t i = 0; i < MAX_ENTITIES; ++i) {
    Slot& slot = m_slots[i];
    if (slot.entity && slot.entity->IsPendingDestroy()) {
      slot.entity->OnDestroy();
      slot.entity.reset();
      ++slot.generation;
      --m_count;
    }
  }
}

} // namespace hoss
