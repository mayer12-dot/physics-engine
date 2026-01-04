#pragma once
#include "Vector2f.h"

namespace math
{
	float Length(Vector2f v);

	float Distance(Vector2f a, Vector2f b);

	Vector2f Normalize(Vector2f v);

	float Dot(Vector2f a, Vector2f b);

	float Cross(Vector2f a, Vector2f b);
};

