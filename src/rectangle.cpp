#include "rectangle.hpp"
#include "vector.hpp"
#include <algorithm>
#include <stdexcept>


// Constructors

namespace
{
std::vector<Point> get_rectangle_vertices(const Point& a, const Point& c, double ratio)
{
    const Vector ac(a, c);
    const double k = std::min(ratio, 1.0 / ratio);
    const double divisor = 1.0 + k * k;

    const Vector ab((ac.x + k * ac.y) / divisor, (ac.y - k * ac.x) / divisor);
    const Point b(a.x + ab.x, a.y + ab.y);
    const Point d(c.x - ab.x, c.y - ab.y);

    return {a, b, c, d};
}
} // namespace

Rectangle::Rectangle(const Point& a, const Point& c, double ratio) : Polygon(get_rectangle_vertices(a, c, ratio)) {}


// Center and diagonals

Point Rectangle::Center() const
{
    const std::vector<Point>& points = GetVertices();
    return Point((points[0].x + points[2].x) / 2, (points[0].y + points[2].y) / 2);
}
std::pair<Line, Line> Rectangle::Diagonals() const
{
    const std::vector<Point>& points = GetVertices();
    return {Line(points[0], points[2]), Line(points[1], points[3])};
}
