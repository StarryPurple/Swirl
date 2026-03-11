#include "gtest/gtest.h"
#include "swirl/disk/disk_scheduler.hpp"

static_assert(swirl::concepts::DiskScheduler<swirl::DiskScheduler<swirl::DiskManager>>, "DiskScheduler must satisfy the DiskScheduler concept");