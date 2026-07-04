#pragma once
#include <stdexcept>
#include <string>

// A dedicated exception type for database-layer failures (failed prepares,
// open failures, etc). Kept separate from generic std::runtime_error so
// callers can distinguish "the database misbehaved" from other error paths
// if they ever need to.
class DatabaseException : public std::runtime_error {
public:
    explicit DatabaseException(const std::string& msg) : std::runtime_error(msg) {}
};
