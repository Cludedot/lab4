#pragma once
#include "InputHandler.h"
#include "AddProductCommand.h"
#include "ShowProductsCommand.h"
#include "ChangePriceCommand.h"   // <--- ДОБАВЬТЕ ЭТУ СТРОКУ
#include <stdexcept>

class ProductCommandHandler : public InputHandler {
public:
    std::unique_ptr<Command> handle(const std::vector<std::string>& t) override {
        if (t[0] == "add") {
            if (t.size() < 6) throw std::invalid_argument("Usage: add <type> <name> <price> <qty> <weight>");
            return std::make_unique<AddProductCommand>(
                t[1], t[2], std::stod(t[3]), std::stoi(t[4]), std::stod(t[5])
            );
        }
        if (t[0] == "show" && t.size() > 1 && t[1] == "products") {
            return std::make_unique<ShowProductsCommand>();
        }
        // НОВАЯ ВЕТКА ДЛЯ ИЗМЕНЕНИЯ ЦЕНЫ:
        if (t[0] == "change" && t.size() >= 4 && t[1] == "price") {
            int id = std::stoi(t[2]);
            double newPrice = std::stod(t[3]);
            return std::make_unique<ChangePriceCommand>(id, newPrice);
        }
        // Если не наша команда — передаем дальше
        return passToNext(t);
    }
};