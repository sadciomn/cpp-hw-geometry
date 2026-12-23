#include "square.hpp"
#include <stdexcept>


// Constructors

Square::Square(const Point& a, const Point& c) : Rectangle(a, c, 1) { throw std::logic_error("TODO: Square::Square"); }


// Inscribed and circumscribed circles

Circle Square::CircumscribedCircle() const { throw std::logic_error("TODO: Square::CircumscribedCircle"); }
Circle Square::InscribedCircle() const { throw std::logic_error("TODO: Square::InscribedCircle"); }
