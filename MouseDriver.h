#ifndef MOUSEDRIVER_H
#define MOUSEDRIVER_H

#include <functional>
#include <thread>
#include <atomic>

class MouseDriver {
public:
    // Constructor
    MouseDriver();

    // Destructor to ensure thread cleanup
    ~MouseDriver();

    // Register the callback
    void setCallback(std::function<void(float, float)> cb);

    // Start the processing thread
    void start();

    // Stop the processing thread
    void stop();

private:
    std::function<void(float, float)> callback;
    std::atomic<bool> running;
    std::thread workerThread;

    // Internal loop function
    void readLoop();
};

#endif
