#pragma once
#include "ILogger.h"
#include <fstream>
#include <stdexcept>

class FileLogger : public ILogger {
    std::ofstream file;
public:
    explicit FileLogger(const std::string& filename) {
        // Флаг std::ios::app означает "дописывать в конец", а не перезаписывать
        file.open(filename, std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open log file: " + filename);
        }
    }
    // Деструктор автоматически закроет файл благодаря std::ofstream (RAII)
    ~FileLogger() override = default;

    void log(const std::string& formattedMessage) override {
        if (file.is_open()) {
            file << formattedMessage << std::endl;
        }
    }
};