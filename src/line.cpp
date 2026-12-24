#include "line.hpp"
#include <cmath>
#include <stdexcept>


// Constructors

Line::Line(const Point& from, const Point& to)
    : Line(static_cast<long double>(to.y) - from.y, static_cast<long double>(from.x) - to.x, from)
{
}

Line::Line(double slope, double intercept) : Line(slope, -1.0, Point(0.0, intercept)) {}

Line::Line(const Point& point, double slope) : Line(slope, -1.0, point) {}

Line::Line(long double normal_x, long double normal_y, const Point& point)
{
    const long double length = std::hypot(normal_x, normal_y);

    if (length == 0.0L || !std::isfinite(length))
    {
        throw std::invalid_argument("Line requires a nonzero finite normal");
    }

    // Choose the same sign when the defining points are reversed.
    const bool reverse = normal_x < 0.0L || (normal_x == 0.0L && normal_y < 0.0L);
    const long double divisor = reverse ? -length : length;
    const long double unit_x = normal_x / divisor;
    const long double unit_y = normal_y / divisor;

    a_ = static_cast<double>(unit_x);
    b_ = static_cast<double>(unit_y);
    c_ = static_cast<double>(-(unit_x * point.x + unit_y * point.y));
}


// Reflection

Point Line::ReflectedPoint(const Point& point) const
{
    const double signed_distance = a_ * point.x + b_ * point.y + c_;
    return Point(point.x - 2 * signed_distance * a_, point.y - 2 * signed_distance * b_);
}


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs)
{
    constexpr double eps = 1e-9;
    const double sign = lhs.a_ * rhs.a_ + lhs.b_ * rhs.b_ < 0.0 ? -1.0 : 1.0;

    return std::abs(lhs.a_ - sign * rhs.a_) <= eps && std::abs(lhs.b_ - sign * rhs.b_) <= eps &&
           std::abs(lhs.c_ - sign * rhs.c_) <= eps;
}

bool operator!=(const Line& lhs, const Line& rhs) { return !(lhs == rhs); }


// Distances between points and lines

double Distance(const Point& point, const Line& line)
{
    return std::abs(line.a_ * point.x + line.b_ * point.y + line.c_);
}

double Distance(const Line& line, const Point& point) { return Distance(point, line); }
