#pragma once
#include "MyVector.h"

struct MyPoint {
    double x, y, z;

    MyPoint(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    void printPoint() {
        std::cout << x << ", " << y << ", " << z << ";";
    }
};