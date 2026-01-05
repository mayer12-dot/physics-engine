#pragma once
#include <cmath>

struct Vector2f;

struct Transform
{
	const float PositionX;
	const float PositionY;
	const float Sin;
	const float Cos;

	static const Transform Zero;

	Transform(const Vector2f& vector, float rotation);

	Transform(float x, float y, float rotation);
};

