#include "gtest/gtest.h"
#include "swirl/replacer/lru_k_replacer.hpp"

static_assert(swirl::concepts::Replacer<swirl::LruKReplacer>, "LruKReplacer must satisfy the Replacer concept");

TEST(LruKReplacerTest, Basic) {
  swirl::LruKReplacer replacer(10, 10);
  EXPECT_EQ(replacer.size(), 0);
}