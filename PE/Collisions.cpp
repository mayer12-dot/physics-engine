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
