//telemetry.cpp file
#include "telemetryData.hpp"
#include <chrono>
#include <iostream>
#include <random>

TelemetryData generateTelemetry(uint64_t sequence){
    static std::mt19937 generator(
        std::random_device{}()
    );

    static std::uniform_real_distribution<double> speedDistribution(0.0, 150.0);

    static std::uniform_real_distribution<double> temperatureDistribution(75.0, 115.0);

    static std::uniform_real_distribution<double> batteryDistribution(10.5, 14.9);

    auto now = std::chrono::system_clock::now();

    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

    TelemetryData data;
    data.timestamp = static_cast<uint64_t>(timestamp);
    data.vehicleID = 101;
    data.sequenceNumber = sequence;
    data.speed = speedDistribution(generator);
    data.temperature = temperatureDistribution(generator);
    data.batteryVoltage = batteryDistribution(generator);

    return data;
}

void printTelemetry(const TelemetryData& data){
    std::cout
        <<"[Sensor] vehicle: "<<data.vehicleID
        <<" | Sequence: "<<data.sequenceNumber
        <<" | Speed: "<<data.speed
        <<" km/h"
        <<" | Temperature: "<<data.temperature
        <<" C"
        <<" |Battery: "<<data.batteryVoltage
        <<" V"
        <<std::endl;
}