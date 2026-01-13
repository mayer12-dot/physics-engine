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

	vector<Body*> bodies;
	World* world = new World();
	Body* body;
	Body* body2;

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
	body = nullptr;
	body2 = nullptr;
	
	if (Body::CreateCircle(Vector2f(300.f, 300.f), 1.0f, 50.0f, 0.5f, true, body, nullptr))
	{
		cout << "Circle body created successfully.\n";
		world->AddBody(body);
	}
	else
	{
		cout << "Failed to create circle body.\n";
	}
	if (Body::CreateBox(Vector2f(600.f, 350.f), 1.0, 100, 100, 0.5, true, body2, nullptr)) {
		cout << "Box body created successfully.\n";
		world->AddBody(body2);
	}
	else
	{
		cout << "Failed to create box body.\n";
	}
	/*if (Body::CreateBox(Vector2f(500.f, 300.f), 2.0f, 100.0f, 50.0f, 0.3f, false, body2, nullptr))
	{
		cout << "Box body created successfully.\n";
	}
	else
	{
		cout << "Failed to create box body.\n";
	}*/

	for (int i = 0; i < 10; ++i) {
		Body* body;
		float x = rand() % 1000 + 100.f;
		float y = rand() % 500 + 50.f;
		if (Body::CreateBox(Vector2f(x, y), 1.0f, 50.f, 50.0f, 0.5f, false, body, nullptr))
		{
			cout << "Box body created successfully on (" << x << ", " << y << ")\n";
			world->AddBody(body);
		}
		else
		{
			cout << "Failed to create circle body.\n";
		}
		float cx = rand() % 1000 + 100.f;
		float cy = rand() % 500 + 50.f;
		if (Body::CreateCircle(Vector2f(cx, cy), 1.0f, 25.0f, 0.5f, false, body, nullptr))
		{
			cout << "Circle body created successfully on (" << cx << ", " << cy << ")\n";
			world->AddBody(body);
		}
		else
		{
			cout << "Failed to create circle body.\n";
		}
	}
	//simulation.AddBody(body2);
	simulation.setWorld(world);
	simulation.Run();

	return 0;
}