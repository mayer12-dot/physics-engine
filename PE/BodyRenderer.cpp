#include "BodyRenderer.h"

void BodyRenderer::draw(sf::RenderWindow& window, Body& body)
{
	switch (body.shape->type)
	{
		case ShapeType::Circle:
		{
			Circle& circle = static_cast<Circle&>(*body.shape);
			sf::CircleShape circleShape(circle.radius);
			circleShape.setOutlineColor(sf::Color::Green);
			circleShape.setFillColor(sf::Color::Transparent);
			circleShape.setOutlineThickness(1.0f);
			circleShape.setOrigin(circle.radius, circle.radius);
			circleShape.setPosition(body.getPosition().x, body.getPosition().y);
			window.draw(circleShape);
			break;
		}
		case ShapeType::Box:
		{
			sf::VertexArray quad(sf::LinesStrip, 5); // 4 verteksa + 1 za zatvaranje

			Vector2f* transformedVertices = body.GetTransformedVertices();

			for (int i = 0; i < 4; ++i)
			{
				quad[i].position = sf::Vector2f(transformedVertices[i].x, transformedVertices[i].y);
				quad[i].color = body.getColor(); // boja verteksa
			}
			// Dodajemo prvi verteks ponovo da zatvorimo kvadrat
			quad[4].position = sf::Vector2f(transformedVertices[0].x, transformedVertices[0].y);
			quad[4].color = body.getColor();
			window.draw(quad);
			break;
		}
	default:
		break;
	}
}
