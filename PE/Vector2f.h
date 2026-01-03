#pragma once
#include <functional>
#include <ostream>
struct Vector2f
{
private:
	

public:
	float x;
	float y;
	
	Vector2f();
	Vector2f(float x, float y);

	~Vector2f();

	static const Vector2f Zero;

	Vector2f& operator+=(const Vector2f& b);

	Vector2f& operator-=(const Vector2f& b);
	
	bool operator==(const Vector2f& other) const;

	friend Vector2f operator+(const Vector2f& a, const Vector2f& b);

	friend Vector2f operator-(const Vector2f& a, const Vector2f& b);

	friend Vector2f operator-(const Vector2f& a);

	friend Vector2f operator*(const Vector2f& a, const float p);

	friend Vector2f operator/(const Vector2f& a, const float p);

	int getHash() const;
	
	std::ostream& operator<<(std::ostream& os) const;
};

