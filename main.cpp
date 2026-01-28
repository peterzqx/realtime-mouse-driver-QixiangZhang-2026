#include <iostream>
#include <string>
#include "MouseDriver.h"
#include "CoordinatePrinter.h"

int main() {
    MouseDriver driver;
    CoordinatePrinter printer;

    std::cout << "Starting Mouse Driver Demo..." << std::endl;
    std::cout << "Press ENTER to stop the program." << std::endl;

    // Connect callback using a lambda
    driver.setCallback([&printer](float x, float y) {
        printer.printxy(x, y);
    });

    // Start the thread
    driver.start();

    // Wait for user input to stop (Blocking the main thread)
    std::cin.get();

    std::cout << "\nStopping driver..." << std::endl;
    driver.stop();
    std::cout << "Exited gracefully." << std::endl;

    return 0;
}
