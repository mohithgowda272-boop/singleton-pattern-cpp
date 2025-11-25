#include <iostream>
#include <thread>
#include <vector>
#include "Singleton.h"
#include "Logger.h"
#include "ConfigManager.h"

// Function to demonstrate thread-safety
void threadFunction(int threadId) {
    // Access Singleton from multiple threads
    Singleton& s = Singleton::getInstance();
    std::cout << "Thread " << threadId << " accessing Singleton: ";
    s.showAddress();
}

// Function to demonstrate Logger in threads
void loggerThreadFunction(int threadId) {
    Logger& logger = Logger::getInstance();
    logger.info("Log message from thread " + std::to_string(threadId));
}

/**
 * @brief Demonstrates basic Singleton pattern usage
 */
void demonstrateBasicSingleton() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  BASIC SINGLETON DEMONSTRATION" << std::endl;
    std::cout << "========================================\n" << std::endl;

    // Get the singleton instance
    Singleton& instance1 = Singleton::getInstance();
    Singleton& instance2 = Singleton::getInstance();

    // Verify they are the same instance
    std::cout << "Verifying singleton property (same instance):" << std::endl;
    instance1.showAddress();
    instance2.showAddress();

    // Use the singleton
    instance1.doSomething();

    // The following would cause compilation errors (deleted functions):
    // Singleton copy = instance1;  // Error: copy constructor deleted
    // Singleton* ptr = new Singleton();  // Error: constructor is private
}

/**
 * @brief Demonstrates thread-safe Singleton
 */
void demonstrateThreadSafety() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  THREAD-SAFETY DEMONSTRATION" << std::endl;
    std::cout << "========================================\n" << std::endl;

    std::vector<std::thread> threads;
    
    std::cout << "Creating 5 threads accessing Singleton..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(threadFunction, i);
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }

    std::cout << "\nAll threads completed. Notice all have the same address!" << std::endl;
}

/**
 * @brief Demonstrates Smart Pointer Singleton
 */
void demonstrateSmartSingleton() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  SMART POINTER SINGLETON" << std::endl;
    std::cout << "========================================\n" << std::endl;

    SmartSingleton& smart1 = SmartSingleton::getInstance();
    SmartSingleton& smart2 = SmartSingleton::getInstance();

    smart1.doSomething();
    std::cout << "Smart Singleton instances are same: " 
              << (&smart1 == &smart2 ? "Yes" : "No") << std::endl;
}

/**
 * @brief Demonstrates Thread-Safe Singleton with explicit locking
 */
void demonstrateExplicitLocking() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  EXPLICIT LOCKING SINGLETON (DCLP)" << std::endl;
    std::cout << "========================================\n" << std::endl;

    ThreadSafeSingleton* ts1 = ThreadSafeSingleton::getInstance();
    ThreadSafeSingleton* ts2 = ThreadSafeSingleton::getInstance();

    ts1->doSomething();
    std::cout << "ThreadSafeSingleton instances are same: " 
              << (ts1 == ts2 ? "Yes" : "No") << std::endl;

    // Clean up (normally not needed for singletons, but shown for demonstration)
    ThreadSafeSingleton::destroy();
}

/**
 * @brief Demonstrates Logger Singleton
 */
void demonstrateLogger() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  LOGGER SINGLETON DEMONSTRATION" << std::endl;
    std::cout << "========================================\n" << std::endl;

    Logger& logger = Logger::getInstance();

    // Set log level
    logger.setLogLevel(Logger::LogLevel::DEBUG);

    // Log different levels
    logger.debug("This is a debug message");
    logger.info("Application started successfully");
    logger.warning("This is a warning message");
    logger.error("An error occurred during processing");
    logger.critical("Critical system failure!");

    // Demonstrate thread-safe logging
    std::cout << "\nDemonstrating thread-safe logging:" << std::endl;
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(loggerThreadFunction, i);
    }

    for (auto& thread : threads) {
        thread.join();
    }

    std::cout << "\nCheck 'application.log' file for logged messages." << std::endl;
}

/**
 * @brief Demonstrates ConfigManager Singleton
 */
void demonstrateConfigManager() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  CONFIG MANAGER DEMONSTRATION" << std::endl;
    std::cout << "========================================\n" << std::endl;

    ConfigManager& config = ConfigManager::getInstance();

    // Display default configuration
    std::cout << "Default configuration loaded:" << std::endl;
    config.printAll();

    // Modify configuration
    std::cout << "Modifying configuration values..." << std::endl;
    config.set("debug_mode", "true");
    config.set("max_connections", "200");
    config.set("custom_setting", "custom_value");

    // Retrieve configuration values
    std::cout << "\nRetrieving configuration values:" << std::endl;
    std::cout << "App Name: " << config.get("app_name") << std::endl;
    std::cout << "Version: " << config.get("version") << std::endl;
    std::cout << "Max Connections: " << config.getInt("max_connections") << std::endl;
    std::cout << "Debug Mode: " << (config.getBool("debug_mode") ? "Enabled" : "Disabled") << std::endl;

    // Save to file
    std::cout << "\nSaving configuration to file..." << std::endl;
    if (config.saveToFile("my_config.txt")) {
        std::cout << "Configuration saved to 'my_config.txt'" << std::endl;
    }

    // Display all settings
    config.printAll();
}

/**
 * @brief Demonstrates practical use case scenario
 */
void demonstratePracticalScenario() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  PRACTICAL USE CASE SCENARIO" << std::endl;
    std::cout << "========================================\n" << std::endl;

    // Initialize application components
    Logger& logger = Logger::getInstance();
    ConfigManager& config = ConfigManager::getInstance();

    // Application startup
    logger.info("=== Application Starting ===");
    
    std::string appName = config.get("app_name");
    std::string version = config.get("version");
    
    logger.info("Application: " + appName + " v" + version);
    logger.info("Loading configuration...");
    
    // Simulate some application logic
    int maxConnections = config.getInt("max_connections");
    logger.info("Max connections set to: " + std::to_string(maxConnections));
    
    std::string serverHost = config.get("server_host");
    std::string serverPort = config.get("server_port");
    logger.info("Server: " + serverHost + ":" + serverPort);

    // Simulate an operation
    logger.debug("Performing database operation...");
    logger.info("Database connection established");
    
    // Simulate a warning
    if (maxConnections > 150) {
        logger.warning("High connection limit detected. May impact performance.");
    }

    // Application shutdown
    logger.info("=== Application Shutdown Complete ===");
    
    std::cout << "\nCheck 'application.log' for complete application flow." << std::endl;
}

/**
 * @brief Main function demonstrating all Singleton implementations
 */
int main() {
    std::cout << "\n╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║  SINGLETON DESIGN PATTERN IN C++      ║" << std::endl;
    std::cout << "║  Comprehensive Implementation Demo    ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝\n" << std::endl;

    try {
        // 1. Basic Singleton
        demonstrateBasicSingleton();

        // 2. Thread Safety
        demonstrateThreadSafety();

        // 3. Smart Pointer Singleton
        demonstrateSmartSingleton();

        // 4. Explicit Locking (DCLP)
        demonstrateExplicitLocking();

        // 5. Logger Singleton
        demonstrateLogger();

        // 6. ConfigManager Singleton
        demonstrateConfigManager();

        // 7. Practical Scenario
        demonstratePracticalScenario();

        std::cout << "\n========================================" << std::endl;
        std::cout << "  ALL DEMONSTRATIONS COMPLETED" << std::endl;
        std::cout << "========================================\n" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
