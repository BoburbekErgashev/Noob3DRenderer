#pragma once
#include <cmath>
#include "Vector2D.hpp"

class Vector3D {
	public:
		float x, y, z;
		Vector3D() : x(0), y(0), z(0) {}
		Vector3D(float x, float y, float z);
		Vector3D operator+(const Vector3D& other) const {
			return Vector3D(x + other.x, y + other.y, z + other.z);
		}
		Vector3D operator-(const Vector3D& other) const {
			return Vector3D(x - other.x, y - other.y, z - other.z);
		}
		Vector3D operator*(const float num) const {
			return Vector3D(x * num, y * num, z * num);
		}
		Vector3D operator/(const float num) const {
			return Vector3D(x / num, y / num, z / num);
		}
		Vector3D normalize();
		double magnitude();
};

Vector3D cross(const Vector3D& v1,const Vector3D& v2);
Vector3D cross(const Vector2D& v2d1,const Vector2D& v2d2);

double dot(const Vector3D& v1, const Vector3D& v2);