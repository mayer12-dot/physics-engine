#pragma once
#include "Vector2f.h"
struct AABB
{
	Vector2f Min;
	Vector2f Max;

	AABB(Vector2f min, Vector2f max);

	AABB(float minX, float minY, float maxX, float maxY);
};

