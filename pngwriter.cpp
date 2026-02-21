#include "pngwriter.hpp"

uint8_t signature[8] = {137, 80, 78, 71, 13, 10, 26, 10};
uint8_t ihdr[4] = {73, 72, 68, 82};
uint8_t idat[4] = {73, 68, 65, 84};
uint8_t ihdr_length[4] = {0, 0, 0, 13};
uint8_t iend[12] = {0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130};

png_writer::png_writer(uint32_t p_width, uint32_t p_height) : width(p_width), height(p_height), buffer(p_width * p_height){}


uint32_t png_crc(const uint8_t type[4], const uint8_t* data, size_t len) {
	uLong crc = crc32(0L, Z_NULL, 0);
	crc = crc32(crc, type, 4);
	if (len > 0){
		crc = crc32(crc, data, (uInt)len);
	}
	return (uint32_t)crc;
}

std::array<uint8_t, 4> u32_to_be(uint32_t v) {
	return {
		static_cast<uint8_t>((v >> 24) & 0xFF),
		static_cast<uint8_t>((v >> 16) & 0xFF),
		static_cast<uint8_t>((v >> 8) & 0xFF),
		static_cast<uint8_t>(v & 0xFF)
	};
}


void write_ihdr(std::ofstream& file, uint32_t width, uint32_t height) {
	std::array<uint8_t, 4> width_a= u32_to_be(width);
	std::array<uint8_t, 4> height_a= u32_to_be(height);
	uint8_t data[13] = {width_a[0], width_a[1], width_a[2], width_a[3], height_a[0], height_a[1], height_a[2], height_a[3], 8, 2, 0, 0, 0};
	file.write(reinterpret_cast<const char*>(ihdr_length), 4);
	file.write(reinterpret_cast<const char*>(ihdr), 4);
	file.write(reinterpret_cast<const char*>(data), 13);
	uint32_t crc = png_crc(ihdr, data, 13);
	std::array<uint8_t,4> crc_be = u32_to_be(crc);
	file.write(reinterpret_cast<char*>(crc_be.data()), 4);
}

void write_idat(std::ofstream& file, uint32_t width, uint32_t height, const std::vector<color>& col_dat) {
	std::vector<uint8_t> raw;
	raw.reserve((size_t)height * (1 + (size_t)width * 3));
	for (uint32_t x = 0; x < height; x++) {
		raw.push_back(0);
		for (uint32_t y = x * width; y < x * width + width; y++) {
			raw.push_back(col_dat[y].r);
			raw.push_back(col_dat[y].g);
			raw.push_back(col_dat[y].b);
		}
	}
	uLongf comp_cap = compressBound((uLong)raw.size());
	std::vector<uint8_t> comp(comp_cap);
	int rc = compress2(comp.data(), &comp_cap,raw.data(), (uLong)raw.size(), Z_BEST_SPEED);
	comp.resize((size_t)comp_cap);
	std::array<uint8_t, 4> len_be = u32_to_be((uint32_t)comp.size());
	file.write(reinterpret_cast<const char*>(len_be.data()), 4);
	file.write(reinterpret_cast<const char*>(idat), 4);
	file.write(reinterpret_cast<const char*>(comp.data()), comp.size());
	uint32_t crc = png_crc(idat, comp.data(), comp.size());
	std::array<uint8_t, 4> crc_be = u32_to_be(crc);
	file.write(reinterpret_cast<const char*>(crc_be.data()), 4);

}


void png_writer::save(std::string& filename){
	std::ofstream file(filename, std::ios::binary);
	file.write(reinterpret_cast<const char*>(signature), 8);
	write_ihdr(file, this->width, this->height);
	write_idat(file, this->width, this->height, this->buffer);
	file.write(reinterpret_cast<const char*>(iend), 12);
	file.close();
}

void png_writer::set_pixel(int x, int y, color col) {
	buffer[y * width + x] = col;
}