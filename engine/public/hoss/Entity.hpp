#ifndef HOSS_ENTITY_HPP
#define HOSS_ENTITY_HPP

#include <hoss/Handle.hpp>

#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>

namespace hoss {

namespace kv {
struct KvNode;
}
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

  [[nodiscard]] std::string_view GetTargetName() const { return m_targetname; }
  void SetTargetName(std::string_view name) { m_targetname = name; }

  [[nodiscard]] Handle<Entity> GetHandle() const { return m_handle; }

  [[nodiscard]] World* GetWorld() const { return m_world; }

  void Destroy() { m_pendingDestroy = true; }

  [[nodiscard]] bool IsPendingDestroy() const { return m_pendingDestroy; }

  static constexpr auto PROPERTIES = std::make_tuple();

  using NameMap = std::unordered_map<std::string, Handle<Entity>>;

  virtual void ApplyKvPass1(const kv::KvNode& node) { (void)node; }
  virtual void ApplyKvPass2(const kv::KvNode& node, const NameMap& nm) {
    (void)node;
    (void)nm;
  }

private:
  friend class EntityPool;
  friend class World;

  Handle<Entity> m_handle;
  World* m_world = nullptr;
  std::string m_targetname;
  bool m_pendingDestroy = false;
};

#define HOSS_ENTITY(DerivedType, ParentType_)                                  \
public:                                                                        \
  using ThisType = DerivedType;                                                \
  using ParentType = ParentType_;                                              \
                                                                               \
  std::string_view GetClassName() const override { return #DerivedType; }      \
                                                                               \
  void ApplyKvPass1(const hoss::kv::KvNode& node) override {                   \
    hoss::ApplyKvPropertiesPass1<DerivedType>(                                 \
        static_cast<DerivedType&>(*this), node);                               \
  }                                                                            \
                                                                               \
  void ApplyKvPass2(const hoss::kv::KvNode& node, const NameMap& nameMap)      \
      override {                                                               \
    hoss::ApplyKvPropertiesPass2<DerivedType>(                                 \
        static_cast<DerivedType&>(*this), node, nameMap);                      \
  }                                                                            \
                                                                               \
private:

} // namespace hoss

#include <hoss/KvPropertyApply.hpp>

#endif // HOSS_ENTITY_HPP
