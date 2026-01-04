#pragma once
#include "BodyRenderer.h"
#include <iostream>

using namespace std;
class Simulation
{
public:
	Simulation();

	void Run();

	void initWindow();
	void AddBody(Body* body)
	{
		bodies.push_back(body);
	}
private:

	sf::RenderWindow window;
	vector<Body*> bodies;

	

	void Update(float deltaTime);

	void ProcessEvents();

	void Render();
};

