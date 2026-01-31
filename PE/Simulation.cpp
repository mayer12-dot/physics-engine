#include "Simulation.h"

Simulation::Simulation()
{
	if (!this->font.loadFromFile("Fonts/Cookies Gingerbread.otf"))
	{
		std::cerr << " ! ERROR::SIMULATION::CONSTRUCTOR COULD NOT LOAD FONT FILE\n";
	}

	this->guiText.setFont(this->font);
	this->guiText.setCharacterSize(32);
	this->guiText.setFillColor(sf::Color::White);
	this->guiText.setPosition(10.f, 10.f);
	this->guiText.setString("");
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

	sampleClock.restart();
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

			this->totalWorldStepTime = this->elapsedTime.asMicroseconds();
			this->totalBodyCount = world->getBodyCount();
			this->totalSampleCount++;

			accumulator -= fixedDt;
		}

		Render();
	}
}

void Simulation::updateGui()
{
	std::stringstream ss;

	ss << "Body Count: " << this->totalBodyCount << '\n' << "Average Step Time: " << this->totalWorldStepTime;// / this->totalSampleCount;
	//ss << sampleClock.getElapsedTime().asMicroseconds() << " Us\n";

	this->guiText.setString(ss.str());
	this->guiTextRect = this->guiText.getLocalBounds();
	this->textBackground.setFillColor(sf::Color(0, 0, 0, 150));
	this->textBackground.setSize(sf::Vector2f(guiTextRect.width + 10, guiTextRect.height + 10));
	this->textBackground.setPosition(this->guiText.getPosition().x + guiTextRect.left - 5,
		this->guiText.getPosition().y + guiTextRect.top - 5);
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
				Body::CreateBox(0.001, 50, 50, 0.4, false, body, errorMessage);
				body->setPosiotion(mousePos);
				/*Vector2f* vertices = new Vector2f[5]{
					Vector2f(-30.f, -30.f),
					Vector2f(30.f, -30.f),
					Vector2f(50.f, 0.f),
					Vector2f(0.f, 50.f),
					Vector2f(-50.f, 0.f)
				};
				for (int i = 0; i < 5; i++) {
					vertices[i] += mousePos;
				}
				Body::CreatePolygon(mousePos, 0.001, vertices, 5, 0.7, false, body, errorMessage);*/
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
			Body::CreateCircle(0.001, 25, 0.5, false, body, errorMessage);
			body->setPosiotion(mousePos);
			world->AddBody(body);
			rightButtonPressed = true;
		}
	}
	else
	{
		rightButtonPressed = false;
	}
	/*sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
	mousePos = Vector2f(window.mapPixelToCoords(pixelPos).x, window.mapPixelToCoords(pixelPos).y);

	Body* bodyA = nullptr;
	if (!this->world->getBody(0, bodyA, ShapeType::Box)) {
		cout << "GRESKA";
	}
	else {
		Vector2f* verts = bodyA->GetTransformedVertices();
		float nbt;
		Collisions::PointSegmentDistance(mousePos, verts[0], verts[1], nbt, closestPoint);
	}*/
	//mousePos.x -= this->window.getPosition().x;
	//mousePos.y -= this->window.getPosition().y;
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

	//BodyRenderer::renderMousePosition(mousePos, this->window);

	//BodyRenderer::renderMousePosition(closestPoint, this->window);

	sf::Time guiInterval = sf::seconds(0.5f);

	if (sampleClock.getElapsedTime() > guiInterval) {
		this->updateGui();
		sampleClock.restart();
	}

	window.draw(this->textBackground);
	window.draw(this->guiText);

	window.display();
}
