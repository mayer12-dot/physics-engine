#pragma once
#include <cmath>

struct Vector2f;

struct Transform
{
	const Vector2f* Position;
	const float angle;
	const float Sin;
	const float Cos;

	static const Transform Zero;

	Transform(const Vector2f& vector, float rotation);

	Transform(float x, float y, float rotation);
};

