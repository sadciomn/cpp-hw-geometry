#include "vector.hpp"

// Constructors

Vector::Vector(double x, double y) : x(x), y(y) {} // constructor that takes two components

Vector::Vector(const Point& from, const Point& to)
    : x(to.x - from.x), y(to.y - from.y) {} // constructor that takes a start and an end point


// Vector arithmetic

Vector operator+(const Vector& lhs, const Vector& rhs) { return Vector(lhs.x + rhs.x, lhs.y + rhs.y); }

Vector operator-(const Vector& lhs, const Vector& rhs) { return Vector(lhs.x - rhs.x, lhs.y - rhs.y); }


// Dot and cross products

double DotProduct(const Vector& lhs, const Vector& rhs) { return lhs.x * rhs.x + lhs.y * rhs.y; }

double CrossProduct(const Vector& lhs, const Vector& rhs) { return lhs.x * rhs.y - lhs.y * rhs.x; }
