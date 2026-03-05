#pragma once

#include <math.h>
#define _USE_MATH_DEFINES

#include "MyVector.h"
#include "MyPoint.h"

#define EPS 1e-12

enum GeometryType
{
	circle,
	ellipse,
	helix
};

class GeometryObj
{
public:
	virtual MyPoint getPoint(double t) const = 0;
	virtual MyVector getDerivative(double t) const = 0;
	virtual GeometryType getType() const = 0;

	virtual ~GeometryObj() = default;
};

class Circle : public GeometryObj
{
	double radius;
public:
	Circle(double r) : radius(r) {
		if (r < EPS) {
			throw std::invalid_argument("Circle radius must be positive");
		}
	};

	MyPoint getPoint(double t) const override {
		return MyPoint(radius * cos(t), radius * sin(t), 0.0);
	}

	MyVector getDerivative(double t) const override {
		return MyVector(-radius * sin(t), radius * cos(t), 0.0);
	}

	GeometryType getType() const override { return circle; }

	double getRadius() const { return radius; }
};

class Ellipse : public GeometryObj
{
	double a, b;
public:
	Ellipse(double semiaxisA, double semiaxisB) {
		
		if (semiaxisA < EPS || semiaxisB < EPS) {
			throw std::invalid_argument("Ellipse semiaxis must be positive");
		}
		
		if (semiaxisA > semiaxisB) {
			a = semiaxisA;
			b = semiaxisB;
		}
		else{
			b = semiaxisA;
			a = semiaxisB;
		}
	}

	MyPoint getPoint(double t) const override {
		return MyPoint(a * cos(t), b * sin(t), 0.0);
	}

	MyVector getDerivative(double t) const override {
		return MyVector(-a * sin(t), b * cos(t), 0.0);
	}

	GeometryType getType() const override { return ellipse; }
};

class Helix : public GeometryObj
{
	double radius, step;
public:
	Helix(double r, double s):radius(r), step(s) {
		if (r < EPS || s < EPS) {
			throw std::invalid_argument("Helix radius and step must be positive");
		}
	}

	MyPoint getPoint(double t) const override {
		return MyPoint(radius * cos(t), radius * sin(t), (step / (2 * M_PI)) * t);
	}

	MyVector getDerivative(double t) const override {
		return MyVector(-radius * sin(t), radius * cos(t), step / (2 * M_PI));
	}

	GeometryType getType() const override { return helix; }
};
