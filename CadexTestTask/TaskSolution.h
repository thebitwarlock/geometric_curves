#pragma once
#include <chrono>
#include <random>

#include <math.h>
#define _USE_MATH_DEFINES

#include "Geometry.h"

#define CENTER_MIN -10.0
#define CENTER_MAX 10.0
#define RADIUS_MIN 0.5
#define RADIUS_MAX 10.0
#define AXIS_MIN 0.5
#define AXIS_MAX 10.0
#define STEP_MIN 0.5
#define STEP_MAX 5.0
#define MIN_LENGTH 1e-6

static std::mt19937& getRNG() {
    static std::mt19937 rng(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count()));
    return rng;
}

Circle createRandCircle() {
    auto& rng = getRNG();
    std::uniform_real_distribution<double> radiusDist(RADIUS_MIN, RADIUS_MAX);

    return Circle(radiusDist(rng));
}

Ellipse createRandEllipse() {
    auto& rng = getRNG();
    std::uniform_real_distribution<double> axisDist(AXIS_MIN, AXIS_MAX);

    return Ellipse(axisDist(rng), axisDist(rng));
}

Helix createRandHelix() {
    auto& rng = getRNG();

    std::uniform_real_distribution<double> radiusDist(RADIUS_MIN, RADIUS_MAX);
    std::uniform_real_distribution<double> stepDist(STEP_MIN, STEP_MAX);

    return Helix(radiusDist(rng), stepDist(rng));
}

bool comparator_function(const std::shared_ptr<Circle>& c1, const std::shared_ptr<Circle>& c2) {
    return c1->getRadius() < c2->getRadius();
}

void pointsAndDirivativs() {
    /*2. Populate a container(e.g.vector or list) of objects of these types created in random manner with
    random parameters. Ensure that the container will contain objects of all supported types.*/

    std::vector<std::shared_ptr<GeometryObj>> curves;

    auto& rng = getRNG();
    std::uniform_int_distribution<int> typeDist(0, 2);
    int totalCount = 15;

    for (int i = 0; i < totalCount - 3; i++) {
        
        switch (typeDist(rng))
        {
        case circle:
            curves.push_back(std::make_shared<Circle>(createRandCircle()));
            break;
        case ellipse:
            curves.push_back(std::make_shared<Ellipse>(createRandEllipse()));
            break;
        case helix:
            curves.push_back(std::make_shared<Helix>(createRandHelix()));
            break;
        }
    }

    curves.push_back(std::make_shared<Circle>(createRandCircle()));
    curves.push_back(std::make_shared<Ellipse>(createRandEllipse()));
    curves.push_back(std::make_shared<Helix>(createRandHelix()));

    /*3. Print coordinates of points and derivatives of all curves in the container at t = PI / 4.*/
    double t = M_PI / 4.0;

    for (const auto& ptr : curves) {

        MyPoint p = ptr->getPoint(t);
        MyVector v = ptr->getDerivative(t);

        switch (ptr->getType())
        {
        case circle:
            std::cout << "Circle " << ptr << "\n";
            break;
        case ellipse:
            std::cout << "Ellipse " << ptr << "\n";
            break;
        case helix:
            std::cout << "Helix " << ptr << "\n";
            break;
        }

        std::cout << "\tPoint(t): ";
        p.printPoint();
        std::cout << "\n";

        std::cout << "\tDirivative(t): ";
        v.printVector();
        std::cout << "\n";
    }
    std::cout << "\n";

    /*4. Populate a second container that would contain only circles from the first container. Make sure the
    second container shares(i.e. not clones) circles of the first one, e.g.via pointers.*/
    std::vector<std::shared_ptr<Circle>> circles;
    for (const auto& ptr : curves) {
        auto circlePtr = std::dynamic_pointer_cast<Circle>(ptr);
        if (circlePtr) {
            circles.push_back(circlePtr);
        }
    }

    /*5. Sort the second container in the ascending order of circles’ radii.That is, the first element has the
    smallest radius, the last - the greatest.*/
    std::sort(circles.begin(), circles.end(), comparator_function);

    for (const auto& ptr : circles) {
        std::cout << ptr << " r = " << ptr->getRadius() << "\n";
    }

    double rSum = 0.0;
    for (const auto& c : circles) {
        rSum += c->getRadius();
    }

    std::cout << "Radius sum: " << rSum << "\n";
}