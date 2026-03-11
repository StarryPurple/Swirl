#pragma once

#include <cstdint>
#include <limits>
#include <compare>

namespace swirl {

struct page_id_t {
  std::uint32_t value;

  static constexpr page_id_t Invalid() {
    return page_id_t{std::numeric_limits<std::uint32_t>::max()};
  }

  bool is_valid() const { return *this != Invalid(); }
  std::strong_ordering operator<=>(const page_id_t&) const = default;
};

struct frame_id_t {
  std::uint32_t value;

  static constexpr frame_id_t Invalid() {
    return frame_id_t{std::numeric_limits<std::uint32_t>::max()};
  }

  bool is_valid() const { return *this != Invalid(); }
  std::strong_ordering operator<=>(const frame_id_t&) const = default;
};

}  // namespace swirl

