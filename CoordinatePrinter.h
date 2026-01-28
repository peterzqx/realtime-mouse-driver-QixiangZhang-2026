#ifndef COORDINATEPRINTER_H
#define COORDINATEPRINTER_H

#include <iostream>

class CoordinatePrinter {
public:
    void printxy(float x, float y) {
        // Using \r to overwrite the line for a cleaner realtime output
        std::cout << "Mouse Coordinates -> X: " << x << ", Y: " << y << "      \r" << std::flush;
    }
};

#endif
