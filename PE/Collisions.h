#pragma once
#include "Body.h"
class Collisions
{
public:
	static bool CircleVsCircle(const Body& a, const Body& b, Vector2f& normal, float& depth);
	static bool BoxVsBox(const Body& a, const Body& b) {}
	static bool CircleVsBox(const Body& circle, const Body& box) {}
};

