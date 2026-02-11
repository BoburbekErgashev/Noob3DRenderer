#include "mesh.hpp"


static float deg2rad = 0.01745329251;
float near_plane = 3;

Vertex::Vertex(Vector3D local, Vector3D global) : pos_global(global), pos_local(local) {

}


Vector2D project_single_point(const Vector3D& p, Camera& cam) {
	float f = (float)cam.get_foc_len();
	float cx = cam.get_width() * 0.5f;
	float cy = cam.get_height() * 0.5f;
	float x2d = cx + (f * p.x) / p.z;
	float y2d = cy - (f * p.y) / p.z;

	return Vector2D(x2d, y2d);
}

Vector3D rotate_x(Vector3D org, float angle) {
	float c = cos(angle);
	float s = sin(angle);
	Vector3D rx(org.x, org.y * c + org.z * s, org.z * c - org.y * s);
	return rx;
}

Vector3D rotate_y(Vector3D org, float angle) {
	float c = cos(angle);
	float s = sin(angle);
	Vector3D ry(org.x * c - org.z * s, org.y, org.x * s + org.z * c);
	return ry;
}

Vector3D rotate_z(Vector3D org, float angle) {
	float c = cos(angle);
	float s = sin(angle);
	Vector3D rz(org.x * c + org.y * s, org.y * c - org.x * s, org.z);
	return rz;
}

Vector3D rotate_l(Vector3D org, Vector3D angle) {
	Vector3D rotated = org;
	rotated = rotate_x(rotated, angle.x * deg2rad);
	rotated = rotate_y(rotated, angle.y * deg2rad);
	rotated = rotate_z(rotated, angle.z * deg2rad);
	return rotated;
}

Vector3D world_to_camera(const Vector3D& pw,Camera& cam) {
	Vector3D p = pw - cam.get_pos();
	p = rotate_y(p, cam.get_yaw() * deg2rad);
	p = rotate_x(p, cam.get_pitch() * deg2rad);
	return p;
}


Vector3D rotate_g(Vector3D org, Vector3D angle, Vector3D pivot) {
	Vector3D rotated = org - pivot;
	rotated = rotate_x(rotated, angle.x * deg2rad);
	rotated = rotate_y(rotated, angle.y * deg2rad);
	rotated = rotate_z(rotated, angle.z * deg2rad);
	return rotated + pivot;
}


Mesh::Mesh(const Vector3D &pos) : position(pos){

}

void Mesh::add_vertex_global(const Vector3D &vertex) {
	vertices.push_back(Vertex(vertex - position, vertex));
}

void Mesh::add_vertex_local(const Vector3D& vertex) {
	vertices.push_back(Vertex(vertex, vertex + position));
}

void Mesh::project(Camera& cam) {
	projection.clear();
	this->process(cam);
	edge2D e_t;
	for (const auto& pr : processed) {
		e_t.start = project_single_point(pr.start, cam);
		e_t.end = project_single_point(pr.end, cam);
		projection.push_back(e_t);
	}
}

void Mesh::rotate_local(Vector3D rotation) {
	for (auto& v : vertices) {
		v.pos_local = rotate_l(v.pos_local, rotation);
	}
	this->update_global();
}

void Mesh::rotate_global(Vector3D rotation, Vector3D pivot) {
	position = rotate_g(position, rotation, pivot);
	for (auto& v : vertices) {
		v.pos_global = rotate_g(v.pos_global, rotation, pivot);
	}
	this->update_local();
}

void Mesh::add_triangle(int ver1, int ver2, int ver3) {
	triangle new_t;
	new_t.v1 = ver1;
	new_t.v2 = ver2;
	new_t.v3 = ver3;
	triangles.push_back(new_t);
}

void Mesh::add_edge(int st, int en) {
	bool unique = true;
	edge_index new_e;
	new_e.start = st;
	new_e.end = en;
	for (auto& ed : edge_indecies) {
		if (ed == new_e) {
			unique = false;
		}
	}
	if (unique) {
		vertices[st].ajacency.push_back(en);
		vertices[en].ajacency.push_back(st);
		edge_indecies.push_back(new_e);
	}
}

void Mesh::update_local() {
	for (auto& v : vertices) {
		v.pos_local = v.pos_global - position;
	}
}
void Mesh::update_global() {
	for (auto& v : vertices) {
		v.pos_global = v.pos_local + position;
	}
}

Vector3D clip(const Vector3D& from, const Vector3D& to, float zPlane) {
	if (to.z == zPlane) {
		return to;
	}
	float dz = to.z - from.z;
	float t = (zPlane - from.z) / dz;
	return Vector3D(from.x + t * (to.x - from.x), from.y + t * (to.y - from.y), zPlane);
}

void Mesh::process(Camera& cam) {
	processed.clear();
	edge3D t_e;

	for (const auto& ei : edge_indecies) {
		Vector3D a = world_to_camera(vertices[ei.start].pos_global, cam);
		Vector3D b = world_to_camera(vertices[ei.end].pos_global, cam);
		bool aIn = (a.z > near_plane);
		bool bIn = (b.z > near_plane);
		if (!aIn && !bIn) {
			continue;
		}
		if (aIn && !bIn) {
			b = clip(a, b, near_plane);
		}
		else if (!aIn && bIn) {
			a = clip(a, b, near_plane);
		}
		t_e.start = a;
		t_e.end = b;
		processed.push_back(t_e);
	}
}

Mesh::Mesh(const Vector3D& pos, const std::string& filename) : position(pos) {
	std::ifstream file(filename);
	std::vector<std::string> vertex_buffer_str;
	std::vector<int> vertex_buffer;
	std::string line, head, ver;
	while (std::getline(file, line)) {
		std::stringstream ss(line);
			ss >> head;
			float x, y, z;
			if (head == "v" && ss >> x >> y >> z){
				this->add_vertex_local(Vector3D(x, y, z) * 10);
			}
			else if (head == "f") {
			vertex_buffer.clear();
			vertex_buffer_str.clear();
				while (ss >> ver) {
					vertex_buffer_str.push_back(ver);
				}
				for (auto& info : vertex_buffer_str) {
					size_t idx = info.find("/");
					vertex_buffer.push_back(stoi(info.substr(0, idx)) - 1);
				}
				if (vertex_buffer.size() >= 2) {
					for (size_t i = 0; i < vertex_buffer.size(); i++) {
						int a = vertex_buffer[i];
						int b = vertex_buffer[(i + 1) % vertex_buffer.size()];
						this->add_edge(a, b);
					}
				}
			}
	}
	file.close();
}