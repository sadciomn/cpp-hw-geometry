#include "rectangle.hpp"
#include <stdexcept>

// Constructors

Rectangle::Rectangle(const Point& a, const Point& c, double ratio)
    : Polygon{} // TODO: pass all four vertices to Polygon
{
    throw std::logic_error("TODO: Rectangle::Rectangle");
}


// Center and diagonals

Point Rectangle::Center() const
{
    throw std::logic_error("TODO: Rectangle::Center");
}

std::pair<Line, Line> Rectangle::Diagonals() const
{
    throw std::logic_error("TODO: Rectangle::Diagonals");
}
