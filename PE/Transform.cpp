#include "Transform.h"
#include "Vector2f.h"
Transform::Transform(const Vector2f& vector, float rotation)
	: Sin(sinf(rotation)), Cos(cosf(rotation)), Position(new Vector2f(vector.x, vector.y)), angle(rotation) {}

Transform::Transform(float x, float y, float rotation)
	: Position(new Vector2f(x, y)), Sin(sinf(rotation)), Cos(cosf(rotation)), angle(rotation) {}

const Transform Transform::Zero = Transform(0.0f, 0.0f, 0.0f);
