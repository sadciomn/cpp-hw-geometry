#pragma once

struct Point
{
    double x;
    double y;

    // Constructors

    Point();
    Point(double x, double y);
};


// Point comparisons

bool operator==(const Point& lhs, const Point& rhs);
bool operator!=(const Point& lhs, const Point& rhs);


// Distance between points

double Distance(const Point& a, const Point& b);
