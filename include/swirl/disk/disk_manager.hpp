#pragma once

#include <concepts>
#include <filesystem>

#include "swirl/common/common.hpp"
#include "swirl/disk/page.hpp"
#include "swirl/common/util.hpp"

namespace swirl {

namespace concepts {
// Manages a page-aligned-and-divided file across its lifetime.
// (Open file at construction, close file at destruction.)
// At construction, you can choose to throw swirl::io_error if the file cannot
// be opened.
// No exception shall be thrown once successfully constructed. (This
// assumption is made to simplify the implementation of the disk manager.)
template <typename DM>
concept DiskManager =
    std::constructible_from<
        DM, const std::filesystem::path&> && // { DM(path) } -> std::same_as<DM>
    requires(DM dm, page_id_t page_id, Page& page, const Page& cpage) {
      { dm.read_page(page, page_id) } -> std::same_as<void>;
      { dm.write_page(cpage, page_id) } -> std::same_as<void>;
    };
} // namespace concepts

class DiskManager {
public:
  DiskManager(const std::filesystem::path& path);
  ~DiskManager();
  SWIRL_DISABLE_COPY(DiskManager);
  SWIRL_DISABLE_MOVE(DiskManager);

  void read_page(Page& page, page_id_t page_id);
  void write_page(const Page& page, page_id_t page_id);
};

} // namespace swirl
