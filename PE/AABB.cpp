#include "AABB.h"

AABB::AABB(Vector2f min, Vector2f max) : Min(min), Max(max) {}

AABB::AABB(float minX, float minY, float maxX, float maxY) {
	Min = Vector2f(minX, minY);
	Max = Vector2f(maxX, maxY);
}
