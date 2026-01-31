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

		float angle = body.getAngle();
		sf::Vector2f center(
			body.getPosition().x,
			body.getPosition().y
		);

		sf::Vector2f end(
			center.x + std::cos(angle) * circle.radius,
			center.y + std::sin(angle) * circle.radius
		);
		sf::VertexArray line(sf::Lines, 2);

		line[0].position = center;
		line[0].color = body.getColor();   // ili sf::Color::Red

		line[1].position = end;
		line[1].color = body.getColor();

		window.draw(line);
}

void BodyRenderer::drawBox(sf::RenderWindow& window, Body& body)
{
	sf::ConvexShape quad;
	quad.setPointCount(4); // 4 verteksa + 1 za zatvaranje kvadrata

	sf::Color outlineColor = body.getColor();
	sf::Color color = sf::Color::Transparent;

	if (body.IsStatic)
		color = sf::Color(100, 100, 100); // Siva boja za staticne objekte
	
	Vector2f* transformedVertices = body.GetTransformedVertices();

	for (int i = 0; i < 4; ++i)
	{
		quad.setPoint(i, sf::Vector2f(transformedVertices[i].x, transformedVertices[i].y));
	}
	quad.setFillColor(color);
	quad.setOutlineColor(outlineColor);
	quad.setOutlineThickness(1.0f);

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
	auto y = world.contactPoints;
	for (Vector2f* point : y) {
		renderDebugContacts(*point, window);
	}
}

void BodyRenderer::renderDebugContacts(Vector2f& vec, sf::RenderWindow& window)
{
	sf::CircleShape contactPointShape(3.f);
	contactPointShape.setFillColor(sf::Color::Transparent);
	contactPointShape.setOutlineColor(sf::Color::Yellow);
	contactPointShape.setOutlineThickness(1.0f);
	contactPointShape.setOrigin(3.f, 3.f);
	contactPointShape.setPosition(vec.x, vec.y);
	window.draw(contactPointShape);
}

void BodyRenderer::renderMousePosition(Vector2f& mousePos, sf::RenderWindow& window)
{
	sf::CircleShape mouse(3.f);
	mouse.setFillColor(sf::Color::Yellow);
	mouse.setOutlineColor(sf::Color::Yellow);
	mouse.setOutlineThickness(1.0f);
	mouse.setOrigin(3.f, 3.f);
	mouse.setPosition(mousePos.x, mousePos.y);
	window.draw(mouse);
}
