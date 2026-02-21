#include "mesh.hpp"


static float deg2rad = 0.01745329251;
float near_plane = 3;
const double epsilon = 1e-6;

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
	Vector3D rx(org.x, org.y * c - org.z * s, org.y * s + org.z * c);
	return rx;
}

Vector3D rotate_y(Vector3D org, float angle) {
	float c = cos(angle);
	float s = sin(angle);
	Vector3D ry(org.x * c + org.z * s, org.y, org.z * c - org.x * s);
	return ry;
}

Vector3D rotate_z(Vector3D org, float angle) {
	float c = cos(angle);
	float s = sin(angle);
	Vector3D rz(org.x * c - org.y * s, org.x * s + org.y * c, org.z);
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
	p = rotate_y(p, -cam.get_yaw() * deg2rad);
	p = rotate_x(p, -cam.get_pitch() * deg2rad);
	return p;
}


Vector3D rotate_g(Vector3D org, Vector3D angle, Vector3D pivot) {
	Vector3D rotated = org - pivot;
	rotated = rotate_x(rotated, angle.x * deg2rad);
	rotated = rotate_y(rotated, angle.y * deg2rad);
	rotated = rotate_z(rotated, angle.z * deg2rad);
	return rotated + pivot;
}

double signed_area(const std::vector<Vector2D>& polygon) {
	double area_x = 0;
	double area_y = 0;
	int n = polygon.size();
	for (int i = 0; i < n; i++) {
		area_x += polygon[i].x * polygon[(i + 1) % n].y;
		area_y += polygon[i].y * polygon[(i + 1) % n].x;
	}
	return area_x - area_y;
}

bool same_side(Vector2D p, Vector2D ref, Vector2D v1, Vector2D v2) {
	Vector2D edge = v2 - v1;
	Vector3D cp1 = cross(p - v1, edge);
	Vector3D cp2 = cross(ref - v1, edge);
	return (dot(cp1, cp2) >= 0);
}

bool is_empty(int current_i, int next_i, int previous_i, std::vector<Vector2D>& coordinates) {
	Vector2D A = coordinates[current_i];
	Vector2D B = coordinates[next_i];
	Vector2D C = coordinates[previous_i];
	for (int j = 0; j < coordinates.size(); j++) {
		if (j == current_i || j == next_i || j == previous_i) {
			continue;
		}
		else {
			Vector2D P = coordinates[j];
			if (same_side(P, C, A, B) && same_side(P, A, B, C) && same_side(P, B, C, A)) {
				return false;
			}
		}
	}
	return true;
}

bool is_convex(Vector2D& prev, Vector2D& curr, Vector2D& next) {
	Vector2D e1 = curr - prev;
	Vector2D e2 = next - curr;
	return (cross2D(e1, e2) < 0);
}

std::vector<Vector2D> cast22D(std::vector<Vector3D>& coordinates) {
	std::vector<Vector2D> c2d;
	Vector3D v1 = coordinates[0] - coordinates[1];
	Vector3D v2 = coordinates[2] - coordinates[1];
	Vector3D cr = cross(v1, v2).normalize();
	Vector3D u = v1.normalize();
	Vector3D w = cross(cr, u);
	for(const auto& c3d : coordinates){
		Vector3D t = c3d - coordinates[0];
		c2d.emplace_back(dot(u, t), dot(w, t));
	}
	return c2d;
}


void triangulation(Mesh& mesh, std::vector<int> indicies, std::vector<Vector3D>& coordinates) {
	std::vector<Vector2D> coordinates2d = cast22D(coordinates);
	if (signed_area(coordinates2d) > 0) {
		std::reverse(coordinates2d.begin(), coordinates2d.end());
		std::reverse(indicies.begin(), indicies.end());
	}
	if (coordinates2d.size() == 3) {
		mesh.add_triangle(indicies[0], indicies[1], indicies[2]);
	}
	else
	{
		while (coordinates2d.size() > 3) {
			for (int i = 0; i < indicies.size(); i++) {
				int next = (i +1) % indicies.size();
				int previous;
				if (i - 1 < 0) {
					previous = indicies.size() - 1;
				}
				else {
					previous = i - 1;
				}
				if (is_convex(coordinates2d[previous], coordinates2d[i], coordinates2d[next]) && is_empty(i, next, previous, coordinates2d)) {
					mesh.add_triangle(indicies[previous], indicies[i], indicies[next]);
					indicies.erase(indicies.begin() + i);
					coordinates2d.erase(coordinates2d.begin() + i);
					break;
				}
			}
		}
		mesh.add_triangle(indicies[0], indicies[1], indicies[2]);
	}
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
	triangles.push_back(Triangle(ver1, ver2, ver3, color(20, 200, 20)));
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
				int v_b_size = vertex_buffer.size();
				if (v_b_size >= 2) {
					for (size_t i = 0; i < v_b_size; i++) {
						int a = vertex_buffer[i];
						int b = vertex_buffer[(i + 1) % vertex_buffer.size()];
						this->add_edge(a, b);
					}
				}
				std::vector<Vector3D> coordinates;
				for (int i : vertex_buffer) {
					coordinates.push_back(vertices[i].pos_global);
				}
				triangulation(*this, vertex_buffer, coordinates);
			}
	}
	file.close();
}

void Mesh::triangulate() {
	edge_indecies.clear();
	edge_index new_e;
	for (const auto& t : triangles) {
		this->add_edge(t.v1, t.v2);
		this->add_edge(t.v2, t.v3);
		this->add_edge(t.v3, t.v1);
	}
}