#pragma once

#include "line.hpp"
#include "point.hpp"
#include "shape.hpp"
#include <cstddef>
#include <initializer_list>
#include <vector>

class Polygon : public Shape
{
  public:
    // Constructors

    Polygon(const std::vector<Point>& vertices);
    Polygon(std::initializer_list<Point> vertices);


    // Vertices and convexity

    std::size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;

    bool IsConvex() const;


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
    std::vector<Point> vertices_;
};
