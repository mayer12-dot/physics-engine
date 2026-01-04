#pragma once
#include "Vector2f.h"
#include "World.h"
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

	static float clamp(float value, float min, float max);
	
	Body(Vector2f position, float density, float mass, float restitution, float area,
		float isStatic, float radius, float width, float height, ShapeType shapeType);
public:
	const float Mass;
	const float Density;
	const float Restitution;
	const float Area;

	const bool IsStatic;

	const float Radius; // for circle shape
	const float Width, Height;  // for box shape

	const ShapeType shapeType;

	static bool CreateCircle(Vector2f position, float density, float radius, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	static bool CreateBox(Vector2f position, float density, float width, float height, float restitution, bool isStatic, Body*& body, std::string* errorMessage);

	void Move(Vector2f v);

	void MoveTo(Vector2f v);

	void setVelocity(Vector2f v);

	void Integrate(float dt);

	Vector2f getPosition() const;


};

