#pragma once
#include "Body.h"
#include <limits.h>
#include <algorithm>
class Collisions
{
public:
	static void FindContactPoints(const Body& bodyA, const Body& bodyB, Vector2f& cp1, Vector2f& cp2, int& contactCount);

	static bool Collide(Body* bodyA, Body* bodyB, Vector2f& normal, float& depth);

	static bool CollideAABBs(const AABB& a, const AABB& b);
private:

	// Contact point calculation functions
	static void FindContactPoint(const Vector2f centerA, const float radiusA, const Vector2f centerB, const float radiusB, Vector2f& cp);
	// Collision detection functions
	static bool CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth);
	/*static bool BoxVsBox(const Body& a, const Body& b) {}
	static bool CircleVsBox(const Body& circle, const Body& box) {}*/
	static bool PolygonVsPolygon(Vector2f  centerA, Vector2f* a, int countA, Vector2f centerB, Vector2f* b, int countB, Vector2f& normal, float& depth);
	static bool CircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f polygonCenter, Vector2f* polygon, int count, Vector2f& normal, float& depth);
	
	// Projection helper functions
	static void ProjectVertices(Vector2f* a, int countA, Vector2f axis, float& min, float& max);
	static void ProjectCircle(const Vector2f circleCenter, float circleRadius, Vector2f axis, float& min, float& max);
	
	// Utility functions
	static int FindClosestVertexIndex(const Vector2f point, Vector2f* vertices, int count);

	static Vector2f GetCenter(Vector2f* vertices, int count) {}; //Koristi shoelace formulu
};
