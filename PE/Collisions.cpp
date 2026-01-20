#include "Collisions.h"
#include "Math.h"

void Collisions::FindContactPoints(const Body& bodyA, const Body& bodyB, Vector2f& cp1, Vector2f& cp2, int& contactCount)
{
	cp1 = Vector2f::Zero;
	cp2 = Vector2f::Zero;
	contactCount = 0;

	if (bodyA.shape->type == ShapeType::Circle && bodyB.shape->type == ShapeType::Circle) {
		Circle& circleA = static_cast<Circle&>(*bodyA.shape);
		Circle& circleB = static_cast<Circle&>(*bodyB.shape);
		FindContactPoint(bodyA.getPosition(), circleA.radius, bodyB.getPosition(), circleB.radius, cp1);
		cp2 = cp1;
		contactCount = 1;
	}
	else if (bodyA.shape->type == ShapeType::Box && bodyB.shape->type == ShapeType::Box) {
		
	}
	else if (bodyA.shape->type == ShapeType::Circle && bodyB.shape->type == ShapeType::Box) {
		
	}
	else if (bodyA.shape->type == ShapeType::Box && bodyB.shape->type == ShapeType::Circle) {
		
	}
}

void Collisions::FindContactPoint(const Vector2f centerA, const float radiusA, const Vector2f centerB, const float radiusB, Vector2f& cp)
{
	Vector2f dir = centerB - centerA;
	dir = math::Normalize(dir);
	cp = centerA + dir * radiusA;
}

bool Collisions::Collide(Body* bodyA, Body* bodyB, Vector2f& normal, float& depth)
{
	normal = Vector2f::Zero;
	depth = 0.f;
	if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Circle) {
		return Collisions::CircleVsCircle(*bodyA, *bodyB, normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Box) {
		return Collisions::PolygonVsPolygon(
			bodyA->getPosition(), bodyA->GetTransformedVertices(), 4,
			bodyB->getPosition(), bodyB->GetTransformedVertices(), 4,
			normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Box) {
		return Collisions::CircleVsPolygon(
			bodyA->getPosition(), static_cast<Circle*>(bodyA->shape)->radius,
			bodyB->getPosition(), bodyB->GetTransformedVertices(), bodyB->shape->getVerticesCount(),
			normal, depth);
	}
	else if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Circle) {
		if (Collisions::CircleVsPolygon(
			bodyB->getPosition(), static_cast<Circle*>(bodyB->shape)->radius,
			bodyA->getPosition(), bodyA->GetTransformedVertices(), bodyA->shape->getVerticesCount(),
			normal, depth))
		{

			normal = -normal; // Invert normal for correct response
			return true;
		}
	}
}

bool Collisions::CollideAABBs(const AABB& a, const AABB& b)
{
	if (a.Min.x <= b.Max.x && a.Max.x >= b.Min.x &&
		a.Min.y <= b.Max.y && a.Max.y >= b.Min.y) {
		return true;
	}
	return false;
}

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

bool Collisions::PolygonVsPolygon(Vector2f  centerA, Vector2f* a, int countA, Vector2f centerB, Vector2f* b, int countB, Vector2f& normal, float& depth)
{
	normal = Vector2f::Zero;
	depth = std::numeric_limits<float>::max();

	for (int i = 0; i < countA; i++) {
		Vector2f va = a[i];
		Vector2f vb = a[(i + 1) % countA];

		Vector2f edge = vb - va;
		Vector2f axis(-edge.y, edge.x);
		axis = math::Normalize(axis);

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
		axis = math::Normalize(axis);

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

	Vector2f centerDir = centerB - centerA;
	if (math::Dot(centerDir, normal) < 0)
		normal = -normal;

	return true;
}

bool Collisions::CircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f polygonCenter, Vector2f* polygon, int count, Vector2f& normal, float& depth)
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
	if (math::Length(axis) < 1e-6f)
		return false;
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

	Vector2f centerDir = polygonCenter - circleCenter;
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
