#pragma once

#include "atlas/concurrency/future.hpp"
#include "atlas/concurrency/channel.hpp"
#include "atlas/container/vector.hpp"
#include "atlas/memory/memory.hpp"
#include "swirl/common/util.hpp"
#include "swirl/disk/disk_manager.hpp"

namespace swirl {

namespace concepts {
/**
 * The working progress of a disk scheduler:
 * - Write a request.
 * - Schedule a request with schedule(Request) and get a future<Result>.
 * - Wait for the future to be ready. This shall imply that the request has been
 * completed.
 * - Get the result. You can let this result convey some information, like
 * whether the request is successful or not.
 */
template <typename DS>
concept DiskScheduler = requires(DS ds) {
  typename DS::Result;
  typename DS::Request;
  requires requires(DS::Request request) {
    {
      ds.schedule(request)
    } -> std::same_as<atlas::future<typename DS::Result>>;
  };
};

} // namespace concepts

// The default implementation of a disk scheduler.
template <concepts::DiskManager DiskManager>
class DiskScheduler {
public:
  DiskScheduler(std::size_t num_threads,
                atlas::unique_ptr<DiskManager> disk_manager);
  ~DiskScheduler();
  SWIRL_DISABLE_COPY(DiskScheduler);
  SWIRL_DISABLE_MOVE(DiskScheduler);

  struct Request {
    /* Define the request type. */
  };
  using Result = void; // You may change that.

  atlas::future<Result> schedule(Request request);

private:
  const std::size_t num_threads_;
  atlas::vector<atlas::channel<std::optional<Request>>> channels_;
};

} // namespace swirl
