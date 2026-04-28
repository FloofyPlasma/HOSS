#ifndef HOSS_PROPERTIES_HPP
#define HOSS_PROPERTIES_HPP

#include <hoss/Property.hpp>

#include <tuple>
#include <type_traits>

namespace hoss {
namespace detail {
template <typename T, typename = void>
struct HasProperties : std::false_type {};

template <typename T>
struct HasProperties<T, std::void_t<decltype(T::PROPERTIES)>> : std::true_type {
};

template <typename T, typename = void>
struct HasParentType : std::false_type {};

template <typename T>
struct HasParentType<T, std::void_t<typename T::ParentType>> : std::true_type {
};

template <typename T> constexpr auto CollectImpl();

template <typename T> constexpr auto CollectSelf() {
  if constexpr (HasProperties<T>::value)
    return T::PROPERTIES;
  else
    return std::make_tuple();
}

template <typename T> constexpr auto CollectImpl() {
  if constexpr (HasParentType<T>::value) {
    return std::tuple_cat(CollectImpl<typename T::ParentType>(),
                          CollectSelf<T>());
  } else {
    return CollectSelf<T>();
  }
}
} // namespace detail

template <typename T> [[nodiscard]] constexpr auto CollectProperties() {
  return detail::CollectImpl<T>();
}

template <typename TEntity, typename Fn>
constexpr void ForEachProperty(Fn&& fn) {
  constexpr auto ALL = CollectProperties<TEntity>();
  std::apply([&fn](const auto&... descriptors) { (fn(descriptors), ...); },
             ALL);
}

template <typename TEntity, typename Fn>
constexpr void ForEachPropertyOf(const TEntity& entity, Fn&& fn) {
  ForEachProperty<TEntity>(
      [&](const auto& descriptor) { fn(descriptor, descriptor.Get(entity)); });
}

template <typename TEntity> constexpr void ResetToDefaults(TEntity& entity) {
  ForEachProperty<TEntity>(
      [&](const auto& descriptor) { descriptor.ResetToDefault(entity); });
}

} // namespace hoss

#endif
