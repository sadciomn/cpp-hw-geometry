#pragma once

#include "point.hpp"

class Line
{
  public:
    // Constructors

    Line(const Point& a, const Point& b);
    Line(double slope, double intercept);
    Line(const Point& point, double slope);
};


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs);
bool operator!=(const Line& lhs, const Line& rhs);


// Distances between points and lines

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
