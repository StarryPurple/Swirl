#pragma once

#include "swirl/disk/buffer_pool_manager.hpp"
#include "swirl/disk/disk_manager.hpp"
#include "swirl/disk/disk_scheduler.hpp"
#include "swirl/replacer/arc_replacer.hpp"
#include "swirl/storage/bplustree/bplustree.hpp"

namespace swirl {
using DefaultDiskManager = DiskManager;
using DefaultDiskScheduler = DiskScheduler<DiskManager>;
using DefaultReplacer = ArcReplacer;
using DefaultBufferPoolManager = BufferPoolManager<DefaultDiskScheduler, DefaultReplacer>;
} // namespace swirl