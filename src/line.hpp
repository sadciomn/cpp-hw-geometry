#pragma once

#include "point.hpp"

class Line
{
  public:
    // Constructors

    Line(const Point& a, const Point& b);
    Line(double slope, double intercept);
    Line(const Point& point, double slope);

  private:
    Line(long double normalX, long double normalY, const Point& point);

    friend bool operator==(const Line& lhs, const Line& rhs);
    friend double Distance(const Point& point, const Line& line);

    double a;
    double b;
    double c;
};


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs);
bool operator!=(const Line& lhs, const Line& rhs);


// Distances between points and lines

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
