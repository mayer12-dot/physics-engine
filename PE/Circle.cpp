#include "Circle.h"

Circle::Circle(float radius) : Shape(ShapeType::Circle), radius(radius) {}

float Circle::GetArea() const
{
    return math::PI * radius * radius;
}
