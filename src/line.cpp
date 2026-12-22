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

Line::Line(long double normalX, long double normalY, const Point& point)
{
    const long double length = std::hypot(normalX, normalY);
    if (length == 0.0L || !std::isfinite(length))
    {
        throw std::invalid_argument("Line requires a nonzero finite normal");
    }

    // Choose the same sign when the defining points are reversed.
    const bool reverse = normalX < 0.0L || (normalX == 0.0L && normalY < 0.0L);
    const long double divisor = reverse ? -length : length;
    const long double unitX = normalX / divisor;
    const long double unitY = normalY / divisor;
    a = static_cast<double>(unitX);
    b = static_cast<double>(unitY);
    c = static_cast<double>(-(unitX * point.x + unitY * point.y));
}


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs)
{
    constexpr double eps = 1e-9;
    const double sign = lhs.a * rhs.a + lhs.b * rhs.b < 0.0 ? -1.0 : 1.0;
    return std::abs(lhs.a - sign * rhs.a) <= eps && std::abs(lhs.b - sign * rhs.b) <= eps &&
           std::abs(lhs.c - sign * rhs.c) <= eps;
}

bool operator!=(const Line& lhs, const Line& rhs) { return !(lhs == rhs); }


// Distances between points and lines

double Distance(const Point& point, const Line& line) { return std::abs(line.a * point.x + line.b * point.y + line.c); }

double Distance(const Line& line, const Point& point) { return Distance(point, line); }
