//will be needing synchronization since producer and consumer operate on separate threads
//using std::mutexx to protect shared data
//std::condition_variable to notify waiting threads
//std::queue to store telemetry records

#pragma once

#ifndef THREAD_SAFE_QUEUE_HPP
#define THREAD_SAFE_QUEUE_HPP

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <stop_token>

template<typename T>

class ThreadSafeQueue{
private:
    std::queue<T> queue;
    mutable std::mutex mtx;
    std::condition_variable_any cv;
    bool closed = false;
public:
    void push(T value){
        {
            std::lock_guard<std::mutex> lock(mtx);
            if(closed){
                return;
            }
            queue.push(std::move(value));
        }
        cv.notify_one();
    }
    
    std::optional<T> pop(std::stop_token stopToken){
        std::unique_lock<std::mutex> lock(mtx);
        //=========
        cv.wait(lock, stopToken, [this](){
            return !queue.empty() || closed;
        });
        //=============

        if(queue.empty()){
            return std::nullopt;
        }
        T value = std::move(queue.front());
        queue.pop();

        return value;
    }
    
    void close(){
        {
            std::lock_guard<std::mutex> lock(mtx);
            closed = true;
        }

        cv.notify_all();
    }
};

#endif