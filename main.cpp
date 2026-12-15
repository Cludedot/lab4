#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <memory>
#include <windows.h> 


#include "Warehouse.h"
#include "OrderManager.h"
#include "LoggingProxy.h"
#include "ShopFacade.h"


#include "ProductCommandHandler.h"
#include "OrderCommandHandler.h"
#include "InfoCommandHandler.h"
#include "LoggerCommandHandler.h"


static std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string word;
    while (ss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

int main() {
    
    SetConsoleOutputCP(CP_UTF8);

    
    Warehouse warehouse(20);       
    OrderManager orderManager;     
    auto logger = std::make_shared<LoggingProxy>(); 
    
    ShopFacade shop(warehouse, orderManager, logger);

    
    auto productHandler = std::make_shared<ProductCommandHandler>();
    auto orderHandler   = std::make_shared<OrderCommandHandler>();
    auto infoHandler    = std::make_shared<InfoCommandHandler>();
    auto loggerHandler  = std::make_shared<LoggerCommandHandler>();

    productHandler->setNext(orderHandler);
    orderHandler->setNext(infoHandler);
    infoHandler->setNext(loggerHandler);

    
    std::cout << "=== Shop Management System (Lab 4) ===\n";
    std::cout << "Type 'help' to see available commands.\n";
    std::cout << "Type 'exit' to quit.\n\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        
        
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line == "exit" || line == "quit") break;
        if (line.empty()) continue;

        auto tokens = tokenize(line);
        if (tokens.empty()) continue;

        
        if (tokens[0] == "help") {
            std::cout << "\nAvailable commands:\n"
                      << "  add <type> <name> <price> <qty> <weight>\n"
                      << "      types: phone, laptop, tshirt, milk\n"
                      << "      example: add phone Galaxy 799.99 10 0.18\n"
                      << "  show products\n"
                      << "  change price <id> <newPrice>\n"
                      << "  create order <customer> <id>:<qty> [<id>:<qty>...] <delivery>\n"
                      << "      delivery: courier, pickup, post\n"
                      << "      example: create order Alice 100:2 courier\n"
                      << "  pay <orderId>\n"
                      << "  ship <orderId>\n"
                      << "  cancel <orderId>\n"
                      << "  show statistics\n"
                      << "  set_logger <console|file|file.json|null>\n"
                      << "  set_format <text|json|csv>\n"
                      << "  exit\n\n";
            continue;
        }

        
        try {
            auto cmd = productHandler->handle(tokens);
            if (!cmd) {
                std::cout << "Unknown command. Type 'help' for list.\n";
            } else {
                
                std::string result = cmd->execute(shop);
                if (!result.empty()) {
                    std::cout << result << "\n";
                }
            }
        } catch (const std::exception& e) {
            
            if (logger) {
                logger->logEvent(LogEvent("ERROR", "SYSTEM", e.what()));
            }
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    std::cout << "Exiting...\n";
    return 0;
}