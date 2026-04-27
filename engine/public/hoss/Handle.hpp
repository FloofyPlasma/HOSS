#ifndef HOSS_HANDLE_HPP
#define HOSS_HANDLE_HPP

#include <cstdint>
#include <limits>
namespace hoss {
template <typename T> struct Handle {
  static constexpr std::uint32_t INVALID_INDEX =
      std::numeric_limits<std::uint32_t>::max();
  static constexpr std::uint32_t INVALID_GENERATION = 0;

  std::uint32_t index = INVALID_INDEX;
  std::uint32_t generation = INVALID_GENERATION;

  [[nodiscard]] bool IsAssigned() const { return index != INVALID_INDEX; }

  static Handle Null() { return {}; }

  bool operator==(const Handle&) const = default;
  bool operator!=(const Handle&) const = default;
};

} // namespace hoss

#endif // HOSS_HANDLE_HPP
