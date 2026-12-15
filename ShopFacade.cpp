#include "ShopFacade.h"
#include <sstream>
#include <stdexcept>
#include "CourierDelivery.h"
#include "PickupDelivery.h"
#include "PostDelivery.h"
#include "DeliveryProxy.h"
#include "PercentDiscount.h"
#include <iostream>

int ShopFacade::addProduct(const std::string& type, const std::string& name, double price, int qty, double weight) {
    int id = nextProductId++;
    std::unique_ptr<Product> p;
    if (type == "phone") p = phoneFactory.createProduct(id, name, price, qty, weight);
    else if (type == "laptop") p = laptopFactory.createProduct(id, name, price, qty, weight);
    else if (type == "tshirt") p = tshirtFactory.createProduct(id, name, price, qty, weight);
    else if (type == "milk") p = milkFactory.createProduct(id, name, price, qty, weight);
    else throw std::invalid_argument("Unknown product type: " + type);

    warehouse.addProduct(std::move(p));

    if (logger) {
        logger->logEvent(LogEvent("INFO", "USER", "add product " + type + " " + name));
        logger->logEvent(LogEvent("INFO", "WAREHOUSE", "Product " + name + " added, stock=" + std::to_string(qty)));
    }
    return id;
}

std::string ShopFacade::showProducts() const {
    std::ostringstream out;
    out << "=== Warehouse (" << warehouse.size() << "/" << warehouse.getMaxSize() << ") ===\n";
    for (const auto& p : warehouse) {
        out << "[" << p.getCategory() << "] id=" << p.getId() 
            << " name=" << p.getName() 
            << " price=" << p.getPrice().getValue()
            << " qty=" << p.getQuantity().getValue() << "\n";
    }
    if (logger) {
        logger->logEvent(LogEvent("INFO", "USER", "show warehouse"));
    }
    return out.str();
}


void ShopFacade::changePrice(int productId, double newPrice) {
    Product* p = warehouse.findById(productId);
    if (!p) {
        if (logger) logger->logEvent(LogEvent("ERROR", "PRICE", "Product not found: " + std::to_string(productId)));
        throw std::runtime_error("Product not found");
    }
    
    double oldPrice = p->getPrice().getValue();
    p->setPrice(Price(newPrice));
    
    if (logger) {
        std::ostringstream msg;
        msg << p->getName() << ": " << oldPrice << " -> " << newPrice;
        logger->logEvent(LogEvent("INFO", "PRICE", msg.str()));
    }
}

int ShopFacade::createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& lines) {
    
    for (const auto& [pid, qty] : lines) {
        Product* p = warehouse.findById(pid);
        if (!p) {
            if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Product ID not found: " + std::to_string(pid)));
            throw std::runtime_error("Product ID not found: " + std::to_string(pid));
        }
        if (p->getQuantity().getValue() < qty) {
            if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Insufficient stock for product ID: " + std::to_string(pid)));
            throw std::runtime_error("Not enough stock for product ID: " + std::to_string(pid));
        }
    }

    
    Order* order = orderManager.createOrder(customer);

    try {
        
        for (const auto& [pid, qty] : lines) {
            Product* p = warehouse.findById(pid);
            OrderLine line(pid, p->getName(), qty, p->getPrice(), p->getWeight());
            order->addLine(line);
            
            
            p->changeQuantity(-qty);
            
            if (logger) {
                logger->logEvent(LogEvent("INFO", "WAREHOUSE", 
                    "Reserved " + std::to_string(qty) + " units of " + p->getName()));
            }
        }
        
        
        order->setDelivery(std::make_shared<CourierDelivery>(), Price(500.0));
        
        if (logger) {
            logger->logEvent(LogEvent("INFO", "USER", "create order for " + customer));
            logger->logEvent(LogEvent("INFO", "ORDER", "Order #" + std::to_string(order->getId()) + " created, status PENDING"));
        }
        
    } catch (...) {
        
        for (const auto& [pid, qty] : lines) {
            Product* p = warehouse.findById(pid);
            if (p) p->changeQuantity(qty);
        }
        if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Order creation failed, rolling back"));
        orderManager.removeOrder(order->getId()); 
        throw;
    }

    return order->getId();
}

void ShopFacade::payOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) {
        if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Order not found: " + std::to_string(orderId)));
        throw std::runtime_error("Order not found");
    }
    o->pay();
    if (logger) logger->logEvent(LogEvent("INFO", "ORDER", "Order #" + std::to_string(orderId) + " status changed to PAID"));
}

void ShopFacade::shipOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) {
        if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Order not found: " + std::to_string(orderId)));
        throw std::runtime_error("Order not found");
    }
    
    if (o->getStatus() != Order::Status::Paid) {
        if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Order #" + std::to_string(orderId) + " cannot be shipped: payment not confirmed"));
        throw std::runtime_error("Payment not confirmed");
    }

    o->ship();
    if (logger) logger->logEvent(LogEvent("INFO", "ORDER", "Order #" + std::to_string(orderId) + " shipped via courier"));
}

void ShopFacade::cancelOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) {
        if (logger) logger->logEvent(LogEvent("ERROR", "ORDER", "Order not found: " + std::to_string(orderId)));
        throw std::runtime_error("Order not found");
    }
    
    
    for (const auto& line : o->getLines()) {
        Product* p = warehouse.findById(line.getProductId());
        if (p) p->changeQuantity(line.getQuantity()); 
    }
    o->cancel();
    
    if (logger) {
        logger->logEvent(LogEvent("INFO", "USER", "cancel order #" + std::to_string(orderId)));
        logger->logEvent(LogEvent("INFO", "ORDER", "Order #" + std::to_string(orderId) + " cancelled"));
    }
}

std::string ShopFacade::showStatistics() const {
    std::ostringstream out;
    out << "Gross Turnover: " << orderManager.getGrossTurnover().getValue() << "\n";
    out << "Refunds: " << orderManager.getRefunds().getValue() << "\n";
    out << "Net Turnover: " << orderManager.getTurnover().getValue() << "\n";
    out << "Unique Customers: " << orderManager.getUniqueCustomers() << "\n";
    
    if (logger) {
        logger->logEvent(LogEvent("INFO", "USER", "show statistics"));
    }
    return out.str();
}