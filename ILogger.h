#pragma once
#include "LogEvent.h"
#include "ILogFormatter.h"
#include <memory>
#include <string>

class ILogger {
public:
    virtual ~ILogger() = default;
    // Каждый логгер сам решает, как и куда писать отформатированную строку
    virtual void log(const std::string& formattedMessage) = 0;
};