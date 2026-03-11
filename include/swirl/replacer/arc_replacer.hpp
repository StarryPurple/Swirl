#pragma once

#include "swirl/replacer/replacer.hpp"

namespace swirl {

class ArcReplacer {
public:
    ArcReplacer(std::size_t num_frames);
    ~ArcReplacer();

    void record_access(frame_id_t frame_id, page_id_t page_id, [[maybe_unused]] AccessType access_type);
    std::optional<frame_id_t> evict();
    void remove(frame_id_t frame_id);
    void pin(frame_id_t frame_id);
    void unpin(frame_id_t frame_id);
    std::size_t size() const;
private:

};

}  // namespace swirl