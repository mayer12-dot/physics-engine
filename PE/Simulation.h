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

	void setWorld(World* w) {
		this->world = w;
	}

private:
	bool leftButtonPressed = false;
	bool rightButtonPressed = false;

	World* world;
	sf::RenderWindow window;

	Vector2f moveDir;
	void initWindow();
	void HandleInput();

	void ProcessEvents();

	void Render();

};

