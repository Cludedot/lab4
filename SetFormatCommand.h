#pragma once
#include "Command.h"
#include "ShopFacade.h"

class SetFormatCommand : public Command {
    std::string format;
public:
    explicit SetFormatCommand(std::string fmt) : format(std::move(fmt)) {}

    std::string execute(ShopFacade& shop) override {
        shop.getLogger()->setFormatterFromString(format);
        return "Log format switched to " + format;
    }
};