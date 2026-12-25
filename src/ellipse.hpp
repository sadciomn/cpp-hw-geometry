#pragma once

#include "line.hpp"
#include "point.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <cmath>
#include <utility>

class Ellipse : public Shape
{
  public:
    // Constructors

    Ellipse(const Point& first_focus, const Point& second_focus, double distance_sum);


    // Ellipse properties

    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;


    // Perimeter and area

    double Perimeter() const override;
    double Area() const override;


    // Shape comparisons

    bool operator==(const Shape& another) const override;
    bool IsCongruentTo(const Shape& another) const override;
    bool IsSimilarTo(const Shape& another) const override;


    // Point containment

    bool ContainsPoint(const Point& point) const override;


    // Transformations

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;

  private:
    Point first_focus;
    Point second_focus;

  protected:
    double distance_sum;
};
