#pragma once
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>

struct LogEvent {
    std::string timestamp;
    std::string level;    // INFO, ERROR, ALERT...
    std::string source;   // USER, ORDER, PRICE, WAREHOUSE
    std::string message;

    LogEvent(std::string lvl, std::string src, std::string msg)
        : level(std::move(lvl)), source(std::move(src)), message(std::move(msg)) {
        timestamp = getCurrentTimestamp();
    }

    static std::string getCurrentTimestamp() {
        std::time_t now = std::time(nullptr);
        std::tm* local = std::localtime(&now);
        std::ostringstream ss;
        ss << std::put_time(local, "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
};