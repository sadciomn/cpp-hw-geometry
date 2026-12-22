#include "point.hpp"
#include <cmath>

// Constructors

Point::Point(double x, double y) : x(x), y(y) {} // constructor that takes x and y coordinates


// Point comparisons

bool operator==(const Point& lhs, const Point& rhs) { return lhs.x == rhs.x && lhs.y == rhs.y; }

bool operator!=(const Point& lhs, const Point& rhs) { return !(lhs == rhs); }


// Distance between points

double Distance(const Point& a, const Point& b) { return std::hypot(a.x - b.x, a.y - b.y); }
