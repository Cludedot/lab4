#pragma once
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include <sstream>
#include <stdexcept>
#include <iostream>

#include "Warehouse.h"
#include "OrderManager.h"
#include "LoggingProxy.h"
#include "LogEvent.h"
#include "Price.h"
#include "ElectronicsFactory.h"
#include "ClothingFactory.h"
#include "FoodFactory.h"

class ShopFacade {
private:
    Warehouse& warehouse;
    OrderManager& orderManager;
    std::shared_ptr<LoggingProxy> logger;
    int nextProductId = 100;

    ElectronicsFactory phoneFactory;
    ElectronicsFactory laptopFactory;
    ClothingFactory tshirtFactory;
    FoodFactory milkFactory;

public:
    ShopFacade(Warehouse& wh, OrderManager& om, std::shared_ptr<LoggingProxy> log)
        : warehouse(wh), orderManager(om), logger(log),
          phoneFactory(ElectronicsFactory::Type::Smartphone),
          laptopFactory(ElectronicsFactory::Type::Laptop),
          tshirtFactory(ClothingFactory::Type::TShirt),
          milkFactory(FoodFactory::Type::Milk) {}

    std::shared_ptr<LoggingProxy> getLogger() const { return logger; }

    
    int addProduct(const std::string& type, const std::string& name,
                   double price, int qty, double weight);
    std::string showProducts() const;
    void changePrice(int productId, double newPrice);
    int createOrder(const std::string& customer,
                    const std::vector<std::pair<int, int>>& lines);
    void payOrder(int orderId);
    void shipOrder(int orderId);
    void cancelOrder(int orderId);
    std::string showStatistics() const;
    
}; 