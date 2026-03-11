#pragma once

#include <concepts>
#include <iterator>

namespace swirl {

// This requires ++iter, iter++, *iter, ==, !=.
// Also, *iter should *exactly* have the type Ref, not a reference to Ref or a
// proxy that can be converted to Ref.
template <typename Iter, typename Ref>
concept ForwardIterator = std::forward_iterator<Iter> &&
                          std::same_as<std::iter_reference_t<Iter>, Ref>;
} // namespace swirl