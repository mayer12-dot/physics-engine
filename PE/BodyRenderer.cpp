#include "BodyRenderer.h"

void BodyRenderer::drawCircle(sf::RenderWindow& window, Body& body)
{
		Circle& circle = static_cast<Circle&>(*body.shape);
		sf::CircleShape circleShape(circle.radius);
		circleShape.setOutlineColor(body.getColor());
		circleShape.setFillColor(sf::Color::Transparent);
		circleShape.setOutlineThickness(1.0f);
		circleShape.setOrigin(circle.radius, circle.radius);
		circleShape.setPosition(body.getPosition().x, body.getPosition().y);
		window.draw(circleShape);
}

void BodyRenderer::drawBox(sf::RenderWindow& window, Body& body)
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
}

void BodyRenderer::draw(sf::RenderWindow& window, Body& body)
{
	switch (body.shape->type)
	{
		case ShapeType::Circle:
		{
			drawCircle(window, body);
			break;
		}
		case ShapeType::Box:
		{
			drawBox(window, body);
			break;
		}
	default:
		break;
	}
}

void BodyRenderer::render(sf::RenderWindow& window, World& world)
{
	auto x = world.getBodies();
	for (Body* b : x) {
		draw(window, *b);
	}
}
