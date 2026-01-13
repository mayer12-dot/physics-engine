#include "Simulation.h"

Simulation::Simulation()
{
	initWindow();
}

void Simulation::Run()
{
	const float fixedDt = 1.0f / 60.0f;
	float accumulator = 0.0f;

	sf::Clock clock;

	while (window.isOpen())
	{
		float frameTime = clock.restart().asSeconds();
		accumulator += frameTime;

		ProcessEvents();

		while (accumulator >= fixedDt)
		{
			world->moveBody(moveDir);
			world->step(fixedDt);
			accumulator -= fixedDt;
		}

		Render();
	}
}

void Simulation::initWindow()
{
	window.create(sf::VideoMode(1200, 800), "Physics Engine Simulation");
	window.setFramerateLimit(60); //Kljucno za cpu usage
}

void Simulation::ResolveCollisions()
{
	for (auto& body : bodies) {
		if (body->shape->type == ShapeType::Box)
			body->setColor(sf::Color::Blue);
		else if (body->shape->type == ShapeType::Circle)
			body->setColor(sf::Color::Green);
	}

	for (size_t i = 0; i < bodies.size() - 1; i++) {
		Body* bodyA = bodies[i];
		for (size_t j = i + 1; j < bodies.size(); j++) {
			Body* bodyB = bodies[j];
			Vector2f normal;
			float depth;
			bool collisionDetected = false;
			Body* col1 = nullptr;
			Body* col2 = nullptr;
			if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Circle)
				if (Collisions::CircleVsCircle(*bodyA, *bodyB, normal, depth)) {
					col1 = bodyA;
					col2 = bodyB;
					collisionDetected = true;
				}
			if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Box) {
				if (Collisions::PolygonVsPolygon(bodyA->GetTransformedVertices(), 4, bodyB->GetTransformedVertices(), 4, normal, depth))
				{
					col1 = bodyA;
					col2 = bodyB;
					collisionDetected = true;
				}
			}

			if (bodyA->shape->type == ShapeType::Circle && bodyB->shape->type == ShapeType::Box) {
				Circle* circleShape = static_cast<Circle*>(bodyA->shape);
				if (Collisions::CircleVsPolygon(bodyA->getPosition(), circleShape->radius, bodyB->GetTransformedVertices(), 4, normal, depth)) {
					col1 = bodyA;
					col2 = bodyB;
					collisionDetected = true;
				}
			}
			if (bodyA->shape->type == ShapeType::Box && bodyB->shape->type == ShapeType::Circle) {
				Circle* circleShape = static_cast<Circle*>(bodyB->shape);
				if (Collisions::CircleVsPolygon(bodyB->getPosition(), circleShape->radius, bodyA->GetTransformedVertices(), 4, normal, depth)) {
					col1 = bodyB;
					col2 = bodyA;
					collisionDetected = true;
				}
			}
			if (collisionDetected) {
				moveBodies(col1, col2, normal, depth);
			}
		}
	}

}

void Simulation::HandleInput()
{
	moveDir = { 0.f, 0.f };

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		moveDir.y -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		moveDir.y += 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		moveDir.x -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		moveDir.x += 1.f;
}

void Simulation::WrapAroundScreen()
{
	float x = window.getSize().x;
	float y = window.getSize().y;
	vector<Body*> bodies = this->world->getBodies();
	for (auto& body : bodies)
	{
		if (body->getPosition().x < x)
			body->MoveTo(Vector2f(body->getPosition().x + x, body->getPosition().y));
		else if (body->getPosition().x > x)
			body->MoveTo(Vector2f(body->getPosition().x - x, body->getPosition().y));
		if (body->getPosition().y < 0)
			body->MoveTo(Vector2f(body->getPosition().x, body->getPosition().y + y));
		else if (body->getPosition().y > y)
			body->MoveTo(Vector2f(body->getPosition().x, body->getPosition().y - y));
	}
}

void Simulation::moveBodies(Body* bodyA, Body* bodyB, Vector2f normal, float depth)
{
	if (!bodyA->IsStatic && !bodyB->IsStatic) {
		bodyA->Move(-normal * (depth / 2));
		bodyB->Move(normal * (depth / 2));
	}
	else if (!bodyA->IsStatic) {
		bodyA->Move(-normal * depth);
	}
	else if (!bodyB->IsStatic) {
		bodyB->Move(normal * depth);
	}
	else
	{
		bodyA->Move(-normal * (depth / 2));
		bodyB->Move(normal * (depth / 2));
	}
	bodyA->setColor(sf::Color::Red);
	bodyB->setColor(sf::Color::Red);
}

void Simulation::Update(float deltaTime)
{
	const float speed = 200.f; // px/sec

	if (math::Length(moveDir) > 0)
		moveDir = math::Normalize(moveDir);

	bodies[2]->setVelocity(moveDir * speed);
	for (Body* body : bodies)
		if (body != nullptr) {

			body->Integrate(deltaTime);
			//this->RotateBody(body, math::PI / 2.f * deltaTime);
		}
	world->moveBody(moveDir);

	ResolveCollisions();
}

void Simulation::ProcessEvents()
{
	sf::Event event;
	while (window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
			window.close();

	}

	HandleInput();
}

void Simulation::Render()
{
	window.clear(sf::Color::Black);
	
	BodyRenderer::render(window, *this->world);

	window.display();
}
