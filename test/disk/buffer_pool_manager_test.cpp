#include "swirl/config/default.hpp"
#include "swirl/disk/buffer_pool_manager.hpp"
#include "gtest/gtest.h"

/*
static_assert(swirl::concepts::BufferPoolManager<swirl::BufferPoolManager<swirl::DefaultDiskScheduler,
swirl::DefaultReplacer>>, "BufferPoolManager must satisfy the BufferPoolManager concept");
*/