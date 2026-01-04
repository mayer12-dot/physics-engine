#pragma once
#include "Body.h"
#include <SFML/Graphics.hpp>
class BodyRenderer
{
public:
	static void draw(sf::RenderWindow& window, const Body& body);
};

