#include "polygon.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

// Constructors

Polygon::Polygon(const std::vector<Point>& vertices) : vertices_(vertices) {}

Polygon::Polygon(std::initializer_list<Point> vertices) : vertices_(vertices) {}


// Vertices and convexity

std::size_t Polygon::VerticesCount() const { return vertices_.size(); }
const std::vector<Point>& Polygon::GetVertices() const { return vertices_; }

bool Polygon::IsConvex() const
{
    const std::size_t count = VerticesCount();
    if (count < 3)
    {
        return false;
    }

    double previous = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % count];
        const Point& c = vertices_[(i + 2) % count];

        const Vector ab(a, b);
        const Vector bc(b, c);
        const double current = CrossProduct(ab, bc);

        if (i > 0 && (current > 0) != (previous > 0))
        {
            return false;
        }
        previous = current;
    }

    return true;
}


// Perimeter and area

double Polygon::Perimeter() const
{
    const std::size_t count = VerticesCount();
    double perimeter = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % count];
        perimeter += Distance(a, b);
    }

    return perimeter;
}

double Polygon::Area() const
{
    const std::size_t count = VerticesCount();
    double double_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % count];
        double_area += a.x * b.y - a.y * b.x;
    }

    return std::abs(double_area) / 2.0;
}


// Shape comparisons

bool Polygon::operator==(const Shape& another) const
{
    constexpr double eps = 1e-9;
    const Polygon* other = dynamic_cast<const Polygon*>(&another);
    const std::size_t count = VerticesCount();
    if (other == nullptr || other->VerticesCount() != count)
    {
        return false;
    }
    if (count == 0)
    {
        return true;
    }

    const std::vector<Point>& points = other->GetVertices();
    std::size_t start = 0;
    while (start < count && Distance(points[start], vertices_[0]) > eps)
    {
        ++start;
    }
    if (start == count)
    {
        return false;
    }

    bool forward = true;
    bool backward = true;
    for (std::size_t i = 1; i < count; ++i)
    {
        if (Distance(vertices_[i], points[(start + i) % count]) > eps)
        {
            forward = false;
        }
        if (Distance(vertices_[i], points[(start + count - i) % count]) > eps)
        {
            backward = false;
        }
    }

    return forward || backward;
}


// Congruence and similarity

namespace
{
struct Side
{
    double length;
    double dot;
    double cross;
};

std::vector<Side> get_sides(const std::vector<Point>& points)
{
    const std::size_t count = points.size();
    std::vector<Side> sides;
    sides.reserve(count);

    for (std::size_t i = 0; i < count; ++i)
    {
        const Point& a = points[i];
        const Point& b = points[(i + 1) % count];
        const Point& c = points[(i + 2) % count];

        const double length = Distance(a, b);
        const double next_length = Distance(b, c);

        const Vector ab((b.x - a.x) / length, (b.y - a.y) / length);
        const Vector bc((c.x - b.x) / next_length, (c.y - b.y) / next_length);
        sides.push_back({length, DotProduct(ab, bc), CrossProduct(ab, bc)});
    }

    return sides;
}

bool match_sides(const std::vector<Side>& first, const std::vector<Side>& second, double scale)
{
    constexpr double eps = 1e-9;
    const std::size_t count = first.size();

    for (std::size_t start = 0; start < count; ++start)
    {
        bool direct = true;
        bool reflected = true;

        for (std::size_t i = 0; i < count; ++i)
        {
            const Side& a = first[i];
            const Side& b = second[(start + i) % count];
            const double scaled_length = b.length * scale;
            const double length_tolerance = eps * std::max(a.length, scaled_length);

            if (std::abs(a.length - scaled_length) > length_tolerance || std::abs(a.dot - b.dot) > eps)
            {
                direct = false;
                reflected = false;
                break;
            }
            if (std::abs(a.cross - b.cross) > eps)
            {
                direct = false;
            }
            if (std::abs(a.cross + b.cross) > eps)
            {
                reflected = false;
            }
        }

        if (direct || reflected)
        {
            return true;
        }
    }

    return false;
}

bool match_polygons(const Polygon& polygon, const Shape& another, bool allow_scaling)
{
    const Polygon* other = dynamic_cast<const Polygon*>(&another);
    if (other == nullptr || other->VerticesCount() != polygon.VerticesCount())
    {
        return false;
    }
    if (polygon.VerticesCount() < 2)
    {
        return true;
    }

    double scale = 1.0;
    if (allow_scaling)
    {
        scale = polygon.Perimeter() / other->Perimeter();
    }

    const std::vector<Side> first = get_sides(polygon.GetVertices());
    std::vector<Point> points = other->GetVertices();

    if (match_sides(first, get_sides(points), scale))
    {
        return true;
    }

    std::reverse(points.begin(), points.end());
    return match_sides(first, get_sides(points), scale);
}
} // namespace

bool Polygon::IsCongruentTo(const Shape& another) const { return match_polygons(*this, another, false); }
bool Polygon::IsSimilarTo(const Shape& another) const { return match_polygons(*this, another, true); }


// Point containment

bool Polygon::ContainsPoint(const Point& point) const
{
    constexpr double eps = 1e-9;
    bool inside = false;

    const std::size_t count = VerticesCount();

    for (std::size_t i = 0; i < count; ++i)
    {
        const Point& a = vertices_[i];
        const Point& b = vertices_[(i + 1) % count];

        const Vector ab(a, b);
        const Vector ap(a, point);
        const Vector bp(b, point);

        const double cross = CrossProduct(ab, ap);

        if (Distance(a, point) <= eps)
        {
            return true;
        }

        if (std::abs(cross) <= eps * Distance(a, b) && DotProduct(ap, bp) <= 0)
        {
            return true;
        }

        if ((a.y > point.y) != (b.y > point.y))
        {
            if ((cross > 0) == (ab.y > 0))
            {
                inside = !inside;
            }
        }
    }

    return inside;
}


// Transformations

void Polygon::Rotate(const Point& center, double angle)
{
    const double radians = angle * std::numbers::pi / 180.0;
    const double cos = std::cos(radians);
    const double sin = std::sin(radians);

    for (Point& point : vertices_)
    {
        const Vector offset(center, point);
        point.x = center.x + offset.x * cos - offset.y * sin;
        point.y = center.y + offset.x * sin + offset.y * cos;
    }
}

void Polygon::Reflect(const Point& center) { Scale(center, -1.0); }

void Polygon::Reflect(const Line& axis)
{
    for (Point& point : vertices_)
    {
        point = axis.ReflectedPoint(point);
    }
}

void Polygon::Scale(const Point& center, double coefficient)
{
    for (Point& point : vertices_)
    {
        const Vector offset(center, point);
        point.x = center.x + coefficient * offset.x;
        point.y = center.y + coefficient * offset.y;
    }
}
