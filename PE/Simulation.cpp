#include "Simulation.h"

Simulation::Simulation()
{
	initWindow();
}

sf::RenderWindow Simulation::window;

int Simulation::getWindowHight()
{
	return window.getSize().y;
}

int Simulation::getWindowWidth()
{
	return window.getSize().x;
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
			simClock.restart();
			world->step(fixedDt, 10);
			this->elapsedTime = simClock.getElapsedTime();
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


void Simulation::HandleInput()
{
	moveDir = { 0.f, 0.f };
	sf::Keyboard::setVirtualKeyboardVisible(true);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Tilde)) {
		cout << "Body Count: " << world->getBodyCount() << '\n';
		cout << "Elapsed Time per Step: " << this->elapsedTime.asMicroseconds() << " Ms\n";
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		moveDir.y -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		moveDir.y += 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		moveDir.x -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		moveDir.x += 1.f;

	if (math::Length(moveDir) > 0.f)
		world->moveBody(moveDir);

	if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
		if (!leftButtonPressed) {
			Body* body = nullptr;
			string* errorMessage = nullptr;
			Vector2f mousePos = Vector2f(static_cast<float>(sf::Mouse::getPosition(window).x),
				static_cast<float>(sf::Mouse::getPosition(window).y));
			if (mousePos.x > 0 && mousePos.x < window.getSize().x &&
				mousePos.y > 0 && mousePos.y < window.getSize().y) {
				Body::CreateBox(mousePos, 0.001, 50, 50, 0.7, false, body, errorMessage);
				world->AddBody(body);
				leftButtonPressed = true;
			}
		}
	}
	else
	{
		leftButtonPressed = false;
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
		if (!rightButtonPressed) {
			Body* body = nullptr;
			string* errorMessage = nullptr;
			Vector2f mousePos = Vector2f(static_cast<float>(sf::Mouse::getPosition(window).x),
				static_cast<float>(sf::Mouse::getPosition(window).y));
			Body::CreateCircle(mousePos, 0.001, 25, 0.5, false, body, errorMessage);
			world->AddBody(body);
			rightButtonPressed = true;
		}
	}
	else
	{
		rightButtonPressed = false;
	}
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
