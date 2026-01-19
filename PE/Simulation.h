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

	static int getWindowHight();

	static int getWindowWidth();

	void Run();

	void setWorld(World* w) {
		this->world = w;
	}

private:
	bool leftButtonPressed = false;
	bool rightButtonPressed = false;

	World* world;
	static sf::RenderWindow window;

	sf::Clock simClock;
	sf::Time elapsedTime;

	Vector2f moveDir;
	void initWindow();
	void HandleInput();

	void ProcessEvents();

	void Render();

};

