#include "Transform.h"
#include "Vector2f.h"
Transform::Transform(const Vector2f& vector, float rotation)
	: PositionX(vector.x), PositionY(vector.y), Sin(sinf(rotation)), Cos(cosf(rotation)) {}

Transform::Transform(float x, float y, float rotation)
	: PositionX(x), PositionY(y), Sin(sinf(rotation)), Cos(cosf(rotation)) {}

const Transform Transform::Zero = Transform(0.0f, 0.0f, 0.0f);
