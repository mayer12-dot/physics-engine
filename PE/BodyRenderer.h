#pragma once
#include "Body.h"
#include <SFML/Graphics.hpp>
#include <iostream>
class BodyRenderer
{
public:
	static void draw(sf::RenderWindow& window, Body& body);
};

