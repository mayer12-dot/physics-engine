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
		Box& boxA = static_cast<Box&>(*bodyA.shape);
		Box& boxB = static_cast<Box&>(*bodyB.shape);
		FindContactPoint(bodyA.GetVertices(), boxA.getVerticesCount(), bodyB.GetVertices(), boxB.getVerticesCount(), cp1, cp2, contactCount);
	}
	else if (bodyA.shape->type == ShapeType::Circle && bodyB.shape->type == ShapeType::Box) {
		Box& boxB = static_cast<Box&>(*bodyB.shape);
		const Vector2f* boxBVertices = boxB.getVertices();
		std::vector<Vector2f> vertices(boxB.getVerticesCount());

		for (int i = 0; i < boxB.getVerticesCount(); i++) {
			vertices[i] = boxBVertices[i] + bodyB.getPosition();
		}

		Vector2f* vertsArray = vertices.data();

		FindContactPoint(vertsArray, boxB.getVerticesCount(), bodyA.getPosition(), static_cast<Circle&>(*bodyA.shape).radius, cp1);
		// ne radi sa strane kruga ka poligonu
		cp2 = cp1;
		contactCount = 1;
	}
	else if (bodyA.shape->type == ShapeType::Box && bodyB.shape->type == ShapeType::Circle) {
		Box& boxA = static_cast<Box&>(*bodyA.shape);
		const Vector2f* boxAVertices = boxA.getVertices();
		std::vector<Vector2f> vertices(boxA.getVerticesCount());

		for (int i = 0; i < boxA.getVerticesCount(); i++) {
			vertices[i] = boxAVertices[i] + bodyA.getPosition();
		}

		Vector2f* vertsArray = vertices.data();

		FindContactPoint(bodyA.transformedVertices, boxA.getVerticesCount(), bodyB.getPosition(), static_cast<Circle&>(*bodyB.shape).radius, cp1);
		//ne radi sa strane kruga ka poligonu
		cp2 = cp1;
		contactCount = 1;
	}
}
Collisions::CollisionFn Collisions::collisionMatrix[2][2] =
{
	{ Collisions::CircleVsCircle, Collisions::CircleVsPolygon },
	{ Collisions::PolygonVsCircle, Collisions::PolygonVsPolygon }
};

void Collisions::FindContactPoint(const Vector2f centerA, const float radiusA, const Vector2f centerB, const float radiusB, Vector2f& cp)
{
	Vector2f dir = centerB - centerA;
	dir = math::Normalize(dir);
	cp = centerA + dir * radiusA;
}

void Collisions::FindContactPoint(const Vector2f* polygon, int vertexCount, const Vector2f circleCenter, float circleRadius, Vector2f& cp)
{
	//cout << "HERE\n";
	float minDistSq = std::numeric_limits<float>::max();
	//cout << circleCenter.x << " " << circleCenter.y << "\n";
	cp = Vector2f::Zero;
	Vector2f normal = Vector2f::Zero;
	for (int i = 0; i < vertexCount; i++) {
		Vector2f va = polygon[i];
		//cout << va.x << " " << va.y << "\n";
		Vector2f vb = polygon[(i + 1) % vertexCount];

		Vector2f contact = Vector2f::Zero;
		float distSq = 0.f;
		PointSegmentDistance(circleCenter, va, vb, distSq, contact);
		
		if (distSq < minDistSq) {
			minDistSq = distSq;
			cp = contact;
		}
	}
	//cout << cp.x << cp.y << "\n";
}

void Collisions::FindContactPoint(const Vector2f* polygonA, 
	int vertexCountA, const Vector2f* polygonB, int vertexCountB, 
	Vector2f& cp1, Vector2f& cp2, int& contactCount)
{
	cp1 = Vector2f::Zero;
	cp2 = Vector2f::Zero;
	contactCount = 0;

	float minDistSq = std::numeric_limits<float>::max();
	
	for (size_t i = 0; i < vertexCountA; i++)
	{
		Vector2f p = polygonA[i];

		for (size_t j = 0; j < vertexCountB; j++)
		{
			Vector2f va = polygonB[j];
			Vector2f vb = polygonB[(j + 1) % vertexCountB];

			float distSq = 0.f;
			Vector2f closestPoint = Vector2f::Zero;

			Collisions::PointSegmentDistance(p, va, vb, distSq, closestPoint);

			if (distSq < minDistSq)
			{
				minDistSq = distSq;
				cp1 = p;
				cp2 = closestPoint;
				contactCount = 1;
			}
			else if (math::nearlyEqual(distSq, minDistSq) && contactCount == 1)
			{
				if (math::nearlyEqual(cp1, closestPoint))
					continue;
				// Drugi kontaktni poen
				cp2 = closestPoint;
				contactCount = 2;
			}
		}

	}
	for (size_t i = 0; i < vertexCountB; i++)
	{
		Vector2f p = polygonB[i];

		for (size_t j = 0; j < vertexCountA; j++)
		{
			Vector2f va = polygonA[j];
			Vector2f vb = polygonA[(j + 1) % vertexCountB];

			float distSq = 0.f;
			Vector2f closestPoint = Vector2f::Zero;

			Collisions::PointSegmentDistance(p, va, vb, distSq, closestPoint);

			if (distSq < minDistSq)
			{
				minDistSq = distSq;
				cp1 = p;
				cp2 = closestPoint;
				contactCount = 1;
			}
			else if (math::nearlyEqual(distSq, minDistSq) && contactCount == 1)
			{
				if (math::nearlyEqual(cp1, closestPoint))
					continue;
				// Drugi kontaktni poen
				cp2 = closestPoint;
				contactCount = 2;
			}
		}

	}

}

bool Collisions::Collide(Body* bodyA, Body* bodyB, Vector2f& normal, float& depth)
{
	normal = Vector2f::Zero;
	depth = 0.f;
	ShapeType typeA = bodyA->shape->type;
	ShapeType typeB = bodyB->shape->type;
	CollisionFn collisionFn = collisionMatrix[static_cast<int>(typeA)][static_cast<int>(typeB)];
	return collisionFn(*bodyA, *bodyB, normal, depth);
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

bool Collisions::VVPolygonVsPolygon(Vector2f  centerA, const Vector2f* a, int countA, Vector2f centerB, const Vector2f* b, int countB, Vector2f& normal, float& depth)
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

bool Collisions::VVCircleVsPolygon(const Vector2f circleCenter, float circleRadius, Vector2f polygonCenter, const Vector2f* polygon, int count, Vector2f& normal, float& depth)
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

bool Collisions::VVPolygonVsCircle(Vector2f polygonCenter, const Vector2f* polygon, int count, const Vector2f circleCenter, float circleRadius, Vector2f& normal, float& depth)
{
	bool temp = VVCircleVsPolygon(circleCenter, circleRadius, polygonCenter, polygon, count, normal, depth);
	normal = -normal;
	return temp;
}

bool Collisions::PolygonVsCircle(const Body& polygonBody, const Body& circleBody, Vector2f& normal, float& depth)
{
	return VVPolygonVsCircle(
		polygonBody.getPosition(), polygonBody.GetVertices(), polygonBody.shape->getVerticesCount(),
		circleBody.getPosition(), static_cast<Circle*>(circleBody.shape)->radius,
		normal, depth);
}

bool Collisions::CircleVsPolygon(const Body& circleBody, const Body& polygonBody, Vector2f& normal, float& depth)
{
	return VVCircleVsPolygon(
		circleBody.getPosition(), static_cast<Circle*>(circleBody.shape)->radius,
		polygonBody.getPosition(), polygonBody.GetVertices(), polygonBody.shape->getVerticesCount(),
		normal, depth);
}

bool Collisions::PolygonVsPolygon(const Body& a, const Body& b, Vector2f& normal, float& depth)
{
	Vector2f centerA = a.getPosition();
	Vector2f centerB = b.getPosition();
	return VVPolygonVsPolygon(
		centerA, a.GetVertices(), 4,
		centerB, b.GetVertices(), 4,
		normal, depth);
}

void Collisions::ProjectVertices(const Vector2f* a, int countA, Vector2f axis, float& min, float& max)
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

int Collisions::FindClosestVertexIndex(const Vector2f point, const Vector2f* vertices, int count)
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

void Collisions::PointSegmentDistance(const Vector2f p, const Vector2f a, const Vector2f b, float& outDistanceSquared, Vector2f& outClosestPoint)
{
	//cout << a.x <<  ", " << a.y << '\n';
	Vector2f ab = b - a;
	Vector2f ap = p - a;

	float proj = math::Dot(ap, ab);
	float abLengthSquared = math::LengthSquared(ab);
	float d = proj / abLengthSquared;

	if (d <= 0.0f) {
		outClosestPoint = a;
	}
	else if (d >= 1.0f) {
		outClosestPoint = b;
	}
	else {
		outClosestPoint = a + ab * d;
	}

	outDistanceSquared = math::DistanceSquared(p, outClosestPoint);
}
