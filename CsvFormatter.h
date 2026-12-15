#pragma once
#include "ILogFormatter.h"
#include <sstream>

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override {
        std::ostringstream ss;
        ss << event.timestamp << ";" << event.level << ";" 
           << event.source << ";" << event.message;
        return ss.str();
    }
};