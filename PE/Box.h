#pragma once
#include "Shape.h"
#include "Vector2f.h"
#include <array>

class Box final : public Shape
{
private:
	void createVertices();
public:
	float width;
	float height;
	Vector2f vertices[4];
	Vector2f transformedVertices[4];
	std::array<int, 6> boxTriangles = { 0, 1, 2, 0, 2, 3 };
	
	Box(float width, float height);

	// Inherited via Shape
	float GetArea() const override;

	void getTransformedVertices(Transform t, Vector2f* outVertices) const override;

	int getVerticesCount() const;
	const Vector2f* getVertices() const;
};

