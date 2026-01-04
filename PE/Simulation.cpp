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
	for (Body* body : bodies)
	{
		// Update body physics here
		//body.update();
	}
	const float speed = 200.f; // px/sec

	if (math::Length(moveDir) > 0)
		moveDir = math::Normalize(moveDir);

	bodies[2]->setVelocity(moveDir * speed);
	bodies[2]->Integrate(deltaTime);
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
