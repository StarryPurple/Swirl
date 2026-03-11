#pragma once

#include <concepts>
#include <optional>

#include "atlas/container/vector.hpp"
#include "swirl/storage/iterator.hpp"

namespace swirl {

template <typename S, typename Ref, typename ConstRef>
concept ForwardIterableWithConstIterator = requires(S& s, const S& cs) {
  typename S::iterator;
  typename S::const_iterator;

  { s.begin() } -> std::same_as<typename S::iterator>;
  { s.end() } -> std::same_as<typename S::iterator>;
  { cs.cbegin() } -> std::same_as<typename S::const_iterator>;
  { cs.cend() } -> std::same_as<typename S::const_iterator>;

  requires ForwardIterator<typename S::iterator, Ref>;
  requires ForwardIterator<typename S::const_iterator, ConstRef>;
};

template <typename S, typename K, typename V>
concept KVStorage = requires(S s, K k, V v) {
  { s.get(k) } -> std::same_as<std::optional<V>>;
  { s.put(k, v) } -> std::same_as<bool>; // ???
  { s.remove(k) } -> std::same_as<bool>; // whether the key exists before removal
};

template <typename S, typename K, typename V>
concept IterableKVStorage =
    KVStorage<S, K, V> &&
    ForwardIterableWithConstIterator<S, std::pair<const K, V>&,
                                     const std::pair<const K, V>&>;

template <typename S, typename K, typename V>
concept MultiKVStorage = requires(S s, K k, V v) {
  { s.get(k) } -> std::same_as<atlas::vector<V>>;
  { s.put(k, v) } -> std::same_as<bool>; // ???
  { s.remove(k, v) } -> std::same_as<bool>; // whether the key-value pair exists before removal
};

template <typename S, typename K, typename V>
concept IterableMultiKVStorage =
    MultiKVStorage<S, K, V> &&
    ForwardIterableWithConstIterator<S, std::pair<const K, V>&,
                                     const std::pair<const K, V>&>;

} // namespace swirl