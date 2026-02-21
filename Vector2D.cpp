#include "Vector2D.hpp"

Vector2D::Vector2D(float x, float y) : x(x), y(y){

}


double cross2D(Vector2D v1, Vector2D v2) {
	return v1.x* v2.y - v2.x * v1.y;
}

double dot2D(const Vector2D& v1, const Vector2D& v2) {
		return v1.x * v2.x + v1.y * v2.y;
}