#pragma once
#include "BodyRenderer.h"
#include "Math.h"
#include "Collisions.h"
#include <iostream>

using namespace std;

class Simulation
{
public:
	Simulation();

	void Run();

	
	void AddBody(Body* body)
	{
		bodies.push_back(body);
		std::cout << "Body added. Type: ";
		body->shape->print(); 
		cout << '\n';
	}

	void setWorld(World* w) {
		this->world = w;
	}

	void addBodies(const vector<Body*>& newBodies)
	{
		bodies.insert(bodies.end(), newBodies.begin(), newBodies.end());
	}

	void ResolveCollisions();

	void RotateBody(Body* body, float angle)
	{
		if (body != nullptr)
			body->Rotate(angle);
	}
private:
	World* world;
	sf::RenderWindow window;
	vector<Body*> bodies;

	Vector2f moveDir;
	void initWindow();
	void HandleInput();
	void WrapAroundScreen();

	void moveBodies(Body* bodyA, Body* bodyB, Vector2f normal, float depth);

	void Update(float deltaTime);

	void ProcessEvents();

	void Render();
};

