#pragma once
#include "Body.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
class BodyRenderer
{
private:
	static void drawCircle(sf::RenderWindow& window, Body& body);

	static void drawBox(sf::RenderWindow& window, Body& body);
public:
	static void draw(sf::RenderWindow& window, Body& body);

	static void render(sf::RenderWindow& window, World& world);

	static void renderDebugContacts(Vector2f& vec, sf::RenderWindow& window);

	static void renderMousePosition(Vector2f& mousePos, sf::RenderWindow& window);
};

