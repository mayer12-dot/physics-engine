#include "Math.h"


float math::Length(Vector2f v)
{
	return sqrt(v.x * v.x + v.y * v.y);
}

float math::LengthSquared(Vector2f v)
{
	return v.x * v.x + v.y + v.y;
}

float math::Distance(Vector2f a, Vector2f b)
{
	float dx = b.x - a.x;
	float dy = b.y - a.y;
	return sqrt(dx * dx + dy * dy);
}

float math::DistanceSquared(Vector2f a, Vector2f b)
{
	float dx = b.x - a.x;
	float dy = b.y - a.y;
	return dx * dx + dy * dy;
}

Vector2f math::Normalize(Vector2f v)
{
	float len = Length(v);
	return Vector2f(v.x / len, v.y / len);
}

float math::Dot(Vector2f a, Vector2f b)
{
	return a.x * b.x + a.y * b.y;
}

float math::Cross(Vector2f a, Vector2f b)
{
	return a.x * b.y - a.y * b.x;
}

bool math::nearlyEqual(float a, float b)
{
	float diff = fabs(a - b);
	return diff < epsilon;
}

bool math::nearlyEqual(Vector2f a, Vector2f b)
{
	return nearlyEqual(a.x, b.x) && nearlyEqual(a.y, b.y);
}
