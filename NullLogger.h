#pragma once
#include "ILogger.h"

class NullLogger : public ILogger {
public:
    void log(const std::string&) override {
        // Ничего не делает
    }
};