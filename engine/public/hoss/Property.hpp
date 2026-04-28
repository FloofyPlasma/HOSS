#ifndef HOSS_PROPERTY_HPP
#define HOSS_PROPERTY_HPP

#include <string_view>
#include <tuple>

namespace hoss {

template <typename TEntity, typename TValue> struct PropDescriptor {
  using EntityType = TEntity;
  using ValueType = TValue;

  TValue TEntity::* m_ptr;
  std::string_view m_name;
  TValue m_default;
  std::string_view m_label;
  std::string_view m_tooltip;

  [[nodiscard]] constexpr PropDescriptor Label(std::string_view l) const {
    PropDescriptor copy = *this;
    copy.m_label = l;
    return copy;
  }

  [[nodiscard]] constexpr PropDescriptor Tooltip(std::string_view l) const {
    PropDescriptor copy = *this;
    copy.m_tooltip = l;
    return copy;
  }

  [[nodiscard]] constexpr std::string_view GetName() const { return m_name; }

  [[nodiscard]] constexpr std::string_view GetLabel() const {
    return m_label.empty() ? m_name : m_label;
  }

  [[nodiscard]] constexpr std::string_view GetTooltip() const {
    return m_tooltip;
  }

  [[nodiscard]] constexpr const TValue& GetDefault() const { return m_default; }

  [[nodiscard]] const TValue& Get(const TEntity& entity) const {
    return entity.*m_ptr;
  }

  void Set(TEntity& entity, const TValue& value) const {
    entity.*m_ptr = value;
  }

  void ResetToDefault(TEntity& entity) const { entity.*m_ptr = m_default; }
};

template <typename TEntity, typename TValue>
[[nodiscard]] constexpr PropDescriptor<TEntity, TValue>
Prop(TValue TEntity::* ptr, std::string_view name,
     TValue default_value = TValue{}) {
  return PropDescriptor<TEntity, TValue>{.m_ptr = ptr,
                                         .m_name = name,
                                         .m_default = default_value,
                                         .m_label = {},
                                         .m_tooltip = {}};
}

template <typename... TProps>
[[nodiscard]] constexpr auto Props(TProps&&... descriptors) {
  return std::make_tuple(std::forward<TProps>(descriptors)...);
}

} // namespace hoss

#endif // HOSS_PROPERTY_HPP
