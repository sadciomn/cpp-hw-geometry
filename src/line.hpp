#pragma once

#include "point.hpp"

class Line
{
  public:
    // Constructors

    Line(const Point& from, const Point& to);
    Line(double slope, double intercept);
    Line(const Point& point, double slope);

    Point ReflectedPoint(const Point& point) const;

  private:
    Line(long double normal_x, long double normal_y, const Point& point);

    friend bool operator==(const Line& lhs, const Line& rhs);
    friend double Distance(const Point& point, const Line& line);

    double a_;
    double b_;
    double c_;
};


// Line comparisons

bool operator==(const Line& lhs, const Line& rhs);
bool operator!=(const Line& lhs, const Line& rhs);


// Distances between points and lines

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
