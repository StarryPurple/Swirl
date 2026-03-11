#pragma once

#include "swirl/replacer/replacer.hpp"

namespace swirl {

class LruKReplacer {
public:
  LruKReplacer(std::size_t k, std::size_t num_frames);
  ~LruKReplacer();

  void record_access(frame_id_t frame_id, [[maybe_unused]] page_id_t page_id, [[maybe_unused]] AccessType access_type);
  std::optional<frame_id_t> evict();
  void remove(frame_id_t frame_id);
  void pin(frame_id_t frame_id);
  void unpin(frame_id_t frame_id);
  std::size_t size() const;
};


}  // namespace swirl