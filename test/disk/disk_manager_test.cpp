#include "gtest/gtest.h"
#include "swirl/disk/disk_manager.hpp"

static_assert(swirl::concepts::DiskManager<swirl::DiskManager>, "DiskManager must satisfy the DiskManager concept");
