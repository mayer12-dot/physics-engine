#include "Vector2f.h"
#include "Transform.h"

Vector2f::Vector2f() : x(0.0f), y(0.0f) {}

Vector2f::Vector2f(float x, float y) : x(x), y(y) {}

Vector2f::~Vector2f() {}

const Vector2f Vector2f::Zero{ 0.f, 0.f };

Vector2f& Vector2f::operator+=(const Vector2f& b)
{
	this->x += b.x;
	this->y += b.y;
	return *this;
}

Vector2f& Vector2f::operator-=(const Vector2f& b)
{
	this->x -= b.x;
	this->y -= b.y;
	return *this;
}

bool Vector2f::operator==(const Vector2f& other) const
{
	return this->x == other.x && this->y == other.y;
}

Vector2f Vector2f::VectorTransform(const Vector2f& vector, Transform transform)
{
	return Vector2f(
		transform.Cos * vector.x - transform.Sin * vector.y + transform.Position->x, 
		transform.Sin * vector.x + transform.Cos * vector.y + transform.Position->y);
}

int Vector2f::getHash() const
{
	return std::hash<float>()(x) ^ std::hash<float>()(y);
}

std::ostream& Vector2f::operator<<(std::ostream& os) const
{
	os << "{" << x << ", " << y << "}";
	return os;
}

Vector2f operator+(const Vector2f& a, const Vector2f& b)
{
	return Vector2f(a.x + b.x, a.y + b.y);
}

Vector2f operator-(const Vector2f& a, const Vector2f& b)
{
	return Vector2f(a.x - b.x, a.y - b.y);
}

Vector2f operator-(const Vector2f& a)
{
	return Vector2f(-a.x, -a.y);
}


Vector2f operator*(const Vector2f& a, const float p)
{
	return Vector2f(a.x * p, a.y * p);
}

Vector2f operator*(const float p, const Vector2f& a)
{
	return Vector2f(a.x * p, a.y * p);
}

Vector2f operator/(const Vector2f& a, const float p)
{
	return Vector2f(a.x / p, a.y / p);
}
