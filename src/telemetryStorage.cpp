//telemetryStorage.cpp
#include "telemetryStorage.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>

TelemetryStorage::TelemetryStorage(const std::string& file) : filename(file){
    std::filesystem::create_directories("data");
}

void TelemetryStorage::save(const TelemetryData& data){
    std::ofstream file(filename, std::ios::binary | std::ios::app);

    if(!file){
        std::cerr<<"failed to open storage file\n";
        return;
    }

    file.write(reinterpret_cast<const char*>(&data.timestamp), sizeof(data.timestamp));

    file.write(reinterpret_cast<const char*>(&data.vehicleID), sizeof(data.vehicleID));

    file.write(reinterpret_cast<const char*>(&data.sequenceNumber), sizeof(data.sequenceNumber));

    file.write(reinterpret_cast<const char*>(&data.speed), sizeof(data.speed));

    file.write(reinterpret_cast<const char*>(&data.temperature), sizeof(data.temperature));

    file.write(reinterpret_cast<const char*>(&data.batteryVoltage), sizeof(data.batteryVoltage));

    if(!file){
        std::cerr<<"failed to write telemetry record\n";
    }
}

void TelemetryStorage::recover(){
    std::ifstream file(filename, std::ios::binary);

    if(!file){
        std::cout<<"no previous telemetry data found\n";
        return;
    }

    std::cout<<"\n======== RECOVERED DATA =========\n";

    TelemetryData data{};
    size_t recovered = 0;
    while(true){
        file.read(reinterpret_cast<char*>(&data.timestamp), sizeof(data.timestamp));
        if(file.gcount() == 0 && file.eof()){
            break;
        }
        if(!file){
            std::cout<<"Incomplete record detected\n";
            break;
        }
        file.read(reinterpret_cast<char*>(&data.vehicleID), sizeof(data.vehicleID));
        file.read(reinterpret_cast<char*>(&data.sequenceNumber), sizeof(data.sequenceNumber));
        file.read(reinterpret_cast<char*>(&data.speed), sizeof(data.speed));
        file.read(reinterpret_cast<char*>(&data.temperature), sizeof(data.temperature));
        file.read(reinterpret_cast<char*>(&data.batteryVoltage), sizeof(data.batteryVoltage));
        
        if(!file){
            std::cout<<"incomplete record detected\n";
            break;
        }

        printTelemetry(data);
        recovered++;
    }

    std::cout<<"\nTotol recovered records:"<<recovered<<"\n";
}