#include "Body.h"

Body::Body(Vector2f position, float density, float mass, float restitution, float area, float isStatic, 
	float radius, float width, float height, ShapeType shapeType)
	: Mass(mass), Density(density), Restitution(restitution), Area(area), Radius(radius), Width(width), Height(height),
	IsStatic(isStatic), shapeType(shapeType)
{
	this->position = position;
	linearVelocity = Vector2f::Zero;
	rotation = 0.0f;
	angularVelocity = 0.0f;
}

bool Body::CreateCircle(Vector2f position, float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	float area = PI * radius * radius;

	if (area < World::MinBodySize)
	{
		*errorMessage = "Error: Body size is too small.";
		return false;
	}

	if (area > World::MaxBodySize)
	{
		*errorMessage = "Error: Body size is too large.";
		return false;
	}

	if (density < World::MinDensity)
	{
		*errorMessage = "Error: Body density is too low.";
		return false;
	}

	if (density > World::MaxDensity)
	{
		*errorMessage = "Error: Body density is too high.";
		return false;
	}

	restitution = clamp(restitution, 0.0f, 1.0f);

	float mass = density * area;

	body = new Body(position, density, mass, restitution, area, isStatic, radius, 0.0f, 0.0f, ShapeType::Circle);
	return true;
}

bool Body::CreateBox(Vector2f position, float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	float area = width * height;

	if (area < World::MinBodySize)
	{
		*errorMessage = "Error: Body size is too small.";
		return false;
	}

	if (area > World::MaxBodySize)
	{
		*errorMessage = "Error: Body size is too large.";
		return false;
	}

	if (density < World::MinDensity)
	{
		*errorMessage = "Error: Body density is too low.";
		return false;
	}

	if (density > World::MaxDensity)
	{
		*errorMessage = "Error: Body density is too high.";
		return false;
	}

	restitution = clamp(restitution, 0.0f, 1.0f);

	float mass = density * area;

	body = new Body(position, density, mass, restitution, area, isStatic, 0.0f, width, height, ShapeType::Box);
	return true;
}

void Body::Move(Vector2f v)
{
	position += v;
}

void Body::MoveTo(Vector2f v)
{
	position = v;
}

void Body::setVelocity(Vector2f v)
{
	linearVelocity = v;
}

void Body::Integrate(float dt)
{
	position += linearVelocity * dt;
}

Vector2f Body::getPosition() const
{
	return position;
}

float Body::clamp(float value, float min, float max)
{
	if (value < min) return min;
	if (value > max) return max;
	return value;
}
