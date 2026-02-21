#pragma once
#include <vector>
#include <iostream>
#include <string>
#include "Vector2D.hpp"
#include "Vector3D.hpp"
#include "Camera.hpp"
#include <fstream>
#include <sstream>
#include "color.hpp"

Vector3D rotate_x(Vector3D org, float angle);
Vector3D rotate_y(Vector3D org, float angle);
Vector3D world_to_camera(const Vector3D& pw, Camera& cam);
bool same_side(Vector2D p, Vector2D ref, Vector2D v1, Vector2D v2);

class Triangle {
	public:
		int v1, v2, v3;
		color col;
		Triangle(int ver1, int ver2, int ver3, color color) : v1(ver1), v2(ver2), v3(ver3), col(color) {}
};

struct edge_index {
	int start, end;
	bool operator==(const edge_index& other) const {
		return (start == other.start && end == other.end) || (start == other.end && end == other.start);
	}
};

struct edge3D {
	Vector3D start, end;
};

struct edge2D {
	Vector2D start, end;
};

class Vertex {
	public:
		Vector3D pos_local;
		Vector3D pos_global;
		std::vector<int> ajacency;
		Vertex(Vector3D local, Vector3D global);
};

class Mesh {
	private:
		Vector3D position;
		std::vector<edge3D> processed;
		void process(Camera& cam);
	public:
		std::vector<Vertex> vertices;
		std::vector<edge_index> edge_indecies;
		std::vector<edge2D> projection; 
		std::vector<Triangle> triangles;
		Mesh(const Vector3D &pos);
		Vector3D get_vertex_pos(int index) {
			return vertices[index].pos_global;
		}
		Mesh(const Vector3D &pos, const std::string& filename);
		void add_vertex_global(const Vector3D& vertex);
		void add_vertex_local(const Vector3D& vertex);
		void rotate_local(Vector3D rotation);
		void rotate_global(Vector3D rotation, Vector3D pivot);
		void project(Camera& cam);
		void add_triangle(int ver1, int ver2, int ver3);
		void add_edge(int st, int en);
		void triangulate();
		void update_local();
		void update_global();
};