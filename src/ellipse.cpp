#include "ellipse.hpp"
#include <stdexcept>


// Constructors

Ellipse::Ellipse(const Point& first_focus, const Point& second_focus, double distance_sum)
    : first_focus(first_focus), second_focus(second_focus), distance_sum(distance_sum) {};


// Ellipse properties

std::pair<Point, Point> Ellipse::Focuses() const { return {first_focus, second_focus}; }
std::pair<Line, Line> Ellipse::Directrices() const
{
    const Point center = Center();
    const Vector axis(first_focus, second_focus);
    const double length = Distance(first_focus, second_focus);

    if (length == 0.0)
    {
        throw std::domain_error("A circle has no finite directrices");
    }

    const Vector direction(axis.x / length, axis.y / length);
    const double distance = distance_sum / (2.0 * Eccentricity());
    const Vector offset(direction.x * distance, direction.y * distance);

    const Point first_point(center.x - offset.x, center.y - offset.y);
    const Point second_point(center.x + offset.x, center.y + offset.y);

    const Vector perpendicular(-direction.y, direction.x);

    const Point first_end(first_point.x + perpendicular.x, first_point.y + perpendicular.y);
    const Line first_line(first_point, first_end);

    const Point second_end(second_point.x + perpendicular.x, second_point.y + perpendicular.y);
    const Line second_line(second_point, second_end);

    return {first_line, second_line};
}

double Ellipse::Eccentricity() const { return Distance(first_focus, second_focus) / distance_sum; }
Point Ellipse::Center() const
{
    return Point((first_focus.x + second_focus.x) / 2, (first_focus.y + second_focus.y) / 2);
}


// Perimeter and area

double Ellipse::Perimeter() const
{
    const double a = distance_sum / 2;
    return 4 * a * std::comp_ellint_2(Eccentricity());
}
double Ellipse::Area() const
{
    const double a = distance_sum / 2;
    const double c = Distance(first_focus, second_focus) / 2;
    const double b = std::sqrt(a * a - c * c);

    return std::numbers::pi * a * b;
}


// Shape comparisons

bool Ellipse::operator==(const Shape& another) const
{
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr)
    {
        return false;
    }

    constexpr double eps = 1e-9;

    const bool direct =
        Distance(first_focus, other->first_focus) <= eps && Distance(second_focus, other->second_focus) <= eps;

    const bool reversed =
        Distance(first_focus, other->second_focus) <= eps && Distance(second_focus, other->first_focus) <= eps;

    return (direct || reversed) && std::abs(distance_sum - other->distance_sum) <= eps;
}
bool Ellipse::IsCongruentTo(const Shape& another) const
{
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr)
    {
        return false;
    }

    constexpr double eps = 1e-9;

    return std::abs(distance_sum - other->distance_sum) <= eps &&
           std::abs(Distance(first_focus, second_focus) - Distance(other->first_focus, other->second_focus)) <= eps;
}
bool Ellipse::IsSimilarTo(const Shape& another) const
{
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr)
    {
        return false;
    }

    constexpr double eps = 1e-9;

    return std::abs(Eccentricity() - other->Eccentricity()) <= eps;
}


// Point containment

bool Ellipse::ContainsPoint(const Point& point) const
{
    constexpr double eps = 1e-9;

    return Distance(point, first_focus) + Distance(point, second_focus) <= distance_sum + eps;
}


// Transformations

void Ellipse::Rotate(const Point& center, double angle)
{
    const double radians = angle * std::numbers::pi / 180.0;
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);

    for (Point* focus : {&first_focus, &second_focus})
    {
        const Vector offset(center, *focus);

        focus->x = center.x + offset.x * cosine - offset.y * sine;
        focus->y = center.y + offset.x * sine + offset.y * cosine;
    }
}
void Ellipse::Reflect(const Point& center) { Scale(center, -1.0); }
void Ellipse::Reflect(const Line& axis)
{
    first_focus = axis.ReflectedPoint(first_focus);
    second_focus = axis.ReflectedPoint(second_focus);
}
void Ellipse::Scale(const Point& center, double coefficient)
{
    for (Point* focus : {&first_focus, &second_focus})
    {
        const Vector offset(center, *focus);

        focus->x = center.x + coefficient * offset.x;
        focus->y = center.y + coefficient * offset.y;
    }

    distance_sum *= std::abs(coefficient);
}
