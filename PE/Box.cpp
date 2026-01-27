#include "Box.h"

void Box::createVertices()
{
	vertices[0] = Vector2f(-width / 2, -height / 2);
	vertices[1] = Vector2f(width / 2, -height / 2);
	vertices[2] = Vector2f(width / 2, height / 2);
	vertices[3] = Vector2f(-width / 2, height / 2);
}

Box::Box(float width, float height) : Shape(ShapeType::Box), width(width), height(height)
{
	this->createVertices();
}

float Box::GetArea() const
{
	return width * height;
}

int Box::getVerticesCount() const
{
	return 4;
}

const Vector2f* Box::getVertices() const
{
	return this->vertices;
}

void Box::getTransformedVertices(Transform t, Vector2f* outVertices) const {
	for (int i = 0; i < 4; i++)
	{
		outVertices[i] = Vector2f::VectorTransform(vertices[i], t);
	}
}