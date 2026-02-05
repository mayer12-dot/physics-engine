#include "Body.h"
Body::Body(float density, float mass, float inertia, float restitution, Shape* shape, bool isStatic)
	: Mass(mass), Inertia(inertia), Density(density), Restitution(restitution), IsStatic(isStatic), shape(shape),
	StaticFriction(0.6f), DynamicFriction(0.3f)
{
	this->position = Vector2f::Zero;
	this->inverseMass = !isStatic ? 1 / mass : 0.f;
	this->inverseInertia = !isStatic ? 1 / inertia : 0.f;
	linearVelocity = Vector2f::Zero;
	angle = 0.0f;
	angularVelocity = 0.0f;
	this->force = Vector2f::Zero;
}

//array<int, 6> Body::CreateBoxTriangles()
//{
//	return { 0, 1, 2, 0, 2, 3 };
//}

Vector2f* Body::GetTransformedVertices()
{
	Transform t{this->position, this->angle};
	this->shape->getTransformedVertices(t, this->transformedVertices);
	return transformedVertices;
}

const Vector2f* Body::GetVertices() const
{
	return this->transformedVertices;
}


bool Body::CreateCircle(float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	Shape* circle = new Circle(radius);

	float mass = 0.f;
	float inertia = 0.f;

	restitution = math::Clamp(restitution, 0.0f, 1.0f);

	if (!isStatic) {
		float area = circle->GetArea();
		mass = density * area;
		inertia = 0.5f * mass * radius * radius;
	}

	body = new Body(density, mass, inertia, restitution, circle, isStatic);
	return true;
}

bool Body::CreateBox(float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	Shape* box = new Box(width, height);

	float mass = 0.f;
	float inertia = 0.f;

	restitution = math::Clamp(restitution, 0.0f, 1.0f);

	if (!isStatic) {
		float area = box->GetArea();
		mass = density * area;
		inertia = (1.0f / 12.0f) * mass * (width * width + height * height);
	}

	body = new Body(density, mass, inertia, restitution, box, isStatic);
	return true;
}

bool Body::CreatePolygon(Vector2f position, float density, Vector2f* vertices, int vertexCount, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	return false;
}

void Body::Move(Vector2f v)
{
	moved = true;
	position += v;
	this->transformVerticesRequired = true;
}

void Body::MoveTo(Vector2f v)
{
	position = v;
	this->transformVerticesRequired = true;
}

void Body::setVelocity(Vector2f v)
{
	linearVelocity = v;
}

void Body::Integrate(float dt, Vector2f gravity)
{
	//force = mass * acceleration
	//Vector2f acceleration = this->force * this->inverseMass;
	//this->linearVelocity += acceleration * dt;
	this->transformVerticesRequired = true;
	
	if (IsStatic)
		return;

	this->linearVelocity += gravity * dt;
	this->position += this->linearVelocity * dt;
	this->angle += this->angularVelocity * dt;

	this->force = Vector2f::Zero;

	this->resetMovementFlags();
}

void Body::Rotate(float angle)
{
	this->angle += angle;
	this->transformVerticesRequired = true;
}

void Body::RotateTo(float angle)
{
	this->angle = angle;
	this->transformVerticesRequired = true;
}

void Body::addForce(Vector2f f)
{
	this->force = f;
}

void Body::setPosiotion(Vector2f position)
{
	this->position = position;
}

float Body::getAngle()
{
	return this->angle;
}

float Body::getAngularVelosity()
{
	return this->angularVelocity;
}

void Body::setAngularVelocity(float value)
{
	this->angularVelocity = value;
}

Vector2f Body::getPosition() const
{
	return position;
}

AABB Body::getAABB()
{
	if (shape->type == ShapeType::Box || shape->type == ShapeType::Polygon)
	{
		const Vector2f* vertices = this->GetTransformedVertices();
		float minX = vertices[0].x;
		float maxX = vertices[0].x;
		float minY = vertices[0].y;
		float maxY = vertices[0].y;
		int count = shape->getVerticesCount();
		for (int i = 1; i < count; i++)
		{
			if (vertices[i].x < minX) minX = vertices[i].x;
			if (vertices[i].x > maxX) maxX = vertices[i].x;
			if (vertices[i].y < minY) minY = vertices[i].y;
			if (vertices[i].y > maxY) maxY = vertices[i].y;
		}
		return AABB(Vector2f(minX, minY), Vector2f(maxX, maxY));
	}
	else if (shape->type == ShapeType::Circle)
	{
		Circle* circle = static_cast<Circle*>(shape);
		float radius = circle->radius;
		return AABB(Vector2f(position.x - radius, position.y - radius),
					Vector2f(position.x + radius, position.y + radius));
	}
	else
	{
		// For other shapes, return a default AABB (could be improved)
		return AABB(position, position);
	}
}

void Body::setColor(sf::Color color)
{
	this->color = color;
}

sf::Color Body::getColor() const
{
	return this->color;
}

void Body::resetMovementFlags()
{
	moved = false;
}
