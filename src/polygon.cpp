#include "polygon.hpp"
#include <stdexcept>

// Constructors

Polygon::Polygon(const std::vector<Point>& vertices) // constructor that takes a vector of vertices
{
    throw std::logic_error("TODO: Polygon::Polygon");
}

Polygon::Polygon(std::initializer_list<Point> vertices) // constructor that takes a list of vertices
{
    throw std::logic_error("TODO: Polygon::Polygon");
}


// Vertices and convexity

std::size_t Polygon::VerticesCount() const
{
    throw std::logic_error("TODO: Polygon::VerticesCount");
}

const std::vector<Point>& Polygon::GetVertices() const
{
    throw std::logic_error("TODO: Polygon::GetVertices");
}

bool Polygon::IsConvex() const
{
    throw std::logic_error("TODO: Polygon::IsConvex");
}


// Perimeter and area

double Polygon::Perimeter() const
{
    throw std::logic_error("TODO: Polygon::Perimeter");
}

double Polygon::Area() const
{
    throw std::logic_error("TODO: Polygon::Area");
}


// Shape comparisons

bool Polygon::operator==(const Shape& another) const
{
    throw std::logic_error("TODO: Polygon::operator==");
}

bool Polygon::IsCongruentTo(const Shape& another) const
{
    throw std::logic_error("TODO: Polygon::IsCongruentTo");
}

bool Polygon::IsSimilarTo(const Shape& another) const
{
    throw std::logic_error("TODO: Polygon::IsSimilarTo");
}


// Point containment

bool Polygon::ContainsPoint(const Point& point) const
{
    throw std::logic_error("TODO: Polygon::ContainsPoint");
}


// Transformations

void Polygon::Rotate(const Point& center, double angle)
{
    throw std::logic_error("TODO: Polygon::Rotate");
}

void Polygon::Reflect(const Point& center)
{
    throw std::logic_error("TODO: Polygon::Reflect");
}

void Polygon::Reflect(const Line& axis)
{
    throw std::logic_error("TODO: Polygon::Reflect");
}

void Polygon::Scale(const Point& center, double coefficient)
{
    throw std::logic_error("TODO: Polygon::Scale");
}
