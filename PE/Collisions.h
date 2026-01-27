#pragma once
#include "Body.h"
#include <limits.h>
#include <algorithm>
class Collisions
{
using CollisionFn = bool(*)(const Body&, const Body&, Vector2f& normal, float& depth);
public:
	static void FindContactPoints(Body& bodyA, Body& bodyB, Vector2f& cp1, Vector2f& cp2, int& contactCount);

	static bool Collide(Body* bodyA, Body* bodyB, Vector2f& normal, float& depth);

	static bool CollideAABBs(const AABB& a, const AABB& b);

private:
	const int SHAPE_COUNT = static_cast<int>(ShapeType::COUNT);

	static CollisionFn collisionMatrix[2][2];

	// Contact point calculation functions
	// Circle-Circle
	static void FindCirclesContactPoint(Vector2f centerA, const float radiusA, const Vector2f centerB, const float radiusB, Vector2f& cp);
	// Polygon-Circle
	static void FindCirclePolygonContactPoint(Vector2f* polygon, int vertexCount, const Vector2f circleCenter, float circleRadius, Vector2f& cp);
	// Polygon-Polygon
	static void FindPolygonsContactPoint(Vector2f* polygonA, int vertexCountA, const Vector2f* polygonB, int vertexCountB, Vector2f& cp1, Vector2f& cp2, int& contactCount);
	// Collision detection functions
	static bool CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth);
	/*static bool BoxVsBox(const Body& a, const Body& b) {}
	static bool CircleVsBox(const Body& circle, const Body& box) {}*/
	static bool VVPolygonVsPolygon(Vector2f  centerA, const Vector2f* a, int countA, Vector2f centerB, const Vector2f* b, int countB, Vector2f& normal, float& depth);
	static bool VVCircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f polygonCenter, const Vector2f* polygon, int count, Vector2f& normal, float& depth);
	static bool VVPolygonVsCircle(Vector2f polygonCenter, const Vector2f* polygon, int count, const Vector2f circleCenter, float circleRadius, Vector2f& normal, float& depth);

	//Real body collision detection functions
	static bool PolygonVsCircle(const Body& polygonBody, const Body& circleBody, Vector2f& normal, float& depth);
	static bool CircleVsPolygon(const Body& circleBody, const Body& polygonBody, Vector2f& normal, float& depth);
	static bool PolygonVsPolygon(const Body& a, const Body& b, Vector2f& normal, float& depth);

	// Projection helper functions
	static void ProjectVertices(const Vector2f* a, int countA, Vector2f axis, float& min, float& max);
	static void ProjectCircle(const Vector2f circleCenter, float circleRadius, Vector2f axis, float& min, float& max);
	
	// Utility functions
	static int FindClosestVertexIndex(const Vector2f point, const Vector2f* vertices, int count);
	static void PointSegmentDistance(const Vector2f p, const Vector2f a, const Vector2f b, float& outDistanceSquared, Vector2f& outClosestPoint);

	//static Vector2f GetCenter(Vector2f* vertices, int count) {}; //Koristi shoelace formulu
};
