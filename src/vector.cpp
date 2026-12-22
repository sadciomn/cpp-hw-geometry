#include "vector.hpp"
#include <stdexcept>

// Constructors

Vector::Vector(double x, double y) // constructor that takes two components
{
    throw std::logic_error("TODO: Vector::Vector");
}

Vector::Vector(const Point& from, const Point& to) // constructor that takes a start and an end point
{
    throw std::logic_error("TODO: Vector::Vector");
}


// Vector arithmetic

Vector operator+(const Vector& lhs, const Vector& rhs)
{
    throw std::logic_error("TODO: operator+");
}

Vector operator-(const Vector& lhs, const Vector& rhs)
{
    throw std::logic_error("TODO: operator-");
}


// Dot and cross products

double DotProduct(const Vector& lhs, const Vector& rhs)
{
    throw std::logic_error("TODO: DotProduct");
}

double CrossProduct(const Vector& lhs, const Vector& rhs)
{
    throw std::logic_error("TODO: CrossProduct");
}
