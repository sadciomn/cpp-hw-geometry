#include "ellipse.hpp"
#include <stdexcept>

// Constructors

Ellipse::Ellipse(const Point& firstFocus, const Point& secondFocus,
                 double distanceSum) // constructor that takes two foci and the sum of distances
{
    throw std::logic_error("TODO: Ellipse::Ellipse");
}


// Ellipse properties

std::pair<Point, Point> Ellipse::Focuses() const
{
    throw std::logic_error("TODO: Ellipse::Focuses");
}

std::pair<Line, Line> Ellipse::Directrices() const
{
    throw std::logic_error("TODO: Ellipse::Directrices");
}

double Ellipse::Eccentricity() const
{
    throw std::logic_error("TODO: Ellipse::Eccentricity");
}

Point Ellipse::Center() const
{
    throw std::logic_error("TODO: Ellipse::Center");
}


// Perimeter and area

double Ellipse::Perimeter() const
{
    throw std::logic_error("TODO: Ellipse::Perimeter");
}

double Ellipse::Area() const
{
    throw std::logic_error("TODO: Ellipse::Area");
}


// Shape comparisons

bool Ellipse::operator==(const Shape& another) const
{
    throw std::logic_error("TODO: Ellipse::operator==");
}

bool Ellipse::IsCongruentTo(const Shape& another) const
{
    throw std::logic_error("TODO: Ellipse::IsCongruentTo");
}

bool Ellipse::IsSimilarTo(const Shape& another) const
{
    throw std::logic_error("TODO: Ellipse::IsSimilarTo");
}


// Point containment

bool Ellipse::ContainsPoint(const Point& point) const
{
    throw std::logic_error("TODO: Ellipse::ContainsPoint");
}


// Transformations

void Ellipse::Rotate(const Point& center, double angle)
{
    throw std::logic_error("TODO: Ellipse::Rotate");
}

void Ellipse::Reflect(const Point& center)
{
    throw std::logic_error("TODO: Ellipse::Reflect");
}

void Ellipse::Reflect(const Line& axis)
{
    throw std::logic_error("TODO: Ellipse::Reflect");
}

void Ellipse::Scale(const Point& center, double coefficient)
{
    throw std::logic_error("TODO: Ellipse::Scale");
}
