# Singleton Design Pattern in C++

[![C++](https://img.shields.io/badge/C++-11%20|%2014%20|%2017-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-brightgreen.svg)](CONTRIBUTING.md)

A comprehensive implementation of the Singleton design pattern in C++ with multiple variations, thread-safety considerations, and real-world examples.

## 📋 Table of Contents

- [Overview](#overview)
- [What is Singleton Pattern?](#what-is-singleton-pattern)
- [Implementations Included](#implementations-included)
- [Project Structure](#project-structure)
- [Building the Project](#building-the-project)
- [Usage Examples](#usage-examples)
- [Thread Safety](#thread-safety)
- [Real-World Use Cases](#real-world-use-cases)
- [Best Practices](#best-practices)
- [Pros and Cons](#pros-and-cons)
- [Contributing](#contributing)
- [License](#license)

## 🎯 Overview

This project demonstrates various implementations of the Singleton design pattern in C++, showcasing:
- **Thread-safe implementations** using modern C++ features
- **Multiple Singleton variations** (Meyer's Singleton, DCLP, Smart Pointers)
- **Real-world applications** (Logger, Configuration Manager)
- **Best practices** for production-ready code

## 🧩 What is Singleton Pattern?

The Singleton pattern ensures that a class has **only one instance** and provides a **global point of access** to it.

### Key Characteristics:
1. **Single Instance**: Only one object of the class exists throughout the application
2. **Global Access**: Accessible from anywhere in the codebase
3. **Lazy Initialization**: Created only when first needed (in most implementations)
4. **Thread Safety**: Safe to use in multi-threaded environments

### UML Diagram:

```
┌─────────────────────────────┐
│       Singleton             │
├─────────────────────────────┤
│ - instance: Singleton*      │
│ - Singleton()               │
├─────────────────────────────┤
│ + getInstance(): Singleton& │
│ + doSomething(): void       │
└─────────────────────────────┘
```

## 🛠️ Implementations Included

### 1. **Meyer's Singleton (Recommended)**
```cpp
class Singleton {
public:
    static Singleton& getInstance() {
        static Singleton instance;  // Thread-safe in C++11+
        return instance;
    }
private:
    Singleton() {}
};
```
- ✅ Thread-safe (C++11 magic statics)
- ✅ Automatic memory management
- ✅ Clean and simple
- ✅ **Best choice for modern C++**

### 2. **Double-Checked Locking Pattern (DCLP)**
- Explicit thread safety with mutex
- Useful for understanding pre-C++11 patterns
- Manual memory management required

### 3. **Smart Pointer Singleton**
- Uses `std::unique_ptr` for memory management
- `std::call_once` for thread-safe initialization
- Modern C++ approach

## 📁 Project Structure

```
Singleton-Pattern-CPP/
│
├── include/
│   ├── Singleton.h          # Basic Singleton implementations
│   ├── Logger.h             # Real-world Logger Singleton
│   └── ConfigManager.h      # Configuration Manager Singleton
│
├── src/
│   └── main.cpp             # Demonstration code
│
├── CMakeLists.txt           # CMake build configuration
├── README.md                # This file
├── LICENSE                  # MIT License
└── .gitignore              # Git ignore rules
```

## 🔨 Building the Project

### Prerequisites:
- C++11 or later compiler (GCC, Clang, MSVC)
- CMake 3.10 or higher

### Build Instructions:

#### Using CMake (Recommended):
```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build .

# Run the executable
./SingletonDemo           # On Linux/Mac
SingletonDemo.exe         # On Windows
```

#### Using g++ directly:
```bash
g++ -std=c++11 -I./include src/main.cpp -o SingletonDemo -pthread
./SingletonDemo
```

#### Using Visual Studio (Windows):
```bash
# Generate Visual Studio solution
cmake -G "Visual Studio 16 2019" ..

# Open the .sln file in Visual Studio and build
```

## 💻 Usage Examples

### Basic Singleton Usage:
```cpp
#include "Singleton.h"

int main() {
    // Get the singleton instance
    Singleton& instance = Singleton::getInstance();
    
    // Use the singleton
    instance.doSomething();
    
    // All references point to the same instance
    Singleton& another = Singleton::getInstance();
    // instance and another are the SAME object
    
    return 0;
}
```

### Logger Example:
```cpp
#include "Logger.h"

int main() {
    Logger& logger = Logger::getInstance();
    
    logger.setLogLevel(Logger::LogLevel::DEBUG);
    logger.info("Application started");
    logger.error("An error occurred");
    logger.debug("Debug information");
    
    return 0;
}
```

### Configuration Manager Example:
```cpp
#include "ConfigManager.h"

int main() {
    ConfigManager& config = ConfigManager::getInstance();
    
    // Set values
    config.set("server_host", "192.168.1.1");
    config.set("port", "8080");
    
    // Get values
    std::string host = config.get("server_host");
    int port = config.getInt("port");
    
    // Save to file
    config.saveToFile("config.txt");
    
    return 0;
}
```

## 🔒 Thread Safety

All implementations in this project are **thread-safe**:

### Meyer's Singleton (C++11+):
```cpp
static Singleton& getInstance() {
    static Singleton instance;  // Guaranteed thread-safe initialization
    return instance;
}
```
- C++11 guarantees that static local variable initialization is thread-safe
- No explicit locking needed
- Most efficient for modern C++

### Explicit Locking (Pre-C++11):
```cpp
static Singleton* getInstance() {
    if (instance == nullptr) {         // First check (fast path)
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance == nullptr) {     // Second check (thread-safe)
            instance = new Singleton();
        }
    }
    return instance;
}
```
- Double-Checked Locking Pattern (DCLP)
- Minimizes lock contention
- Useful for understanding thread-safety mechanisms

## 🌍 Real-World Use Cases

### 1. **Logger** (`Logger.h`)
Perfect for Singleton because:
- ✅ Single log file/stream
- ✅ Centralized logging configuration
- ✅ Global access throughout application
- ✅ Thread-safe log writing

### 2. **Configuration Manager** (`ConfigManager.h`)
Ideal for Singleton because:
- ✅ Single source of truth for settings
- ✅ Global configuration access
- ✅ Prevents configuration conflicts
- ✅ Centralized config file management

### 3. **Other Common Uses**:
- Database connection pools
- Cache managers
- Device drivers
- Thread pools
- Application state managers

## ✅ Best Practices

### DO:
- ✅ Use Meyer's Singleton for modern C++ (C++11+)
- ✅ Delete copy/move constructors and assignment operators
- ✅ Make constructor private
- ✅ Ensure thread safety
- ✅ Use for truly global, single-instance resources

### DON'T:
- ❌ Overuse Singleton (can lead to hidden dependencies)
- ❌ Use for objects that might need multiple instances later
- ❌ Create singletons with complex initialization in constructor
- ❌ Forget thread safety in multi-threaded applications
- ❌ Use global variables when dependency injection would be better

## ⚖️ Pros and Cons

### Advantages:
| Benefit | Description |
|---------|-------------|
| 🎯 **Controlled Access** | Single point of control for shared resource |
| 🌐 **Global Access** | Accessible from anywhere in application |
| 💾 **Memory Efficiency** | Only one instance created |
| ⏱️ **Lazy Initialization** | Created only when needed |

### Disadvantages:
| Drawback | Description |
|----------|-------------|
| 🔗 **Tight Coupling** | Creates hidden dependencies |
| 🧪 **Testing Difficulty** | Hard to mock in unit tests |
| 🧵 **Thread Safety Complexity** | Requires careful implementation |
| 🔄 **Lifecycle Management** | Destruction order can be problematic |

## 🔍 Code Quality

### Features:
- ✅ **C++11/14/17 compatible**
- ✅ **Thread-safe implementations**
- ✅ **Comprehensive documentation**
- ✅ **Real-world examples**
- ✅ **RAII principles**
- ✅ **No memory leaks**

### Compilation Flags:
```bash
# Recommended flags for quality
g++ -std=c++11 -Wall -Wextra -Werror -pedantic -pthread
```

## 📚 Learning Resources

### Recommended Reading:
- **Design Patterns: Elements of Reusable Object-Oriented Software** by Gang of Four
- **Effective C++** by Scott Meyers
- **C++ Concurrency in Action** by Anthony Williams

### Online Resources:
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [cppreference.com - Singleton Pattern](https://en.cppreference.com/)

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes:

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👤 Author

Created as a comprehensive learning resource for understanding Singleton design pattern in C++.

## 🌟 Acknowledgments

- Gang of Four for the original design patterns book
- C++ community for modern C++ best practices
- All contributors and users of this repository

---

**⭐ If you find this project helpful, please consider giving it a star!**

## 📧 Contact

For questions, suggestions, or discussions about this implementation, please open an issue on GitHub.

---

*Happy Coding! 🚀*
