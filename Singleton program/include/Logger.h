#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

/**
 * @brief Real-world Logger implementation using Singleton pattern
 * 
 * This class provides thread-safe logging functionality across the application.
 * It's a perfect use case for Singleton as you typically want:
 * - Single log file/output stream
 * - Centralized logging configuration
 * - Global access from any part of the application
 */
class Logger {
public:
    enum class LogLevel {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        CRITICAL
    };

private:
    std::ofstream logFile;
    std::mutex logMutex;
    LogLevel currentLevel;
    bool consoleOutput;

    // Private constructor
    Logger() : currentLevel(LogLevel::INFO), consoleOutput(true) {
        logFile.open("application.log", std::ios::app);
        if (!logFile.is_open()) {
            std::cerr << "Failed to open log file!" << std::endl;
        }
    }

    // Delete copy and move operations
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    /**
     * @brief Get current timestamp as string
     */
    std::string getCurrentTime() {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }

    /**
     * @brief Convert LogLevel to string
     */
    std::string logLevelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG:    return "DEBUG";
            case LogLevel::INFO:     return "INFO";
            case LogLevel::WARNING:  return "WARNING";
            case LogLevel::ERROR:    return "ERROR";
            case LogLevel::CRITICAL: return "CRITICAL";
            default:                 return "UNKNOWN";
        }
    }

    /**
     * @brief Internal logging function
     */
    void writeLog(LogLevel level, const std::string& message) {
        if (level < currentLevel) {
            return;  // Don't log messages below current level
        }

        std::lock_guard<std::mutex> lock(logMutex);
        
        std::string logEntry = "[" + getCurrentTime() + "] [" + 
                               logLevelToString(level) + "] " + message;

        // Write to file
        if (logFile.is_open()) {
            logFile << logEntry << std::endl;
            logFile.flush();
        }

        // Write to console if enabled
        if (consoleOutput) {
            if (level >= LogLevel::ERROR) {
                std::cerr << logEntry << std::endl;
            } else {
                std::cout << logEntry << std::endl;
            }
        }
    }

public:
    /**
     * @brief Get the singleton instance
     */
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    /**
     * @brief Destructor - closes log file
     */
    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }

    // Logging methods
    void debug(const std::string& message) {
        writeLog(LogLevel::DEBUG, message);
    }

    void info(const std::string& message) {
        writeLog(LogLevel::INFO, message);
    }

    void warning(const std::string& message) {
        writeLog(LogLevel::WARNING, message);
    }

    void error(const std::string& message) {
        writeLog(LogLevel::ERROR, message);
    }

    void critical(const std::string& message) {
        writeLog(LogLevel::CRITICAL, message);
    }

    /**
     * @brief Set the minimum log level
     */
    void setLogLevel(LogLevel level) {
        std::lock_guard<std::mutex> lock(logMutex);
        currentLevel = level;
    }

    /**
     * @brief Enable or disable console output
     */
    void setConsoleOutput(bool enabled) {
        std::lock_guard<std::mutex> lock(logMutex);
        consoleOutput = enabled;
    }
};

#endif // LOGGER_H
