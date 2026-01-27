#pragma once
#include "Vector2f.h"

// Small value for floating-point comparisons
#define epsilon 1e-6f
#define epsilon_squared 1e-12f

namespace math
{
	constexpr float PI = 3.14159265358979323846f;
	
	float Length(Vector2f v);

	float LengthSquared(Vector2f v);

	float Distance(Vector2f a, Vector2f b);

	float DistanceSquared(Vector2f a, Vector2f b);

	Vector2f Normalize(Vector2f v);

	float Dot(Vector2f a, Vector2f b);

	float Cross(Vector2f a, Vector2f b);

	bool nearlyEqual(float a, float b);

	bool nearlyEqual(Vector2f a, Vector2f b);

	template<typename T>
	T Clamp(T value, T min, T max)
	{
		if (value < min) return min;
		if (value > max) return max;
		return value;
	}
};

