#pragma once
#include "BodyRenderer.h"
#include "Math.h"
#include "Collisions.h"
#include <iostream>
#include <sstream>
#include <String>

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

	void updateGui();

private:
	bool leftButtonPressed = false;
	bool rightButtonPressed = false;

	World* world;
	static sf::RenderWindow window;

	sf::Clock simClock;
	sf::Time elapsedTime;
	sf::Clock sampleClock;

	// counters
	double totalWorldStepTime = 0.0;
	int totalBodyCount = 0;
	int totalSampleCount = 0;

	sf::Font font;
	sf::Text guiText;
	sf::FloatRect guiTextRect;
	sf::RectangleShape textBackground;

	Vector2f moveDir;
	Vector2f mousePos;
	Vector2f closestPoint;

	void initWindow();
	void HandleInput();

	void ProcessEvents();

	void Render();

};

