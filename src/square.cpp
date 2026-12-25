#include "square.hpp"
#include <stdexcept>


// Constructors

Square::Square(const Point& a, const Point& c) : Rectangle(a, c, 1) {}


// Inscribed and circumscribed circles

Circle Square::CircumscribedCircle() const
{
    const Point center = Center();

    return Circle(center, Distance(center, GetVertices()[0]));
}

Circle Square::InscribedCircle() const
{
    const std::vector<Point>& points = GetVertices();
    const double radius = Distance(points[0], points[1]) / 2;

    return Circle(Center(), radius);
}
