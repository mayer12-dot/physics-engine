#pragma once
#include "Vector2f.h"
#include "Shape.h"
#include <vector>
#include "Math.h"
#include "CollisionManifold.h"

class Body; // Forward declaration

using namespace std;
class World
{
public:
	static const float MinBodySize;
	static const float MaxBodySize;

	static const float MinDensity;
	static const float MaxDensity;

	static const int MinIterations = 1;
	static const int MaxIterations = 128;

	World();

	void AddBody(Body* body);

	void RemoveBody(Body* body);

	bool getBody(int index, Body*& body, ShapeType type);

	int getBodyCount();

	std::vector<Body*> getBodies();

	//update metode
	void step(float dt, int totalIterations);

	void moveBody(Vector2f dir);

	vector<Vector2f*> contactPoints; // for debug rendering
	
private:
	
	const float RESTING_THRESHOLD = 1.0f;
	const float VELOCITY_SLOP = 0.1f;
	const float PENETRATION_SLOP = 0.01f;
	const float MAX_PENETRATION = 0.05f;
	const float BAUMGARTE = 0.2f;

	void integrateBodies(float dt);
	void detectCollisions();
	void separateBodies(CollisionManifold* collision);
	void basicCollisionResponse(CollisionManifold* collision);
	void angularCollisionResponse(CollisionManifold* collision);
	void angularCollisionResponseWithFriction(CollisionManifold* collision);

	void sortAllBodies();
	void deleteContacts();

	void BraodPhase();
	void NarrowPhase();

	Vector2f gravity;
	vector<Body*> allBodies;
	vector<CollisionManifold*> contacts;
	Vector2f moveDir;
};

