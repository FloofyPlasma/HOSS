#ifndef HOSS_PROPERTY_HPP
#define HOSS_PROPERTY_HPP

#include <magic_enum/magic_enum.hpp>
#include <string_view>
#include <tuple>

namespace hoss {

template <typename TEntity, typename TValue> struct PropDescriptor {
  using EntityType = TEntity;
  using ValueType = TValue;
  using IsEnum = std::is_enum<TValue>;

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

  [[nodiscard]] static constexpr auto EnumNames()
    requires std::is_enum_v<TValue>
  {
    return magic_enum::enum_names<TValue>();
  }

  [[nodiscard]] static constexpr auto EnumValues()
    requires std::is_enum_v<TValue>
  {
    return magic_enum::enum_values<TValue>();
  }

  [[nodiscard]] std::string_view GetEnumName(const TEntity& entity) const
    requires std::is_enum_v<TValue>
  {
    return magic_enum::enum_name(Get(entity));
  }

  [[nodiscard]] bool SetByName(TEntity& entity, std::string_view name) const
    requires std::is_enum_v<TValue>
  {
    auto value = magic_enum::enum_cast<TValue>(name);
    if (!value.has_value())
      return false;
    Set(entity, *value);
    return true;
  }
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
