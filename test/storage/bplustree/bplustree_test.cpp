#include "swirl/config/default.hpp"
#include "swirl/storage/bplustree/bplustree.hpp"
#include "gtest/gtest.h"

/*
static_assert(
    KVStorage<swirl::BPlusTree<std::array<char, 64>, int, swirl::DefaultBufferPoolManager>, std::array<char, 64>, int>,
    "BPlusTree must satisfy the KVStorage concept");

TEST(BPlusTreeTest, Basic) {
  swirl::BPlusTree<std::array<char, 64>, int, swirl::DefaultBufferPoolManager> bpt;
  EXPECT_EQ(bpt.size(), 0);
}
*/