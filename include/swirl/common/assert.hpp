#pragma once

#include <cstdlib>
#include <format>
#include <iostream>
#include <string_view>

namespace swirl {

inline void AssertFail(std::string_view expr,
                       std::string_view file,
                       int line,
                       std::string_view message) {
  std::cerr << "[Swirl][Assertion failure]\n\t" << expr << " at " << file << ":" << line;
  if (!message.empty()) {
    std::cerr << " - " << message;
  }
  std::cerr << std::endl;
  std::abort();
}

template <class... Args>
inline void AssertFormatted(bool expr,
                            std::string_view expr_str,
                            std::string_view file,
                            int line,
                            std::string_view fmt,
                            Args&&... args) {
  if (!expr) {
    auto msg = std::vformat(fmt, std::make_format_args(args...));
    AssertFail(expr_str, file, line, msg);
  }
}

// same as atlas::Debugf... Nevermind it.
template <class... Args>
inline void Debugf(std::string_view fmt, Args&&... args) {
  auto msg = std::vformat(fmt, std::make_format_args(args...));
  std::clog << msg << std::endl;
}

}  // namespace swirl

#define SWIRL_ASSERT(expr, fmt, ...)                                                                  \
  do {                                                                                                \
    ::swirl::AssertFormatted((expr), #expr, __FILE__, __LINE__, (fmt), ##__VA_ARGS__);                \
  } while (false)

#define SWIRL_DEBUG(fmt, ...)                                                                         \
  do {                                                                                                \
    ::swirl::Debugf((fmt), ##__VA_ARGS__);                                                            \
  } while (false)

