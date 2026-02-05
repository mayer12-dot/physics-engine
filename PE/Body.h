#pragma once
#include "Vector2f.h"
#include "World.h"
#include "Transform.h"
#include <array>
#include <SFML/Graphics.hpp>
#include "Shape.h"
#include "Box.h"
#include "Circle.h"
#include "AABB.h"


using namespace std;

class Body
{

private:
	float angle;
	float angularVelocity;

	Vector2f force;

	void resetMovementFlags();

	Body(float density, float mass, float inertia, float restitution, Shape* shape, bool isStatic);

	//array<int, 6> CreateBoxTriangles();

	sf::Color color;

public:
	//variables
	//add AABB aabb if needed
	Vector2f position;
	Shape* shape;
	bool moved = false;
	bool transformVerticesRequired = false;
	Vector2f linearVelocity;
	const float Mass;
	float inverseMass;
	float Inertia;
	float inverseInertia;
	const float Density;
	const float Restitution;
	const float StaticFriction;
	const float DynamicFriction;

	const bool IsStatic;

	Vector2f transformedVertices[4];
	//array<int, 6> boxTriangles;

	Vector2f* GetTransformedVertices();
	const Vector2f* GetVertices() const;

	// Concrete constructors
	static bool CreateCircle(float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreateBox(float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreatePolygon(Vector2f position, float density, Vector2f* vertices, int vertexCount, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	void Move(Vector2f v);

	void MoveTo(Vector2f v);

	void setVelocity(Vector2f v);

	void Integrate(float dt, Vector2f gravity);

	void Rotate(float angle);

	void RotateTo(float angle);

	void addForce(Vector2f f);

	void setPosiotion(Vector2f position);

	float getAngle();

	float getAngularVelosity();

	void setAngularVelocity(float value);

	Vector2f getPosition() const;

	AABB getAABB();

	// Colors functions
	void setColor(sf::Color color);

	sf::Color getColor() const;
};

