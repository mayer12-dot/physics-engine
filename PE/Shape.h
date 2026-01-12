#pragma once
#include "Vector2f.h"
enum class ShapeType
{
	Circle = 0,
	Box = 1,
	Polygon = 2
};

class Shape
{
public:
	ShapeType type;
	explicit Shape(ShapeType shapeType) : type(shapeType) {} // Protection from Shape s = ShapeType::Circle;
	virtual ~Shape() = default;

	virtual float GetArea() const = 0;

	virtual int getVerticesCount() const = 0;
	virtual const Vector2f* getVertices() const = 0;
};

