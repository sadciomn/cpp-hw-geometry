#include "triangle.hpp"
#include <stdexcept>

// Constructors

Triangle::Triangle(const Point& a, const Point& b, const Point& c)
    : Polygon{a, b, c} // constructor that takes three vertices
{
    throw std::logic_error("TODO: Triangle::Triangle");
}


// Inscribed and circumscribed circles

Circle Triangle::CircumscribedCircle() const
{
    throw std::logic_error("TODO: Triangle::CircumscribedCircle");
}

Circle Triangle::InscribedCircle() const
{
    throw std::logic_error("TODO: Triangle::InscribedCircle");
}


// Triangle centers

Point Triangle::Centroid() const
{
    throw std::logic_error("TODO: Triangle::Centroid");
}

Point Triangle::Orthocenter() const
{
    throw std::logic_error("TODO: Triangle::Orthocenter");
}


// Euler line and nine-point circle

Line Triangle::EulerLine() const
{
    throw std::logic_error("TODO: Triangle::EulerLine");
}

Circle Triangle::NinePointsCircle() const
{
    throw std::logic_error("TODO: Triangle::NinePointsCircle");
}
