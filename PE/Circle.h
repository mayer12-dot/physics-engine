#pragma once
#include "Shape.h"
#include "Math.h"
class Circle final : public Shape
{
public:

	float radius;

	Circle(float radius);

	// Inherited via Shape
	float GetArea() const override;

	int getVerticesCount() const { return 0; }
	const Vector2f* getVertices() const { return nullptr; }

	void getTransformedVertices(Transform t, Vector2f* outVertices) const override {}
};

