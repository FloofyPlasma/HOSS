#ifndef HOSS_ENTITYPOOL_HPP
#define HOSS_ENTITYPOOL_HPP

#include <hoss/Entity.hpp>

#include <array>
#include <cstdint>
#include <limits>
#include <memory>

namespace hoss {
class EntityPool {
public:
  static constexpr std::uint32_t MAX_ENTITIES = 4096;
  static constexpr std::uint32_t INVALID_SLOT =
      std::numeric_limits<std::uint32_t>::max();

  EntityPool() = default;
  ~EntityPool() = default;

  EntityPool(const EntityPool&) = delete;
  EntityPool& operator=(const EntityPool&) = delete;

  Handle<Entity> Add(std::unique_ptr<Entity> entity);

  [[nodiscard]] Entity* Resolve(Handle<Entity> handle) const;

  void Remove(Handle<Entity> handle);

  void FlushPendingDestroy();

  template <typename Fn> void ForEach(float dt, Fn&& fn) {
    for (std::uint32_t i = 0; i < MAX_ENTITIES; ++i) {
      Slot& slot = m_slots[i];
      if (slot.entity)
        fn(*slot.entity, dt);
    }
  }

  [[nodiscard]] std::uint32_t Count() const { return m_count; }
  [[nodiscard]] static std::uint32_t Capacity() { return MAX_ENTITIES; }

private:
  struct Slot {
    std::unique_ptr<Entity> entity;
    std::uint32_t generation = 1;
  };

  std::array<Slot, MAX_ENTITIES> m_slots{};
  std::uint32_t m_count = 0;

  [[nodiscard]] std::uint32_t FindFreeSlot() const;
};
} // namespace hoss

#endif // HOSS_ENTITYPOOL_HPP
