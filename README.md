# Geometric Curves

A small C++ program that demonstrates polymorphism with 3D geometric curves: circles, ellipses, and helixes. The program creates random curves, computes points and derivatives at t = π/4, filters circles into a separate container, sorts them by radius, and calculates the total sum of radii.

## Task Requirements

1. Support three curve types: Circle, Ellipse, Helix (simplified definitions: circles and ellipses lie in the XoY plane, helixes are spatial with step along Z).
2. Populate a container with randomly generated objects of all types.
3. Print point coordinates and first derivatives at t = π/4 for all curves.
4. Create a second container sharing only the circles.
5. Sort the second container by ascending radius.
6. Compute the total sum of radii in the second container.

## Project Structure

- `CadexTestTask.sln` – Visual Studio solution file.
- `CadexTestTask.vcxproj` / `.filters` – Visual Studio project files.
- `CadexTestTask.cpp` – Main program entry point.
- `TaskSolution.h` – Contains the solution function.
- `Geometry.h` – Defines base class `GeometryObj` and derived classes `Circle`, `Ellipse`, `Helix`.
- `MyPoint.h` / `MyVector.h` – Simple 3D point and vector classes.
