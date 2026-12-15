#pragma once
#include "Command.h"
#include "ShopFacade.h"

class SetLoggerCommand : public Command {
    std::string type, file;
public:
    SetLoggerCommand(std::string t, std::string f) : type(std::move(t)), file(std::move(f)) {}
    
    std::string execute(ShopFacade& shop) override {
        shop.getLogger()->setLoggerFromString(type, file);
        return "Logger switched to " + type;
    }
};