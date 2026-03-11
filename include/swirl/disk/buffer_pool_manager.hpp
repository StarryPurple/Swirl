#pragma once

#include "atlas/memory/memory.hpp"
#include "swirl/common/common.hpp"
#include "swirl/common/util.hpp"
#include "swirl/disk/disk_scheduler.hpp"
#include "swirl/replacer/replacer.hpp"

#ifdef SWIRL_ENABLE_TEST
#include "swirl/disk/disk_manager.hpp"
#include "swirl/replacer/arc_replacer.hpp"
#endif

namespace swirl {

namespace concepts {
template <typename BPM>
concept BufferPoolManager = requires(BPM bpm, page_id_t page_id, AccessType access_type) {
  typename BPM::Reader; // ReadPageGuard in BusTub
  typename BPM::Writer; // WritePageGuard in BusTub

  { bpm.size() } -> std::same_as<std::size_t>;
  { bpm.alloc_page() } -> std::same_as<page_id_t>;
  { bpm.dealloc_page(page_id) } -> std::same_as<bool>;
  { bpm.try_acquire_writer(page_id, access_type) } -> std::same_as<std::optional<typename BPM::Writer>>;
  { bpm.try_acquire_reader(page_id, access_type) } -> std::same_as<std::optional<typename BPM::Reader>>;
  {
    // block until the writer is acquired
    bpm.acquire_writer(page_id, access_type)
  } -> std::same_as<typename BPM::Writer>;
  {
    // block until the reader is acquired
    bpm.acquire_reader(page_id, access_type)
  } -> std::same_as<typename BPM::Reader>;

  requires requires(BPM::Reader reader, const BPM::Reader const_reader) {
    { const_reader.page_id() } -> std::same_as<page_id_t>;
    { const_reader.is_dirty() } -> std::same_as<bool>;
    { reader.flush() } -> std::same_as<void>;
    { reader.drop() } -> std::same_as<void>;
    { const_reader.template data_as<void>() } -> std::same_as<const void*>;
  };

  requires requires(BPM::Writer writer, const BPM::Writer const_writer) {
    { const_writer.page_id() } -> std::same_as<page_id_t>;
    { const_writer.is_dirty() } -> std::same_as<bool>;
    { writer.flush() } -> std::same_as<void>;
    { writer.drop() } -> std::same_as<void>;
    { const_writer.template data_as<void>() } -> std::same_as<const void*>;
    { writer.template data_as_mut<void>() } -> std::same_as<void*>;
  };
};
} // namespace concepts

template <concepts::DiskScheduler DiskScheduler, concepts::Replacer Replacer> class BufferPoolManager {
public:
  BufferPoolManager(std::size_t num_frames, atlas::unique_ptr<DiskScheduler> disk_scheduler,
                    atlas::unique_ptr<Replacer> replacer);
  ~BufferPoolManager();
  SWIRL_DISABLE_COPY(BufferPoolManager);
  SWIRL_DISABLE_MOVE(BufferPoolManager);

  struct Buffer; // FrameHeader in BusTub
  struct Writer; // WritePageGuard in BusTub
  struct Reader; // ReadPageGuard in BusTub

  /* Or you can use the following approach:
  template <bool IsWriter> struct Visitor;
  using Reader = Visitor<false>; // ReadPageGuard in BusTub
  using Writer = Visitor<true>; // WritePageGuard in BusTub
  */

  std::size_t size() const;
  page_id_t alloc_page();
  bool dealloc_page(page_id_t page_id);
  std::optional<Writer> try_acquire_writer(page_id_t page_id,
                                           [[maybe_unused]] AccessType access_type = AccessType::Unknown);
  std::optional<Reader> try_acquire_reader(page_id_t page_id,
                                           [[maybe_unused]] AccessType access_type = AccessType::Unknown);
  Writer acquire_writer(page_id_t page_id, [[maybe_unused]] AccessType access_type = AccessType::Unknown);
  Reader acquire_reader(page_id_t page_id, [[maybe_unused]] AccessType access_type = AccessType::Unknown);

#ifdef SWIRL_ENABLE_TEST
  std::optional<std::size_t> test_get_pin_count(page_id_t page_id);
#endif

private:
  atlas::unique_ptr<DiskScheduler> disk_scheduler_;
  atlas::unique_ptr<Replacer> replacer_;
};

#ifdef SWIRL_ENABLE_TEST
/*
static_assert(
    concepts::BufferPoolManager<
        BufferPoolManager<DiskScheduler<DiskManager>, ArcReplacer>>,
    "BufferPoolManager must satisfy the BufferPoolManager concept");
*/
#endif

} // namespace swirl