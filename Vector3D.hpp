#pragma once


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
		Vector3D operator*(const int num) const {
			return Vector3D(x * num, y * num, z * num);
		}
};