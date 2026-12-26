//binary storage
//telemetry.bin file - a binary storage file. persistent storage. 
//
//timestamp  8 bytes
//vehicle ID 4 bytes
//sequence number 8 bytes
//speed 8 bytes
//temperature 8 bytes
//battery voltage 8 bytes
// total 44 bytes per record ..
//we will write each field separately instead of dumping the entire
//c++ structure into the file, this avoids depending on
//compiler specific structure padding. 

#pragma once

#ifndef TELEMETRY_STORAGE_HPP
#define TELEMETRY_STORAGE_HPP

#include "telemetryData.hpp"
#include <vector>
#include <string>
#include <fstream>

class TelemetryStorage{
private:
    std::string filename;
public:
    explicit TelemetryStorage(const std::string& file);
    
    void save(const TelemetryData& data);

    void recover();

    //void write(const TelemetryData& data);
    //std::vector<TelemetryData> readAll();
};

#endif