#pragma once

#include "atlas/container/array.hpp"

namespace swirl {

static constexpr std::size_t kPageSize = 8192;

// With only basic data buffer.
// This is the logic page defined for the buffer pool manager, so it is not
// essentially 4KB sized (yet recommended 4KB aligned) as the physical page size
// that the disk / operating system implies.
struct Page {
  atlas::array<std::byte, kPageSize> data;

  std::byte* bytes() { return data.data(); }
  const std::byte* bytes() const { return data.data(); }
};

} // namespace swirl