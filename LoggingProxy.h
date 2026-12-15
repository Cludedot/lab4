#pragma once
#include "ILogger.h"
#include "TextFormatter.h"
#include "JsonFormatter.h"
#include "CsvFormatter.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "NullLogger.h"
#include <iostream>

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger;
    std::unique_ptr<ILogFormatter> formatter;

public:
    LoggingProxy() 
        : currentLogger(std::make_unique<ConsoleLogger>()),
          formatter(std::make_unique<TextFormatter>()) {}

    
    void setLogger(std::unique_ptr<ILogger> logger) {
        currentLogger = std::move(logger);
    }
    void setLoggerFromString(const std::string& type, const std::string& filename = "") {
        if (type == "console") setLogger(std::make_unique<ConsoleLogger>());
        else if (type == "file") setLogger(std::make_unique<FileLogger>(filename));
        else if (type == "null") setLogger(std::make_unique<NullLogger>());
        else throw std::invalid_argument("Unknown logger type");
    }

    
    void setFormatter(std::unique_ptr<ILogFormatter> fmt) {
        formatter = std::move(fmt);
    }
    void setFormatterFromString(const std::string& type) {
        if (type == "text") setFormatter(std::make_unique<TextFormatter>());
        else if (type == "json") setFormatter(std::make_unique<JsonFormatter>());
        else if (type == "csv") setFormatter(std::make_unique<CsvFormatter>());
        else throw std::invalid_argument("Unknown formatter type");
    }

    
    void logEvent(const LogEvent& event) {
        std::string formatted = formatter->format(event);
        currentLogger->log(formatted);
    }

    
    void log(const std::string& msg) override {
        logEvent(LogEvent("INFO", "SYSTEM", msg));
    }
};