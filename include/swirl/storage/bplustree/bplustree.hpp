#pragma once

#include "swirl/common/common.hpp"
#include "swirl/common/util.hpp"
#include "swirl/disk/buffer_pool_manager.hpp"
#include "swirl/storage/storage.hpp"
#include <array>

namespace swirl {

enum class BPlusTreePageType {
  Data,
  Index,
  Leaf,
  Internal,
};

struct BPlusTreePageHeader {
  BPlusTreePageType page_type;
  page_id_t page_id;
};

// A multimap-like B-plus tree.
template <typename K, typename V, concepts::BufferPoolManager BufferPoolManager, typename KComparator = std::less<K>,
          typename VComparator = std::less<V>> requires std::is_trivially_copyable_v<K> && std::is_trivially_copyable_v<V>
class BPlusTree {
public:
  BPlusTree();
  ~BPlusTree();
  SWIRL_DISABLE_COPY(BPlusTree);
  SWIRL_DISABLE_MOVE(BPlusTree);

  void insert(const K& key, const V& value);
  void remove(const K& key);
  void search(const K& key);

private:
  BufferPoolManager* buffer_pool_manager_;
};

} // namespace swirl
