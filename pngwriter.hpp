#pragma once
#include <cstdint>
#include <string>
#include <fstream>
#include <array>
#include <vector>
#include <zlib.h>
#include "color.hpp"


class png_writer {
	private:
		uint32_t width, height;
		std::vector<color> buffer;
	public:
		png_writer(uint32_t p_width, uint32_t p_height);
		void save(std::string& filename);
		void set_pixel(int x, int y, color col);
};