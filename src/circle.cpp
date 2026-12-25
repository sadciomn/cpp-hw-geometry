#include "circle.hpp"


// Constructors

Circle::Circle(const Point& center, double radius) : Ellipse(center, center, 2 * radius) {}


// Radius

double Circle::Radius() const { return distance_sum / 2; }
