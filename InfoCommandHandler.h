#pragma once
#include "InputHandler.h"
#include "ShowStatisticsCommand.h"
#include <stdexcept>

class InfoCommandHandler : public InputHandler {
public:
    std::unique_ptr<Command> handle(const std::vector<std::string>& t) override {
        if (t[0] == "show" && t.size() > 1) {
            if (t[1] == "statistics") {
                return std::make_unique<ShowStatisticsCommand>();
            }
            // Если это show products, то его должен был поймать ProductCommandHandler,
            // но на всякий случай можно обработать здесь, если дошли до сюда.
        }
        
        // Если не распознали — передаем дальше (или возвращаем nullptr, если это конец цепочки)
        return passToNext(t);
    }
};