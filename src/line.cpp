#include "line.hpp"
#include <stdexcept>

// Constructors

Line::Line(const Point& a, const Point& b) // constructor that takes two points
{
    throw std::logic_error("TODO: Line::Line");
}

Line::Line(double slope, double intercept) // constructor that takes a slope and an intercept
{
    throw std::logic_error("TODO: Line::Line");
}

Line::Line(const Point& point, double slope) // constructor that takes a point and a slope
{
    throw std::logic_error("TODO: Line::Line");
}


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs)
{
    throw std::logic_error("TODO: operator==");
}

bool operator!=(const Line& lhs, const Line& rhs)
{
    throw std::logic_error("TODO: operator!=");
}


// Distances between points and lines

double Distance(const Point& point, const Line& line)
{
    throw std::logic_error("TODO: Distance");
}

double Distance(const Line& line, const Point& point)
{
    throw std::logic_error("TODO: Distance");
}
