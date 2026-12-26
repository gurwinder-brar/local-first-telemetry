//main.cpp file
//connecting the producer, queue, consumer, and storage engine..
#include "telemetryData.hpp"
#include "threadSafeQueue.hpp"
#include "telemetryStorage.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <string>

int main(int argc, char* argv[]){
    TelemetryStorage storage("data/telemetry.bin");

    //recovery mode
    if(argc > 1 && std::string(argv[1]) == "--recover"){
        storage.recover();
        return 0;
    }

    ThreadSafeQueue<TelemetryData> queue;

    std::cout<<"\nStarting local telemetry system...\n";

    //consumer thread
    std::jthread consumer(
        [&storage, &queue](std::stop_token stopToken){
            std::cout<<"[CONSUMER] background worker started \n";
            while(true){
                auto data = queue.pop(stopToken);
                if(!data.has_value()){
                    break;
                }
                storage.save(data.value());
                std::cout<<"[STORAGE] record "
                            <<data->sequenceNumber
                            <<" persisted\n";
            }
            std::cout<<"[CONSUMER] worker shutting down!\n";
        }
    );

    //producer
    std::cout<<"[PRODUCER] starting sensor simulation\n";

    for(uint64_t i = 1; i <= 20; ++i){
        TelemetryData data = generateTelemetry(i);
        printTelemetry(data);
        queue.push(data);
        std::this_thread::sleep_for(std::chrono::milliseconds(300)); //NEVER IN PRODUCTION, only for simulation.
    }

    std::cout<<"\n[PRODUCER] simulation completed\n";
    //graceful shutdown
    queue.close();
    consumer.join();
    std::cout<<"\nAll telemetry records processed!\n";
    std::cout<<"Application shutdown complete.\n";

    
    return 0;
}
