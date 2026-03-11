#pragma once

#include <exception>
#include <format>
#include <iostream>
#include <string>

namespace swirl {

class unimplemented_error : public std::exception {
public:
  explicit unimplemented_error(const char* msg) : msg_("[Swirl][Unimplemented] ") { msg_ += msg; }
  explicit unimplemented_error(const std::string& msg) : msg_("[Swirl][Unimplemented] ") { msg_ += msg; }

  const char* what() const noexcept override { return msg_.c_str(); }

private:
  std::string msg_;
};

namespace detail {
template <typename... Args>
void debug_print(std::format_string<Args...> fmt, Args&&... args) {
  std::string message =
      std::format("[Swirl][Debug]\n\t{}", std::vformat(fmt.get(), std::make_format_args(args...)));
  std::cerr << message << std::endl;
}
}  // namespace detail

}  // namespace swirl

#define SWIRL_DISABLE_COPY(Type) \
  Type(const Type&) = delete;    \
  Type& operator=(const Type&) = delete

#define SWIRL_DISABLE_MOVE(Type) \
  Type(Type&&) = delete;         \
  Type& operator=(Type&&) = delete

#define SWIRL_DEFAULT_MOVE(Type) \
  Type(Type&&) = default;        \
  Type& operator=(Type&&) = default

#define SWIRL_DEFAULT_COPY(Type) \
  Type(const Type&) = default;   \
  Type& operator=(const Type&) = default

#define SWIRL_UNIMPLEMENTED(message) \
  throw ::swirl::unimplemented_error(message)

#define SWIRL_UNIMPLEMENTED_FUNCTION(message)                                        \
  SWIRL_UNIMPLEMENTED(std::string("[Function] ") + (message) + "\n\t" + __PRETTY_FUNCTION__)

#ifndef NDEBUG
// Only works in debug mode.
#define SWIRL_DEBUGF(format, ...) ::swirl::detail::debug_print((format), ##__VA_ARGS__)
#else
#define SWIRL_DEBUGF(format, ...) ((void)0)
#endif

