#pragma once

#include <chrono>
#include <fstream>
#include <mutex>
#include <string>

enum class LogLevel {
    Info,
    Warning,
    Error,
    Debug
};

// Потокобезопасный простой логгер.
class Logger {
public:
    static Logger& instance();

    void set_log_file(const std::string& path);

    void log(LogLevel level, const std::string& message);

private:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::mutex mutex_;
    std::ofstream stream_;

    static const char* level_to_string(LogLevel level);
};

// Удобные вспомогательные функции.
inline void log_info(const std::string& msg) { Logger::instance().log(LogLevel::Info, msg); }
inline void log_warn(const std::string& msg) { Logger::instance().log(LogLevel::Warning, msg); }
inline void log_error(const std::string& msg) { Logger::instance().log(LogLevel::Error, msg); }

