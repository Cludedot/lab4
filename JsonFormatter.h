#pragma once
#include "ILogFormatter.h"
#include <sstream>

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override {
        std::ostringstream ss;
        ss << "{\"timestamp\":\"" << event.timestamp 
           << "\", \"level\":\"" << event.level 
           << "\", \"source\":\"" << event.source 
           << "\", \"message\":\"" << event.message << "\"}";
        return ss.str();
    }
};