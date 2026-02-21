#pragma once
#include "Vector3D.hpp"
#include <vector>
#include <cmath>

class Camera {
	private:
		Vector3D position;
		float foc_len, yaw = 0, pitch = 0;
		int width, height;
	public:
		float half_fov_x, half_fov_y;
		std::vector<Vector3D> rays;
		Camera(Vector3D pos, float fl, int width, int height);
		Vector3D get_pos() {
			return position;
		}
		void set_pos(Vector3D pos){
			position = pos;
		}
		void set_pitch(float pitch) {
			this->pitch = pitch;
		}
		void set_yaw(float yaw) {
			this->yaw = yaw;
		}
		float get_yaw() {
			return yaw;
		}
		float get_pitch() {
			return pitch;
		}
		float get_foc_len() {
			return foc_len;
		}
		int get_width() {
			return width;
		}
		int get_height() {
			return height;
		}
		void move_forward(float velocity);
		void move_backward(float velocity);
		void move_left(float velocity);
		void move_right(float velocity);
		void move_up(float velocity);
		void move_down(float velocity);
		void calculate_rays();
};