#pragma once

namespace swirl {

// Placeholder for a log manager responsible for managing
// write-ahead logs, snapshots, or other persistent logging
// facilities used by the storage engine.
class LogManager {
public:
    LogManager();
    ~LogManager();

    LogManager(const LogManager&) = delete;
    LogManager& operator=(const LogManager&) = delete;

    // Add logging interfaces here.
};

}  // namespace swirl

