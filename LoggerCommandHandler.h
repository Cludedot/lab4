#pragma once
#include "InputHandler.h"
#include "ShopFacade.h"
#include "SetLoggerCommand.h"
#include "SetFormatCommand.h"

class LoggerCommandHandler : public InputHandler {
public:
    std::unique_ptr<Command> handle(const std::vector<std::string>& t) override {
        if (t[0] == "set_logger") {
            return std::make_unique<SetLoggerCommand>(t[1], t.size() > 2 ? t[2] : "");
        }
        if (t[0] == "set_format") {
            return std::make_unique<SetFormatCommand>(t[1]);
        }
        return passToNext(t);
    }
};