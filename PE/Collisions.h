#pragma once
#include "Body.h"
#include <limits.h>
class Collisions
{
public:
	static bool CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth);
	static bool BoxVsBox(const Body& a, const Body& b) {}
	static bool CircleVsBox(const Body& circle, const Body& box) {}
	static bool PolygonVsPolygon(Vector2f* a, int countA, Vector2f* b, int countB);

private:
	static void ProjectVertices(Vector2f* a, int countA, Vector2f axis, float& min, float& max);
};

