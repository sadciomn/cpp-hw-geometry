#include "circle.hpp"
#include <stdexcept>

// Constructors

Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2 * radius) // constructor that takes a center and a radius
{
    throw std::logic_error("TODO: Circle::Circle");
}


// Radius

double Circle::Radius() const
{
    throw std::logic_error("TODO: Circle::Radius");
}
