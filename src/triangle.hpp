#pragma once

#include "polygon.hpp"
#include "circle.hpp"
#include "point.hpp"
#include "line.hpp"

class Triangle : public Polygon
{
  public:
    // Constructors

    Triangle(const Point& a, const Point& b, const Point& c);


    // Inscribed and circumscribed circles

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;


    // Triangle centers

    Point Centroid() const;
    Point Orthocenter() const;


    // Euler line and nine-point circle

    Line EulerLine() const;
    Circle NinePointsCircle() const;
};
