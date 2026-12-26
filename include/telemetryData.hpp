//for one sensor reading
#pragma once

#ifndef TELEMETRY_DATA_HPP
#define TELEMETRY_DATA_HPP

#include <cstdint>

struct TelemetryData{
    uint32_t vehicleID;
    uint64_t timestamp;
    uint64_t sequenceNumber;
    double speed;
    double temperature;
    double batteryVoltage;
    //double latitude;
    //double longitude;
};

TelemetryData generateTelemetry(uint64_t sequence);
void printTelemetry(const TelemetryData& data);

#endif 