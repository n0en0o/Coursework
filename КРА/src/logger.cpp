#include "logger.hpp"

#include <ctime>
#include <iomanip>
#include <iostream>

Logger& Logger::instance() {
    static Logger inst;
    return inst;
}

void Logger::set_log_file(const std::string& path) {
    std::lock_guard<std::mutex> lock(mutex_);
    stream_.close();
    stream_.open(path, std::ios::out | std::ios::app);
}

const char* Logger::level_to_string(LogLevel level) {
    switch (level) {
    case LogLevel::Info: return "INFO";
    case LogLevel::Warning: return "WARN";
    case LogLevel::Error: return "ERROR";
    case LogLevel::Debug: return "DEBUG";
    default: return "UNKNOWN";
    }
}

void Logger::log(LogLevel level, const std::string& message) {
    using clock = std::chrono::system_clock;
    const auto now = clock::now();
    const auto time = clock::to_time_t(now);

    std::lock_guard<std::mutex> lock(mutex_);

    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostream& out = stream_.is_open() ? stream_ : std::cerr;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
        << " [" << level_to_string(level) << "] "
        << message << '\n';
}

