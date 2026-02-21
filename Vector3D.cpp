#include "Vector3D.hpp"

Vector3D::Vector3D(float x, float y, float z) :x(x), y(y), z(z) {
}


Vector3D cross(const Vector3D& v1, const Vector3D& v2) {
	return Vector3D(v1.y * v2.z - v1.z * v2.y, v2.x * v1.z - v1.x * v2.z, v1.x * v2.y - v2.x * v1.y);
}


Vector3D cross(const Vector2D& v2d1, const Vector2D& v2d2) {
	Vector3D v1(v2d1.x, v2d1.y, 0);
	Vector3D v2(v2d2.x, v2d2.y, 0);
	return Vector3D(v1.y * v2.z - v1.z * v2.y, v2.x * v1.z - v1.x * v2.z, v1.x * v2.y - v2.x * v1.y);
}


double dot(const Vector3D& v1, const Vector3D& v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}


double Vector3D::magnitude() {
	return(sqrt(x * x + y * y + z * z));
}


Vector3D Vector3D::normalize() {
	return Vector3D(x, y, z) / this->magnitude();
}