#ifndef SINGLETON_H
#define SINGLETON_H

#include <iostream>
#include <mutex>
#include <memory>

/**
 * @brief Classic Singleton Pattern Implementation (Thread-Safe)
 * 
 * This class demonstrates the Singleton design pattern using Meyer's Singleton
 * (C++11 and later). The static local variable is guaranteed to be initialized
 * only once in a thread-safe manner.
 * 
 * Key Features:
 * - Thread-safe initialization (C++11 magic statics)
 * - Lazy initialization (created only when first accessed)
 * - Non-copyable and non-movable
 * - Automatic memory management
 */
class Singleton {
private:
    // Private constructor to prevent direct instantiation
    Singleton() {
        std::cout << "Singleton instance created." << std::endl;
    }

    // Delete copy constructor
    Singleton(const Singleton&) = delete;
    
    // Delete assignment operator
    Singleton& operator=(const Singleton&) = delete;
    
    // Delete move constructor
    Singleton(Singleton&&) = delete;
    
    // Delete move assignment operator
    Singleton& operator=(Singleton&&) = delete;

    // Private destructor
    ~Singleton() {
        std::cout << "Singleton instance destroyed." << std::endl;
    }

public:
    /**
     * @brief Returns the single instance of the Singleton class
     * 
     * This implementation uses Meyer's Singleton pattern.
     * C++11 guarantees that initialization of static local variables
     * is thread-safe.
     * 
     * @return Reference to the single instance
     */
    static Singleton& getInstance() {
        static Singleton instance;  // Thread-safe in C++11 and later
        return instance;
    }

    /**
     * @brief Example business logic method
     */
    void doSomething() {
        std::cout << "Singleton is doing something..." << std::endl;
    }

    /**
     * @brief Get the address of the instance (for demonstration)
     */
    void showAddress() const {
        std::cout << "Singleton instance address: " << this << std::endl;
    }
};


/**
 * @brief Thread-Safe Singleton with Explicit Locking (Pre-C++11 style)
 * 
 * This demonstrates the Double-Checked Locking Pattern (DCLP)
 * Useful for understanding thread-safety in older C++ standards
 * Note: Meyer's Singleton above is preferred in modern C++
 */
class ThreadSafeSingleton {
private:
    static ThreadSafeSingleton* instance;
    static std::mutex mutex_;

    ThreadSafeSingleton() {
        std::cout << "ThreadSafeSingleton instance created." << std::endl;
    }

    ThreadSafeSingleton(const ThreadSafeSingleton&) = delete;
    ThreadSafeSingleton& operator=(const ThreadSafeSingleton&) = delete;

public:
    /**
     * @brief Double-Checked Locking Pattern implementation
     * 
     * First check without lock (fast path)
     * If instance doesn't exist, acquire lock and check again
     * 
     * @return Pointer to the single instance
     */
    static ThreadSafeSingleton* getInstance() {
        if (instance == nullptr) {  // First check (without lock)
            std::lock_guard<std::mutex> lock(mutex_);
            if (instance == nullptr) {  // Second check (with lock)
                instance = new ThreadSafeSingleton();
            }
        }
        return instance;
    }

    void doSomething() {
        std::cout << "ThreadSafeSingleton is working..." << std::endl;
    }

    static void destroy() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance != nullptr) {
            delete instance;
            instance = nullptr;
        }
    }

    ~ThreadSafeSingleton() {
        std::cout << "ThreadSafeSingleton instance destroyed." << std::endl;
    }
};

// Initialize static members
ThreadSafeSingleton* ThreadSafeSingleton::instance = nullptr;
std::mutex ThreadSafeSingleton::mutex_;


/**
 * @brief Singleton with Smart Pointer Management
 * 
 * This demonstrates using std::unique_ptr for automatic memory management
 * while maintaining Singleton pattern
 */
class SmartSingleton {
private:
    static std::unique_ptr<SmartSingleton> instance;
    static std::once_flag initFlag;

    SmartSingleton() {
        std::cout << "SmartSingleton instance created." << std::endl;
    }

    SmartSingleton(const SmartSingleton&) = delete;
    SmartSingleton& operator=(const SmartSingleton&) = delete;

public:
    /**
     * @brief Thread-safe initialization using std::call_once
     * 
     * std::call_once ensures the initialization function is called
     * exactly once, even in multi-threaded environments
     * 
     * @return Reference to the single instance
     */
    static SmartSingleton& getInstance() {
        std::call_once(initFlag, []() {
            instance.reset(new SmartSingleton());
        });
        return *instance;
    }

    void doSomething() {
        std::cout << "SmartSingleton is executing..." << std::endl;
    }

    ~SmartSingleton() {
        std::cout << "SmartSingleton instance destroyed." << std::endl;
    }
};

// Initialize static members
std::unique_ptr<SmartSingleton> SmartSingleton::instance = nullptr;
std::once_flag SmartSingleton::initFlag;

#endif // SINGLETON_H
