#pragma once
#include <vector>
#include <iostream>
#include <string>
#include "Vector2D.hpp"
#include "Vector3D.hpp"
#include "Camera.hpp"
#include <fstream>
#include <sstream>

struct triangle {
	int v1, v2, v3;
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
		std::vector<Vertex> vertices;
		void process(Camera& cam);
	public:
		std::vector<edge_index> edge_indecies;
		std::vector<edge2D> projection; 
		std::vector<triangle> triangles;
		Mesh(const Vector3D &pos);
		Mesh(const Vector3D &pos, const std::string& filename);
		void add_vertex_global(const Vector3D& vertex);
		void add_vertex_local(const Vector3D& vertex);
		void rotate_local(Vector3D rotation);
		void rotate_global(Vector3D rotation, Vector3D pivot);
		void project(Camera& cam);
		void add_triangle(int ver1, int ver2, int ver3);
		void add_edge(int st, int en);
		void update_local();
		void update_global();
};