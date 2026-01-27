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
	float rotation;
	float angularVelocity;
	
	Vector2f force;


	void resetMovementFlags();

	Body(Vector2f position, float density, float mass, float restitution, Shape* shape, bool isStatic);

	//void CreateBoxVertices(float width, float height);

	//array<int, 6> CreateBoxTriangles();

	float CalculateRotationalInertia() const;

	sf::Color color;

public:
	//add AABB aabb if needed
	bool moved = false;
	bool movableRight;
	bool movableLeft;
	bool movableUp;
	bool movableDown;
	Vector2f position;
	bool transformVerticesRequired = false;
	Vector2f linearVelocity;
	Shape* shape;
	const float Mass;
	float inverseMass;
	float inertia;
	float inverseInertia;
	const float Density;
	const float Restitution;
	//const float Area;

	const bool IsStatic;

	//const float Radius; // for circle shape
	//const float Width, Height;  // for box shape
	//Vector2f vertices[4]; // for box shape
	Vector2f transformedVertices[4]; // for box shape
	//array<int, 6> boxTriangles; // for box shape

	Vector2f* GetTransformedVertices();
	const Vector2f* GetVertices() const;

	static bool CreateCircle(Vector2f position, float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreateBox(Vector2f position, float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreatePolygon(Vector2f position, float density, Vector2f* vertices, int vertexCount, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	void Move(Vector2f v);

	void MoveTo(Vector2f v);

	void setVelocity(Vector2f v);

	void Integrate(float dt, Vector2f gravity);

	void Rotate(float angle);

	void addForce(Vector2f f);

	Vector2f getPosition() const;

	AABB getAABB();

	void setColor(sf::Color color);

	sf::Color getColor() const;
};

