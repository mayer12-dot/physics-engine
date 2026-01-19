#pragma once
#include "Vector2f.h"
class Body;
const struct CollisionManifold
{
public:
	Body* A;
	Body* B;
	Vector2f normal;
	float penetrationDepth;
	Vector2f contactPoint1;
	Vector2f contactPoint2;
	int contactPointCount;

	CollisionManifold(Body* a, Body* b, Vector2f n, float depth, Vector2f cp1, Vector2f cp2, int cpCount)
		: A(a), B(b), normal(n), penetrationDepth(depth), contactPoint1(cp1), contactPoint2(cp2), contactPointCount(cpCount) {
	}
};

