#include "Camera.hpp"

static float deg2rad = 0.01745329251;

Camera::Camera(Vector3D pos, float fl, int width, int height) : position(pos), foc_len(fl), width(width), height(height){

}


void Camera::move_forward(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float pitch_r = this->pitch * deg2rad;
	float cy = cos(yaw_r);
	float cp = cos(pitch_r);
	float sy = sin(yaw_r);
	float sp = sin(pitch_r);
	position = position + (Vector3D(cp * sy, -sp, cp * cy) * velocity);
}


void Camera::move_backward(float velocity) {
	float yaw_r = this->yaw * deg2rad;
	float pitch_r = this->pitch * deg2rad;
	float cy = cos(yaw_r);
	float cp = cos(pitch_r);
	float sy = sin(yaw_r);
	float sp = sin(pitch_r);
	position = position + (Vector3D(cp * sy, -sp, cp * cy) * -velocity);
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
	position = position + (Vector3D(cy, 0, -sy) * velocity);
}


void Camera::move_up(float velocity) {
	position = position + (Vector3D(0, velocity, 0));
}


void Camera::move_down(float velocity) {
	position = position + (Vector3D(0, -velocity, 0));
}