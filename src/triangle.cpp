#include "triangle.hpp"
#include "vector.hpp"
#include <cmath>
#include <stdexcept>


// Constructors

Triangle::Triangle(const Point& a, const Point& b, const Point& c) : Polygon{a, b, c} {}


// Inscribed and circumscribed circles

Circle Triangle::CircumscribedCircle() const
{
    const std::vector<Point>& points = GetVertices();

    const Point& a = points[0];
    const Point& b = points[1];
    const Point& c = points[2];

    const Vector ab(a, b);
    const Vector ac(a, c);
    const Vector bc(b, c);

    const Point middle((a.x + b.x) / 2, (a.y + b.y) / 2);
    const Vector perpendicular(-ab.y, ab.x);

    const double k = DotProduct(ac, bc) / (2 * CrossProduct(ab, ac));

    const Point center(middle.x + k * perpendicular.x, middle.y + k * perpendicular.y);

    return Circle(center, Distance(center, a));
}

Circle Triangle::InscribedCircle() const
{
    const std::vector<Point>& points = GetVertices();
    const Vector ab(points[0], points[1]);
    const Vector ac(points[0], points[2]);
    const double double_area = std::abs(CrossProduct(ab, ac));

    if (double_area == 0)
    {
        throw std::domain_error("Triangle has no incircle");
    }

    const double a = Distance(points[1], points[2]);
    const double b = Distance(points[0], points[2]);
    const double c = Distance(points[0], points[1]);
    const double perimeter = a + b + c;

    const Point center(points[0].x + (b * ab.x + c * ac.x) / perimeter,
                       points[0].y + (b * ab.y + c * ac.y) / perimeter);

    return Circle(center, double_area / perimeter);
}


// Triangle centers

Point Triangle::Centroid() const
{
    const std::vector<Point>& points = GetVertices();
    return Point((points[0].x + points[1].x + points[2].x) / 3, (points[0].y + points[1].y + points[2].y) / 3);
}

Point Triangle::Orthocenter() const
{
    const Point centroid = Centroid();
    const Point circumcenter = CircumscribedCircle().Center();

    return Point(3 * centroid.x - 2 * circumcenter.x, 3 * centroid.y - 2 * circumcenter.y);
}


// Euler line and nine-point circle

Line Triangle::EulerLine() const
{
    const Point centroid = Centroid();
    const Point circumcenter = CircumscribedCircle().Center();
    const Point orthocenter = Orthocenter();
    constexpr double eps = 1e-9;

    if (Distance(centroid, circumcenter) > eps)
    {
        return Line(centroid, circumcenter);
    }

    if (Distance(centroid, orthocenter) > eps)
    {
        return Line(centroid, orthocenter);
    }

    if (Distance(circumcenter, orthocenter) > eps)
    {
        return Line(circumcenter, orthocenter);
    }

    throw std::domain_error("All three centers coincide: infinitely many Euler lines");
}

Circle Triangle::NinePointsCircle() const
{
    const Circle circle = CircumscribedCircle();
    const Point o = circle.Center();
    const Point h = Orthocenter();

    const Point center((o.x + h.x) / 2, (o.y + h.y) / 2);

    return Circle(center, circle.Radius() / 2);
}
