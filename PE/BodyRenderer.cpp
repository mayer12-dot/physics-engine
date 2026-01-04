#include "BodyRenderer.h"

void BodyRenderer::draw(sf::RenderWindow& window, const Body& body)
{
	switch (body.shapeType)
	{
		case ShapeType::Circle:
		{
		sf::CircleShape circleShape(body.Radius);
		circleShape.setOutlineColor(sf::Color::Green);
		circleShape.setFillColor(sf::Color::Transparent);
		circleShape.setOutlineThickness(1.0f);
		circleShape.setOrigin(body.Radius, body.Radius);
		circleShape.setPosition(body.getPosition().x, body.getPosition().y);
		window.draw(circleShape);
		break;
		}
		case ShapeType::Box:
		{
			sf::RectangleShape rectangleShape(sf::Vector2f(body.Width, body.Height));
			rectangleShape.setOutlineColor(sf::Color::Blue);
			rectangleShape.setFillColor(sf::Color::Transparent);
			rectangleShape.setOutlineThickness(1.0f);
			rectangleShape.setOrigin(body.Width / 2.0f, body.Height / 2.0f);
			rectangleShape.setPosition(body.getPosition().x, body.getPosition().y);
			window.draw(rectangleShape);
			break;
		}
	default:
		break;
	}
}
