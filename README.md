# localFirstTelemetryStorageSystem

This project builds a  working *MVP* rathen than implementing a complete telemetry platform.
this project features the following concepts: 
- multithreading and concurrency
- producer-consumer architecture
- thread-safe data structures
- asynchronous telemetry processing
- binary file I/O and persistenc
- C++20 features (std::jthread, std::stop_token)

**Problem Statement**

A vehicle generates following sensor readings:
- vehicle number
- sequence
- speed
- engine temperature
- battery voltage

I am storing these readings locally without blocking the sensor-generation process.

**The Architecture**

The system has following components:

        Simulated Sensors
                |
                |
        Producer Thread
                |
                V
        Thread-Safe Queue
                |
                V
        Consumer Thread
                |
                V
        Binary Storage

**It's working in the following way:**

1. The producer generates simulated vehicle sensr readings.
2. It pushes each reading into a thread-safe queue.
3. the consumer waits for a new readings.
4. When data becomes available, the consumer removes it from the queue. 
5. The consumer writes it into a binary file.
6. When the application restarts, it can recover previously store telemetry.
7. On shutdown, background threads terminatee gracefully. 

**Technologies Used**

- C++20
- Linux
- Multithreading
- CMake
- STL
- Binary File I/O

**Building the  project**

cmake -S . -B build

cmake --build build -j$(nproc)

**Runing it**

./build/telemetry_app

**Storing the data**

Telemetry records are stored locally in:

data/telemetry.bin

**Recovering the previous data**

./build/telemetry_app --recover
