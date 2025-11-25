#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <iostream>
#include <string>
#include <map>
#include <mutex>
#include <fstream>
#include <sstream>

/**
 * @brief Configuration Manager using Singleton pattern
 * 
 * Manages application configuration settings with thread-safe access.
 * This is another classic use case for Singleton pattern:
 * - Global configuration access throughout the application
 * - Centralized configuration management
 * - Single source of truth for application settings
 */
class ConfigManager {
private:
    std::map<std::string, std::string> configData;
    mutable std::mutex configMutex;
    std::string configFilePath;

    // Private constructor
    ConfigManager() : configFilePath("config.txt") {
        std::cout << "ConfigManager initialized." << std::endl;
        loadDefaultConfig();
    }

    // Delete copy and move operations
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
    ConfigManager(ConfigManager&&) = delete;
    ConfigManager& operator=(ConfigManager&&) = delete;

    /**
     * @brief Load default configuration values
     */
    void loadDefaultConfig() {
        configData["app_name"] = "Singleton Demo Application";
        configData["version"] = "1.0.0";
        configData["max_connections"] = "100";
        configData["timeout"] = "30";
        configData["debug_mode"] = "false";
        configData["server_host"] = "localhost";
        configData["server_port"] = "8080";
    }

public:
    /**
     * @brief Get the singleton instance
     */
    static ConfigManager& getInstance() {
        static ConfigManager instance;
        return instance;
    }

    /**
     * @brief Destructor
     */
    ~ConfigManager() {
        std::cout << "ConfigManager destroyed." << std::endl;
    }

    /**
     * @brief Set a configuration value
     */
    void set(const std::string& key, const std::string& value) {
        std::lock_guard<std::mutex> lock(configMutex);
        configData[key] = value;
    }

    /**
     * @brief Get a configuration value
     * @param key The configuration key
     * @param defaultValue Value to return if key doesn't exist
     * @return The configuration value or default value
     */
    std::string get(const std::string& key, const std::string& defaultValue = "") const {
        std::lock_guard<std::mutex> lock(configMutex);
        auto it = configData.find(key);
        if (it != configData.end()) {
            return it->second;
        }
        return defaultValue;
    }

    /**
     * @brief Get configuration value as integer
     */
    int getInt(const std::string& key, int defaultValue = 0) const {
        std::string value = get(key);
        if (value.empty()) {
            return defaultValue;
        }
        try {
            return std::stoi(value);
        } catch (const std::exception&) {
            return defaultValue;
        }
    }

    /**
     * @brief Get configuration value as boolean
     */
    bool getBool(const std::string& key, bool defaultValue = false) const {
        std::string value = get(key);
        if (value.empty()) {
            return defaultValue;
        }
        return (value == "true" || value == "1" || value == "yes");
    }

    /**
     * @brief Check if a configuration key exists
     */
    bool exists(const std::string& key) const {
        std::lock_guard<std::mutex> lock(configMutex);
        return configData.find(key) != configData.end();
    }

    /**
     * @brief Remove a configuration key
     */
    bool remove(const std::string& key) {
        std::lock_guard<std::mutex> lock(configMutex);
        return configData.erase(key) > 0;
    }

    /**
     * @brief Load configuration from file
     */
    bool loadFromFile(const std::string& filepath) {
        std::lock_guard<std::mutex> lock(configMutex);
        
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Failed to open config file: " << filepath << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(file, line)) {
            // Skip empty lines and comments
            if (line.empty() || line[0] == '#') {
                continue;
            }

            // Parse key=value format
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                
                // Trim whitespace
                key.erase(0, key.find_first_not_of(" \t"));
                key.erase(key.find_last_not_of(" \t") + 1);
                value.erase(0, value.find_first_not_of(" \t"));
                value.erase(value.find_last_not_of(" \t") + 1);
                
                configData[key] = value;
            }
        }

        file.close();
        configFilePath = filepath;
        return true;
    }

    /**
     * @brief Save configuration to file
     */
    bool saveToFile(const std::string& filepath) const {
        std::lock_guard<std::mutex> lock(configMutex);
        
        std::ofstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Failed to open file for writing: " << filepath << std::endl;
            return false;
        }

        file << "# Application Configuration" << std::endl;
        file << "# Generated by ConfigManager" << std::endl;
        file << std::endl;

        for (const auto& pair : configData) {
            file << pair.first << "=" << pair.second << std::endl;
        }

        file.close();
        return true;
    }

    /**
     * @brief Print all configuration values
     */
    void printAll() const {
        std::lock_guard<std::mutex> lock(configMutex);
        
        std::cout << "\n=== Configuration Settings ===" << std::endl;
        for (const auto& pair : configData) {
            std::cout << pair.first << " = " << pair.second << std::endl;
        }
        std::cout << "==============================\n" << std::endl;
    }

    /**
     * @brief Clear all configuration data
     */
    void clear() {
        std::lock_guard<std::mutex> lock(configMutex);
        configData.clear();
        loadDefaultConfig();
    }
};

#endif // CONFIG_MANAGER_H
