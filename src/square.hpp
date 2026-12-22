#pragma once

#include "rectangle.hpp"
#include "circle.hpp"
#include "point.hpp"

class Square : public Rectangle
{
  public:
    // Constructors

    Square(const Point& a, const Point& c);


    // Inscribed and circumscribed circles

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
