#include "Raytracer.hpp"

static constexpr float epsilon = 1e-8f;

bool rayTriangleIntersect(Vector3D& ray, Vector3D& A, Vector3D& B, Vector3D& C, float& dist, Vector3D& N) {
    Vector3D E1 = B - A;
    Vector3D E2 = C - A;
    float D_N = dot(ray, N);
    if (fabs(D_N) < epsilon) {
        return false;
    }
    float A_N = dot(A, N);
    dist = A_N / D_N;
    if (dist < epsilon) {
        return false;
    }
    Vector3D IN_P = ray * dist;
    Vector3D u = E1.normalize();
    Vector3D w = cross(u, N);
    Vector2D IN_P_P(dot(u, IN_P - A), dot(w, IN_P - A));
    Vector2D A_P(dot(u, A - A), dot(w, A - A));
    Vector2D B_P(dot(u, B - A), dot(w, B - A));
    Vector2D C_P(dot(u, C - A), dot(w, C - A));
    return (same_side(IN_P_P, C_P, A_P, B_P) && same_side(IN_P_P, A_P, B_P, C_P) && same_side(IN_P_P, B_P, C_P, A_P));
}


void raytrace(Camera& cam, Mesh& mesh, World_Light& light_source) {
    int width = cam.get_width();
    int height = cam.get_height();
    std::string fn = "rasm.png";
    png_writer png(width, height);
    Vector3D light_pos = world_to_camera(light_source.pos, cam);
    std::vector<Vector3D> camera_space;
    std::vector<Vector3D> normals;
    for (const auto& ver : mesh.vertices) {
        camera_space.push_back(world_to_camera(ver.pos_global, cam));
    }
    for (auto& tri : mesh.triangles) {
        normals.push_back(Vector3D(cross(camera_space[tri.v2] - camera_space[tri.v1], camera_space[tri.v3] - camera_space[tri.v1])).normalize());
    }
    for (int i = 0; i < cam.rays.size(); i++) {
        float closest = INFINITY;
        float t;
        Triangle* closest_col = nullptr;
        Vector3D current_normal(0, 0 ,0);
        Vector3D intersection_point(0, 0, 0);
        for (int k = 0; k < mesh.triangles.size(); k++) {
            if (rayTriangleIntersect(cam.rays[i], camera_space[mesh.triangles[k].v1], camera_space[mesh.triangles[k].v2], camera_space[mesh.triangles[k].v3], t, normals[k])) {
                if (t < closest) {
                    closest = t;
                    closest_col = &mesh.triangles[k];
                    current_normal = normals[k];
                    intersection_point = cam.rays[i] * closest;
                }
            }
        }
        if (closest_col) {
            Vector3D ray_direction = (light_pos - intersection_point).normalize();
            float intensity = dot(current_normal, ray_direction);
            if (intensity < 0) {
                intensity = 0;
            }
            png.set_pixel(i % width, i / width, closest_col->col * intensity);
        }
        else {
            png.set_pixel(i % width, i / width, color(0, 0, 0));
        }
    }
    png.save(fn);
}
