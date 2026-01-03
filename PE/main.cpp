#include <iostream>
#include "Vector2f.h"
#include <chrono>
using namespace std;

int main() {
	float x1 = 0.001f;
	float y1 = 0.002f;
	float x2 = 0.003f;
	float y2 = 0.004f;

	Vector2f a(x1, y1);
	Vector2f b(x2, y2);

	auto start = chrono::high_resolution_clock::now();

	for (int i = 0; i < 1'000'000; ++i)
	{
		/*x1 += x2;
		y1 += y2;*/
		a += b;
	}
	auto end = chrono::high_resolution_clock::now();

	chrono::duration<double, std::milli> duration = end - start;
	std::cout << x1 << ' ' << y1 << '\n' << "Elapsed time: " << duration.count() << " ms\n";
	return 0;
}