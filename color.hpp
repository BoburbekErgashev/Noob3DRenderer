#pragma once
#include <cstdint>

class color {
	public:
		uint8_t r, g, b;
		color() : r(0), g(0), b(0) {}
		color(uint8_t rc, uint8_t gc, uint8_t bc) : r(rc), g(gc), b(bc) {}
		color operator*(const float num) const {
			return color(r * num, g * num, b * num);
		}
};