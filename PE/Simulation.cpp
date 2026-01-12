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
			Update(fixedDt);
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
	for (auto body : bodies) {
		body->setColor(sf::Color::Blue);
	}

	for (size_t i = 0; i < bodies.size() - 1; i++) {
		Body* bodyA = bodies[i];
		for (size_t j = i + 1; j < bodies.size(); j++) {
			Body* bodyB = bodies[j];
			Vector2f normal;
			float depth;
			if (bodyA->shapeType == ShapeType::Circle && bodyB->shapeType == ShapeType::Circle)
				if (Collisions::CircleVsCircle(*bodyA, *bodyB, normal, depth)) {
					// Simple collision response: separate the bodies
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
				}
			if (bodyA->shapeType == ShapeType::Box && bodyB->shapeType == ShapeType::Box) {
				if (Collisions::PolygonVsPolygon(bodyA->GetTransformedVertices(), 4, bodyB->GetTransformedVertices(), 4, normal, depth))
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
					bodyA->setColor(sf::Color::Red);
					bodyB->setColor(sf::Color::Red);
				}
			}

			if (bodyA->shapeType == ShapeType::Circle && bodyB->shapeType == ShapeType::Box) {
				if (Collisions::CircleVsPolygon(bodyA->getPosition(), bodyA->Radius, bodyB->GetTransformedVertices(), 4, normal, depth)) {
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
					bodyA->setColor(sf::Color::Red);
					bodyB->setColor(sf::Color::Red);
				}
			}
			if (bodyA->shapeType == ShapeType::Box && bodyB->shapeType == ShapeType::Circle) {
				if (Collisions::CircleVsPolygon(bodyB->getPosition(), bodyB->Radius, bodyA->GetTransformedVertices(), 4, normal, depth)) {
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
					bodyA->setColor(sf::Color::Red);
					bodyB->setColor(sf::Color::Red);
				}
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

void Simulation::Update(float deltaTime)
{
	const float speed = 200.f; // px/sec

	if (math::Length(moveDir) > 0)
		moveDir = math::Normalize(moveDir);
	bool flag = true;
	bodies[2]->setVelocity(moveDir * speed);
	for (Body* body : bodies)
		if (body != nullptr) {

			body->Integrate(deltaTime);
			if (!flag)
				this->RotateBody(body, PI / 2.f * deltaTime);

			flag = !flag;
		}
	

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
	for (Body* body : bodies)
	{
		if (body != nullptr)
			BodyRenderer::draw(window, *body);
		else
			cout << "Warning: Attempted to render a null body pointer.\n";
	}
	window.display();
}
