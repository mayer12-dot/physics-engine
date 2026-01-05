#include "BodyRenderer.h"

void BodyRenderer::draw(sf::RenderWindow& window, Body& body)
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
			sf::VertexArray quad(sf::LinesStrip, 5); // 4 verteksa + 1 za zatvaranje

			Vector2f* transformedVertices = body.GetTransformedVertices();

			for (int i = 0; i < 4; ++i)
			{
				quad[i].position = sf::Vector2f(transformedVertices[i].x + body.getPosition().x, transformedVertices[i].y + body.getPosition().y);
				quad[i].color = sf::Color::Red; // boja verteksa
			}
			// Dodajemo prvi verteks ponovo da zatvorimo kvadrat
			quad[4].position = sf::Vector2f(transformedVertices[0].x + body.getPosition().x, transformedVertices[0].y + body.getPosition().y);
			quad[4].color = sf::Color::Red;
			window.draw(quad);
			break;
		}
	default:
		break;
	}
}
