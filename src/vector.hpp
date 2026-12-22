#pragma once

#include "point.hpp"

struct Vector
{
    double x;
    double y;

    // Constructors

    Vector(double x, double y);
    Vector(const Point& from, const Point& to);
};


// Vector arithmetic

Vector operator+(const Vector& lhs, const Vector& rhs);
Vector operator-(const Vector& lhs, const Vector& rhs);


// Dot and cross products

double DotProduct(const Vector& lhs, const Vector& rhs);
double CrossProduct(const Vector& lhs, const Vector& rhs);
