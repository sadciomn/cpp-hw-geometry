#pragma once

#include "ellipse.hpp"
#include "point.hpp"

class Circle : public Ellipse
{
  public:
    // Constructors

    Circle(const Point& center, double radius);


    // Radius

    double Radius() const;
};
