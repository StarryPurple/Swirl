#pragma once

#include <optional>

#include "swirl/common/common.hpp"

namespace swirl {

enum class AccessType { Unknown = 0, Lookup, Scan, Index };

namespace concepts {
/**
 * A replacer is a data structure that is used to manage the frames in the
 * buffer pool. Initially it is empty. Accessing records might cause frames to
 * be added to the replacer. Evicting frames might cause frames to be removed
 * from the replacer.
 */
template <typename R>
concept Replacer = requires(R r, frame_id_t frame_id, page_id_t page_id,
                            AccessType access_type) {
  // When a frame not in replacer is accessed, it is added to the replacer.
  // Newly added frames should logically be set to pinned (since you're
  // currently accessing it). (Of course, you can set it unpinned by default and
  // pin it later.) When a frame in replacer is accessed, you shall update its
  // access status.
  { r.record_access(frame_id, page_id, access_type) } -> std::same_as<void>;

  // Evict an *unpinned* frame in the replacer.
  // If no frame can be evicted, return std::nullopt.
  { r.evict() } -> std::same_as<std::optional<frame_id_t>>;

  // Forcefully remove a frame from the replacer.
  // This shall only be used to remove a frame that is not in the replacer.
  // Logically, this frame id shall appear inside this replacer. (You might want
  // to throw an exception if this logic is violated.)
  { r.remove(frame_id) } -> std::same_as<void>;

  // If you choose to always unpin a frame before removing it, you can assume
  // that pinned frames can neither be evicted nor removed.
  // This may help you to avoid dangling proxies to deleted pages.

  // Can be called even if the frame is already pinned.
  { r.pin(frame_id) } -> std::same_as<void>;

  // Can be called even if the frame is not pinned.
  { r.unpin(frame_id) } -> std::same_as<void>;

  // Returns the number of *evictable* frames in the replacer.
  { r.size() } -> std::same_as<std::size_t>;
};
} // namespace concepts
} // namespace swirl