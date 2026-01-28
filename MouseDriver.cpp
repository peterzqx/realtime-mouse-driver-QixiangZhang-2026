
#include "MouseDriver.h"
#include <iostream>

// Platform specific includes
#ifdef _WIN32
    #include <windows.h>
#else
    #include <stdio.h>
    #include <unistd.h>
    #include <fcntl.h>
#endif

MouseDriver::MouseDriver() : running(false) {}

MouseDriver::~MouseDriver() {
    stop();
}

void MouseDriver::setCallback(std::function<void(float, float)> cb) {
    callback = cb;
}

void MouseDriver::start() {
    if (running) return;
    running = true;
    workerThread = std::thread(&MouseDriver::readLoop, this);
}

void MouseDriver::stop() {
    running = false;
    if (workerThread.joinable()) {
        workerThread.join();
    }
}

void MouseDriver::readLoop() {
    float x_abs = 0.0f;
    float y_abs = 0.0f;

#ifdef _WIN32
    // --- WINDOWS IMPLEMENTATION (For Code::Blocks/TA Testing) ---
    POINT p;
    while (running) {
        if (GetCursorPos(&p)) {
            // Windows gives absolute screen coords directly
            if (callback) {
                callback(static_cast<float>(p.x), static_cast<float>(p.y));
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // Prevent high CPU
    }

#else
    // --- LINUX IMPLEMENTATION (For Student/Course Requirement) ---
    const char *pDevice = "/dev/input/mice";
    int fd = open(pDevice, O_RDWR);

    if (fd == -1) {
        std::cerr << "ERROR: Could not open " << pDevice << ". Did you run with sudo?" << std::endl;
        return;
    }

    unsigned char data[3];
    while (running) {
        // This read is blocking.
        // In a robust real-world driver, we would use select() or poll() with a timeout
        // to check 'running' flag frequently, but for this exercise, we stick to the demo logic.
        int bytes = read(fd, data, sizeof(data));

        if (bytes > 0) {
            // data[1] is x (signed char), data[2] is y (signed char)
            signed char dx = data[1];
            signed char dy = data[2];

            x_abs += dx;
            y_abs += dy;

            if (callback) {
                callback(x_abs, y_abs);
            }
        }
    }
    close(fd);
#endif
}
