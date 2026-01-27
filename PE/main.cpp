#include <iostream>
#include <chrono>
#include "Simulation.h"

using namespace std;

int main() {
	float x1 = 12.f;
	float y1 = 5.f;
	float x2 = 0.003f;
	float y2 = 0.004f;

	Vector2f a(x1, y1);
	Vector2f b(x2, y2);

	World* world = new World();

	//auto start = chrono::high_resolution_clock::now();

	//for (int i = 0; i < 1'000'000; ++i)
	//{
	//	/*x1 += x2;
	//	y1 += y2;*/
	//	a += b;
	//}
	//auto end = chrono::high_resolution_clock::now();

	//chrono::duration<double, std::milli> duration = end - start;
	//std::cout << x1 << ' ' << y1 << '\n' << "Elapsed time: " << duration.count() << " ms\n";

	//cout << math::Length(a) << endl;

	Simulation simulation;
	
	//simulation.AddBody(body2);
	simulation.setWorld(world);
	//Ground body
	Body* ground;
	if (Body::CreateBox(0.f, 1000.f, 40.f, 1.f, true, ground, nullptr))
	{
		ground->setColor(sf::Color(150, 75, 0));
		ground->setPosiotion(Vector2f(600, 700));
		world->AddBody(ground);
	}
	else
	{
		cout << "Failed to create ground body." << endl;
		return -1;
	}
	Body* ramp1;
	if (Body::CreateBox(0, 300, 30, 1, true, ramp1, nullptr)) {
		ramp1->setColor(sf::Color(222, 30, 55));
		ramp1->setPosiotion(Vector2f(300, 300));
		ramp1->Rotate(math::PI / 10);
		world->AddBody(ramp1);
	}
	else
	{
		cout << "Failed to create ramp 1." << endl;
		return -1;
	}
	
	Body* ramp2;
	if (Body::CreateBox(0, 500, 30, 1, true, ramp2, nullptr)) {
		ramp2->setColor(sf::Color(222, 30, 55));
		ramp2->setPosiotion(Vector2f(700, 500));
		ramp2->Rotate(-math::PI / 10);
		world->AddBody(ramp2);
	}
	else
	{
		cout << "Failed to create ramp 2." << endl;
		return -1;
	}
	//Body* ramp3;
	//if (Body::CreateBox(Vector2f(600, 500), 0, 500, 30, 1, true, ramp3, nullptr)) {
	//	ramp3->setColor(sf::Color(222, 30, 55));
	//	//ramp3->Rotate(-math::PI / 10);
	//	world->AddBody(ramp3);
	//}
	//else
	//{
	//	cout << "Failed to create ramp 2." << endl;
	//	return -1;
	//}
	simulation.Run();

	return 0;
}