#include "gtest/gtest.h"
#include "swirl/replacer/arc_replacer.hpp"

static_assert(swirl::concepts::Replacer<swirl::ArcReplacer>, "ArcReplacer must satisfy the Replacer concept");

TEST(ArcReplacerTest, Basic) {
  swirl::ArcReplacer replacer(10);
  EXPECT_EQ(replacer.size(), 0);
}