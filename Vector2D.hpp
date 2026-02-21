#pragma once


class Vector2D {
public:
	float x, y;
	Vector2D() : x(0), y(0){}
	Vector2D(float x, float y);
	Vector2D operator+(const Vector2D& other) const {
		return Vector2D(x + other.x, y + other.y);
	}
	Vector2D operator-(const Vector2D& other) const {
		return Vector2D(x - other.x, y - other.y);
	}
	Vector2D operator*(const int num) const {
		return Vector2D(x * num, y * num);
	}
	Vector2D operator/(const int num) const {
		return Vector2D(x / num, y / num);
	}
};

double cross2D(Vector2D v1, Vector2D v2);
double dot2D(const Vector2D& v1, const Vector2D& v2);