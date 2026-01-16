#pragma once
#include "Body.h"
#include <limits.h>
#include <algorithm>
class Collisions
{
public:
	static bool CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth);
	/*static bool BoxVsBox(const Body& a, const Body& b) {}
	static bool CircleVsBox(const Body& circle, const Body& box) {}*/
	static bool PolygonVsPolygon(Vector2f  centerA, Vector2f* a, int countA, Vector2f centerB, Vector2f* b, int countB, Vector2f& normal, float& depth);
	static bool CircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f polygonCenter, Vector2f* polygon, int count, Vector2f& normal, float& depth);

private:
	static void ProjectVertices(Vector2f* a, int countA, Vector2f axis, float& min, float& max);
	static void ProjectCircle(const Vector2f circleCenter, float circleRadius, Vector2f axis, float& min, float& max);
	static int FindClosestVertexIndex(const Vector2f point, Vector2f* vertices, int count);

	static Vector2f GetArithmeticMean(Vector2f* vertices, int count);

	static Vector2f GetCenter(Vector2f* vertices, int count) {}; //Koristi shoelace formilu
};

