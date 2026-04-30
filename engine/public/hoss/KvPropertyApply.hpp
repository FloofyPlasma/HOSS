#ifndef HOSS_KVPROPERTYAPPLY_HPP
#define HOSS_KVPROPERTYAPPLY_HPP

#include <hoss/Keyvalues.hpp>
#include <hoss/Properties.hpp>

#include <charconv>
#include <magic_enum/magic_enum.hpp>
#include <optional>
#include <spdlog/spdlog.h>
#include <string_view>
#include <type_traits>

namespace hoss {

template <typename TValue>
[[nodiscard]] static std::optional<TValue>
KvConvert(std::string_view str, std::string_view prop_name) {
  if constexpr (std::is_same_v<TValue, float>) {
    float v = 0.f;
    auto [p, ec] = std::from_chars(str.data(), str.data() + str.size(), v);
    if (ec != std::errc{}) {
      spdlog::warn("KV: '{}' = '{}' — cannot convert to float", prop_name, str);
      return std::nullopt;
    }
    return v;
  } else if constexpr (std::is_same_v<TValue, int>) {
    int v = 0;
    auto [p, ec] = std::from_chars(str.data(), str.data() + str.size(), v);
    if (ec != std::errc{}) {
      spdlog::warn("KV: '{}' = '{}' — cannot convert to int", prop_name, str);
      return std::nullopt;
    }
    return v;
  } else if constexpr (std::is_same_v<TValue, bool>) {
    if (str == "true" || str == "1")
      return true;
    if (str == "false" || str == "0")
      return false;
    spdlog::warn("KV: '{}' = '{}' — expected true/false/1/0", prop_name, str);
    return std::nullopt;
  } else if constexpr (std::is_same_v<TValue, std::string>) {
    return std::string(str);
  } else if constexpr (std::is_enum_v<TValue>) {
    auto v = magic_enum::enum_cast<TValue>(str);
    if (!v.has_value()) {
      spdlog::warn("KV: '{}' = '{}' — not a valid enumerator of {}", prop_name,
                   str, magic_enum::enum_type_name<TValue>());
      return std::nullopt;
    }
    return *v;
  } else if constexpr (std::is_same_v<TValue, Handle<Entity>>) {
    return std::nullopt;
  } else {
    spdlog::warn("KV: '{}' — unsupported type for KV conversion", prop_name);
    return std::nullopt;
  }
}

template <typename TEntity>
void ApplyKvPropertiesPass1(TEntity& entity, const kv::KvNode& node) {
  const auto targetname = node.Get("targetname");
  if (!targetname.empty())
    entity.SetTargetName(targetname);

  ForEachProperty<TEntity>([&](const auto& prop) {
    using Val = typename std::decay_t<decltype(prop)>::ValueType;

    if constexpr (std::is_same_v<Val, Handle<Entity>>)
      return;

    const auto str = node.Get(prop.GetName());
    if (str.empty())
      return;

    auto value = KvConvert<Val>(str, prop.GetName());
    if (value.has_value())
      prop.Set(entity, *value);
  });
}

template <typename TEntity>
void ApplyKvPropertiesPass2(
    TEntity& entity, const kv::KvNode& node,
    const std::unordered_map<std::string, Handle<Entity>>& nameMap) {
  ForEachProperty<TEntity>([&](const auto& prop) {
    using Val = typename std::decay_t<decltype(prop)>::ValueType;

    if constexpr (!std::is_same_v<Val, Handle<Entity>>)
      return;

    const auto str = node.Get(prop.GetName());
    if (str.empty())
      return;

    auto it = nameMap.find(std::string(str));
    if (it == nameMap.end()) {
      spdlog::warn("KV: '{}' references unknown targetname '{}'",
                   prop.GetName(), str);
      return;
    }

    prop.Set(entity, it->second);
  });
}

} // namespace hoss

#endif // HOSS_KVPROPERTYAPPLY_HPP
