#pragma once
#include "Command.h"
#include "ShopFacade.h"
#include <string>

class ChangePriceCommand : public Command {
    int productId;
    double newPrice;
public:
    ChangePriceCommand(int id, double price)
        : productId(id), newPrice(price) {}

    std::string execute(ShopFacade& shop) override {
        shop.changePrice(productId, newPrice);
        return "Price changed successfully";
    }
};