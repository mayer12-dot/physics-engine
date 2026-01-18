#pragma once
#include "Vector2f.h"
#include "Shape.h"
#include <vector>
#include "Math.h"

class Body; // Forward declaration

using namespace std;
class World
{
public:
	static const float MinBodySize;
	static const float MaxBodySize;

	static const float MinDensity;
	static const float MaxDensity;

	World();

	void AddBody(Body* body);

	void RemoveBody(Body* body);

	bool getBody(int index, Body* body, ShapeType type);

	int getBodyCount();

	std::vector<Body*> getBodies();

	//update metode
	void step(float dt);

	void moveBody(Vector2f dir);

	void collideWithWalls(float x, float y, Body*& body);
private:
	
	void integrateBodies(float dt);
	void detectCollisions();
	void resolveCollisions(Body* bodyA, Body* bodyB, Vector2f normal, float depth);
	void realisticCollisionResponse(Body* bodyA, Body* bodyB, Vector2f normal, float depth);

	//void sortBoxes();
	//void sortCircles();
	void sortAllBodies();

	Vector2f gravity;
	//vector<Body*> circleBodies;
	//vector<Body*> boxBodies;
	vector<Body*> allBodies;
	Vector2f moveDir;
};

