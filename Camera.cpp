#include "Camera.hpp"

static float deg2rad = 0.01745329251;

Camera::Camera(Vector3D pos, float fl, int width, int height) : position(pos), foc_len(fl), width(width), height(height) {
	rays.clear();
	half_fov_x = atan((width * 0.5f) / foc_len);
	half_fov_y = atan((height * 0.5f) / foc_len);
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			float x_screen = 2.0f * (x + 0.5f) / float(width) - 1.0f;
			float y_screen = 1.0f - 2.0f * (y + 0.5f) / float(height);
			float rx = x_screen * tan(half_fov_x);
			float ry = y_screen * tan(half_fov_y);
			rays.push_back(Vector3D(rx, ry, 1).normalize());
		}
	}
}


void Camera::move_forward(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float pitch_r = this->pitch * deg2rad;
	float cy = cos(yaw_r);
	float cp = cos(pitch_r);
	float sy = sin(yaw_r);
	float sp = sin(pitch_r);
	position = position + (Vector3D(sy * cp, -sp, cp * cy) * velocity);

}


void Camera::move_backward(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float pitch_r = this->pitch * deg2rad;
	float cy = cos(yaw_r);
	float cp = cos(pitch_r);
	float sy = sin(yaw_r);
	float sp = sin(pitch_r);
	position = position + (Vector3D(sy * cp, -sp, cp * cy) * -velocity);
}


void Camera::move_left(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float cy = cos(yaw_r);
	float sy = sin(yaw_r);
	position = position + (Vector3D(-cy, 0, sy) * velocity);
}


void Camera::move_right(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float cy = cos(yaw_r);
	float sy = sin(yaw_r);
	position = position + (Vector3D(-cy, 0, sy) * -velocity);
}


void Camera::move_up(float velocity) {
	position = position + (Vector3D(0, velocity, 0));
}


void Camera::move_down(float velocity) {
	position = position + (Vector3D(0, -velocity, 0));
}