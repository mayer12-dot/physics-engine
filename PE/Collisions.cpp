#include "Collisions.h"
#include "Math.h"

bool Collisions::CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth)
{
	float distance = math::Distance(a.getPosition(), b.getPosition());
	float radiusSum = a.Radius + b.Radius;
	if (distance < radiusSum)
	{
		normal = math::Normalize(b.getPosition() - a.getPosition());
		depth = radiusSum - distance;
		return true;
	}

	return false;
}

bool Collisions::PolygonVsPolygon(Vector2f* a, int countA, Vector2f* b, int countB)
{
	for (int i = 0; i < countA; i++) {
		Vector2f va = a[i];
		Vector2f vb = a[(i + 1) % countA];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);

		float minA, maxA;
		float minB, maxB;
		ProjectVertices(a, countA, axis, minA, maxA);
		ProjectVertices(b, countA, axis, minB, maxB);

		if (minA >= maxB || minB >= maxA)
			return false;
	}

	for (int i = 0; i < countB; i++) {
		Vector2f va = b[i];
		Vector2f vb = b[(i + 1) % countB];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);

		float minA, maxA;
		float minB, maxB;
		ProjectVertices(a, countA, axis, minA, maxA);
		ProjectVertices(b, countA, axis, minB, maxB);

		if (minA >= maxB || minB >= maxA)
			return false;
	}

	return true;
}

void Collisions::ProjectVertices(Vector2f* a, int countA, Vector2f axis, float& min, float& max)
{
	min = std::numeric_limits<float>::max();
	max = std::numeric_limits<float>::min();

	for (int i = 0; i < countA; i++) {
		Vector2f v = a[i];

		float proj = math::Dot(v, axis);
		if (proj < min)
			min = proj;
		if (proj > max)
			max = proj;
	}
}
