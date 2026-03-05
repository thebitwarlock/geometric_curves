#pragma once
#include <iostream>
#include <cmath>

struct MyVector {
    double x, y, z;

    MyVector(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

    double length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    void printVector() {
        std::cout << x << ", " << y << ", " << z <<";";
    }
};