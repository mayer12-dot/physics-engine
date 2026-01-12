#pragma once
#include "Vector2f.h"
#include <vector>
#include "Math.h"

class Body; // Forward declaration

using namespace std;
class World
{
public:
	static const float MinBodySize;
	static const float MaxBodySize;

	static const float MinDensity;
	static const float MaxDensity;

private:
	Vector2f gravity;
	vector<Body*> bodies;
};

