#ifndef HOSS_ENTITY_HPP
#define HOSS_ENTITY_HPP

#include <hoss/Handle.hpp>

#include <string_view>
#include <tuple>

namespace hoss {
class World;

class Entity {
public:
  Entity() = default;
  virtual ~Entity() = default;

  Entity(const Entity&) = delete;
  Entity& operator=(const Entity&) = delete;
  Entity(Entity&&) = delete;
  Entity& operator=(Entity&&) = delete;

  virtual void Spawn() {}
  virtual void Think(float dt) { (void)dt; }
  virtual void OnTouch(Entity* other) { (void)other; }
  virtual void OnUse(Entity* other) { (void)other; }
  virtual void OnDestroy() {}

  [[nodiscard]] virtual std::string_view GetClassName() const {
    return "Entity";
  }

  [[nodiscard]] Handle<Entity> GetHandle() const { return m_handle; }

  [[nodiscard]] World* GetWorld() const { return m_world; }

  void Destroy() { m_pendingDestroy = true; }

  [[nodiscard]] bool IsPendingDestroy() const { return m_pendingDestroy; }

  static constexpr auto PROPERTIES = std::make_tuple();

private:
  friend class EntityPool;
  friend class World;

  Handle<Entity> m_handle;
  World* m_world = nullptr;
  bool m_pendingDestroy = false;
};

#define HOSS_ENTITY(DerivedType, ParentType_)                                  \
public:                                                                        \
  using ThisType = DerivedType;                                                \
  using ParentType = ParentType_;                                              \
  std::string_view GetClassName() const override { return #DerivedType; }      \
                                                                               \
private:

} // namespace hoss

#endif // HOSS_ENTITY_HPP
