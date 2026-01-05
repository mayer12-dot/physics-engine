#pragma once
#include "Vector2f.h"
#include "World.h"
#include "Transform.h"
#include <array>
#include <SFML/Graphics.hpp>
#define PI 3.14159265358979323846f

using namespace std;

enum class ShapeType
{
	Circle = 0,
	Box = 1
};

class Body
{

private:
	Vector2f position;
	Vector2f linearVelocity;
	float rotation;
	float angularVelocity;

	bool transformVerticesRequired;

	static float clamp(float value, float min, float max);

	Body(Vector2f position, float density, float mass, float restitution, float area,
		float isStatic, float radius, float width, float height, ShapeType shapeType);

	void CreateBoxVertices(float width, float height);

	array<int, 6> CreateBoxTriangles();

	sf::Color color;

public:
	const float Mass;
	const float Density;
	const float Restitution;
	const float Area;

	const bool IsStatic;

	const float Radius; // for circle shape
	const float Width, Height;  // for box shape
	Vector2f vertices[4]; // for box shape
	Vector2f transformedVertices[4]; // for box shape
	array<int, 6> boxTriangles; // for box shape

	Vector2f* GetTransformedVertices();

	const ShapeType shapeType;

	static bool CreateCircle(Vector2f position, float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreateBox(Vector2f position, float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	void Move(Vector2f v);

	void MoveTo(Vector2f v);

	void setVelocity(Vector2f v);

	void Integrate(float dt);

	void Rotate(float angle);

	Vector2f getPosition() const;

	void setColor(sf::Color color);

	sf::Color getColor();
};

