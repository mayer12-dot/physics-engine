#include "Body.h"
Body::Body(Vector2f position, float density, float mass, float restitution, Shape* shape, bool isStatic) 
	: Mass(mass), Density(density), Restitution(restitution), IsStatic(isStatic), shape(shape), inertia(CalculateRotationalInertia())
{
	if (isStatic)
	{
		this->inverseMass = 0.0f;
		this->inverseInertia = 0.0f;
	}
	else {
		this->inverseMass = 1 / mass;
		this->inverseInertia = 1 / inertia;
	}
	this->position = position;
	linearVelocity = Vector2f::Zero;
	rotation = 0.0f;
	angularVelocity = 0.0f;
	this->force = Vector2f::Zero;
}

float Body::CalculateRotationalInertia() const
{
	if (shape->type == ShapeType::Circle) {
		Circle* circle = static_cast<Circle*>(shape);
		return 0.5f * Mass * circle->radius * circle->radius;
	}
	else if (shape->type == ShapeType::Box)
	{
		Box* box = static_cast<Box*>(shape);
		return (1.0f / 12.0f) * Mass * (box->width * box->width + box->height * box->height);
	}
	else
	{
		// Za poligone, aproksimacija kao kutija
		Box* box = static_cast<Box*>(shape);
		return (1.0f / 12.0f) * Mass * (box->width * box->width + box->height * box->height);
	}
}

//void Body::CreateBoxVertices(float width, float height)
//{
//	vertices[0] = Vector2f(-width / 2, -height / 2);
//	vertices[1] = Vector2f(width / 2, -height / 2);
//	vertices[2] = Vector2f(width / 2, height / 2);
//	vertices[3] = Vector2f(-width / 2, height / 2);
//}

//array<int, 6> Body::CreateBoxTriangles()
//{
//	return { 0, 1, 2, 0, 2, 3 };
//}

Vector2f* Body::GetTransformedVertices()
{
	if (transformVerticesRequired)
	{
		const int count = this->shape->getVerticesCount();
		const Vector2f* vertices = this->shape->getVertices();
		Transform transform(this->position, rotation);
		for (int i = 0; i < count; i++)
		{
			transformedVertices[i] = Vector2f::VectorTransform(vertices[i], transform);
		}
	}
	this->transformVerticesRequired = false;

	return transformedVertices;
}

const Vector2f* Body::GetVertices() const
{
	return this->transformedVertices;
}


bool Body::CreateCircle(Vector2f position, float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	Shape* circle = new Circle(radius);

	float area = circle->GetArea();

	/*if (area < World::MinBodySize)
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
	}*/

	restitution = math::Clamp(restitution, 0.0f, 1.0f);

	float mass = density * area;

	body = new Body(position, density, mass, restitution, circle, isStatic);
	return true;
}

bool Body::CreateBox(Vector2f position, float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	body = nullptr;
	errorMessage = new string();

	Shape* box = new Box(width, height);

	float area = box->GetArea();

	/*if (area < World::MinBodySize)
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
	}*/

	restitution = math::Clamp(restitution, 0.0f, 1.0f);

	float mass = density * area;

	body = new Body(position, density, mass, restitution, box, isStatic);
	return true;
}

bool Body::CreatePolygon(Vector2f position, float density, Vector2f* vertices, int vertexCount, float restitution, bool isStatic, Body*& body, std::string* errorMessage)
{
	return false;
}

void Body::Move(Vector2f v)
{
	if (v.x > 0)
		movableRight = 1;
	else if (v.x < 0)
		movableLeft = 1;
	if (v.y > 0)
		movableDown = 1;
	else if (v.y < 0)
		movableUp = 1;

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
	this->rotation += this->angularVelocity * dt;

	this->force = Vector2f::Zero;

	this->resetMovementFlags();
}

void Body::Rotate(float angle)
{
	rotation += angle;
	this->transformVerticesRequired = true;
}

void Body::addForce(Vector2f f)
{
	this->force = f;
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
	movableRight = false;
	movableLeft = false;
	movableUp = false;
	movableDown = false;
	moved = false;
}
