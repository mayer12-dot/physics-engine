#include "Shape.h"

void Shape::print()
{
	switch (type)
	{
	case ShapeType::Circle:
		std::cout << "Circle\n";
		break;
	case ShapeType::Box:
		std::cout << "Box\n";
		break;
	case ShapeType::Polygon:
		std::cout << "Polygon\n";
		break;
	default:
		std::cout << "Unknown Shape Type\n";
		break;
	}
}
