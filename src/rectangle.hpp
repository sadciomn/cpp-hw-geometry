#pragma once

#include "polygon.hpp"
#include "point.hpp"
#include "line.hpp"
#include <utility>

class Rectangle : public Polygon
{
  public:
    // Constructors

    Rectangle(const Point& a, const Point& c, double ratio);


    // Center and diagonals

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};
