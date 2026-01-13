#include "Collisions.h"
#include "Math.h"

bool Collisions::CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth)
{
	float distance = math::Distance(a.getPosition(), b.getPosition());
	Circle& circleA = static_cast<Circle&>(*a.shape);
	Circle& circleB = static_cast<Circle&>(*b.shape);
	float radiusSum = circleA.radius + circleB.radius;
	if (distance < radiusSum)
	{
		normal = math::Normalize(b.getPosition() - a.getPosition());
		depth = radiusSum - distance;
		return true;
	}

	return false;
}

bool Collisions::PolygonVsPolygon(Vector2f* a, int countA, Vector2f* b, int countB, Vector2f& normal, float& depth)
{
	normal = Vector2f::Zero;
	depth = std::numeric_limits<float>::max();

	for (int i = 0; i < countA; i++) {
		Vector2f va = a[i];
		Vector2f vb = a[(i + 1) % countA];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);

		float minA, maxA;
		float minB, maxB;
		ProjectVertices(a, countA, axis, minA, maxA);
		ProjectVertices(b, countB, axis, minB, maxB);

		if (minA >= maxB || minB >= maxA)
			return false;

		float axisDepth = std::min(maxB - minA, maxA - minB);

		if (axisDepth < depth) {
			depth = axisDepth;
			normal = axis;
		}
	}

	for (int i = 0; i < countB; i++) {
		Vector2f va = b[i];
		Vector2f vb = b[(i + 1) % countB];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);

		float minA, maxA;
		float minB, maxB;
		ProjectVertices(a, countA, axis, minA, maxA);
		ProjectVertices(b, countB, axis, minB, maxB);

		if (minA >= maxB || minB >= maxA)
			return false;

		float axisDepth = std::min(maxB - minA, maxA - minB);

		if (axisDepth < depth) {
			depth = axisDepth;
			normal = axis;
		}
	}

	depth /= math::Length(normal);
	normal = math::Normalize(normal);

	Vector2f centerA = GetArithmeticMean(a, countA);
	Vector2f centerB = GetArithmeticMean(b, countB);
	Vector2f centerDir = centerB - centerA;
	if (math::Dot(centerDir, normal) < 0)
		normal = -normal;

	return true;
}

bool Collisions::CircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f* polygon, int count, Vector2f& normal, float& depth)
{
	normal = Vector2f::Zero;
	depth = std::numeric_limits<float>::max();

	for (int i = 0; i < count; i++) {
		Vector2f va = polygon[i];
		Vector2f vb = polygon[(i + 1) % count];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);
		if (math::Length(axis) < 1e-6f)
			continue;

		axis = math::Normalize(axis);
		float minA, maxA;
		float minB, maxB;
		ProjectVertices(polygon, count, axis, minA, maxA);
		ProjectCircle(circleCenter, circleRadius, axis, minB, maxB);

		if (minA >= maxB || minB >= maxA)
			return false;

		float axisDepth = std::min(maxB - minA, maxA - minB);

		if (axisDepth < depth) {
			depth = axisDepth;
			normal = axis;
		}
	}

	int closestVertexIndex = FindClosestVertexIndex(circleCenter, polygon, count);
	Vector2f closestVertex = polygon[closestVertexIndex];
	Vector2f axis = closestVertex - circleCenter;
	axis = math::Normalize(axis);
	float minA, maxA;
	float minB, maxB;

	ProjectVertices(polygon, count, axis, minA, maxA);
	ProjectCircle(circleCenter, circleRadius, axis, minB, maxB);

	if (minA >= maxB || minB >= maxA)
		return false;

	float axisDepth = std::min(maxB - minA, maxA - minB);

	if (axisDepth < depth) {
		depth = axisDepth;
		normal = axis;
	}

	normal = math::Normalize(normal);

	Vector2f centerPolygon = GetArithmeticMean(polygon, count);
	Vector2f centerDir = centerPolygon - circleCenter;
	if (math::Dot(centerDir, normal) < 0)
		normal = -normal;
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

void Collisions::ProjectCircle(const Vector2f circleCenter, float circleRadius, Vector2f axis, float& min, float& max)
{
	axis = math::Normalize(axis);

	float centerProj = math::Dot(circleCenter, axis);
	min = centerProj - circleRadius;
	max = centerProj + circleRadius;

	if (min > max)
		std::swap(min, max);
}

int Collisions::FindClosestVertexIndex(const Vector2f point, Vector2f* vertices, int count)
{
	int resultIndex = -1;

	float minDistance = std::numeric_limits<float>::max();
	for (int i = 0; i < count; i++) {
		float distance = math::Distance(point, vertices[i]);
		if (distance < minDistance) {
			minDistance = distance;
			resultIndex = i;
		}
	}
	return resultIndex;
}

Vector2f Collisions::GetArithmeticMean(Vector2f* vertices, int count)
{
	float sumX = 0.0f;
	float sumY = 0.0f;

	for (int i = 0; i < count; i++) {
		sumX += vertices[i].x;
		sumY += vertices[i].y;
	}

	return Vector2f(sumX / count, sumY / count);
}
