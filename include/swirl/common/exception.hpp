#pragma once

#include <stdexcept>
#include <string>

namespace swirl {

// Used when arguments logically unfit the current circumstance are passed in.
// It implies that some pre-defined attributes do not match between the arguments and the function / object.
// Examples: replacer.remove(num_frames)
class invalid_argument : public std::invalid_argument {
public:
  invalid_argument() : std::invalid_argument("[Swirl][Exception][Invalid argument]") {}

  explicit invalid_argument(const std::string& what_arg)
      : std::invalid_argument("[Swirl][Exception][Invalid argument]\n\t" + what_arg) {}
};

class io_error : public std::runtime_error {
public:
  io_error() : std::runtime_error("[Swirl][Exception][IO error]") {}

  explicit io_error(const std::string& what_arg)
      : std::runtime_error("[Swirl][Exception][IO error]\n\t" + what_arg) {}
};

class runtime_error : public std::runtime_error {
public:
  runtime_error() : std::runtime_error("[Swirl][Exception][Runtime error]") {}

  explicit runtime_error(const std::string& what_arg)
      : std::runtime_error("[Swirl][Exception][Runtime error]\n\t" + what_arg) {}
};

}  // namespace swirl

