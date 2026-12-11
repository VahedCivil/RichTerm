#pragma once

#include "console.hpp"
#include "datetime.hpp"

#include <atomic>
#include <chrono>
#include <iterator>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>

namespace richterm {

enum class LogLevel : unsigned char { trace, debug, info, warning, error, critical, off };

class Logger {
public:
    explicit Logger(Console& console, std::string name = "RichTerm")
        : console_(&console), name_(std::move(name)) {}

    void set_level(LogLevel level) noexcept { level_.store(level, std::memory_order_relaxed); }
    [[nodiscard]] LogLevel level() const noexcept { return level_.load(std::memory_order_relaxed); }

    void log(LogLevel level, std::string_view message) {
        if (level < level_.load(std::memory_order_relaxed) || level == LogLevel::off) return;
        static constexpr std::string_view names[]{"TRACE", "DEBUG", "INFO", "WARN", "ERROR", "CRITICAL", "OFF"};
        static constexpr std::string_view colors[]{"bright_black", "cyan", "green", "yellow", "red", "bold red", "white"};
        const auto index = static_cast<std::size_t>(level);
        if (index >= std::size(names)) return;
        const std::string timestamp = format_datetime(std::chrono::system_clock::now());
        std::lock_guard<std::mutex> lock(mutex_);
        const std::string level_markup = "[" + std::string(colors[index]) + "]" +
                                         std::string(names[index]) + "[/]";
        console_->print("[dim]{}[/] [{}] {} {}", timestamp, name_, level_markup, message);
    }

    void trace(std::string_view message) { log(LogLevel::trace, message); }
    void debug(std::string_view message) { log(LogLevel::debug, message); }
    void info(std::string_view message) { log(LogLevel::info, message); }
    void warning(std::string_view message) { log(LogLevel::warning, message); }
    void error(std::string_view message) { log(LogLevel::error, message); }
    void critical(std::string_view message) { log(LogLevel::critical, message); }

private:
    Console* console_;
    std::string name_;
    std::atomic<LogLevel> level_{LogLevel::info};
    std::mutex mutex_;
};

} // namespace richterm
