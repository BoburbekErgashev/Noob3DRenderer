#pragma once
#include "color.hpp"
#include "pngwriter.hpp"
#include "Camera.hpp"
#include "Vector3D.hpp"
#include "mesh.hpp"	
#include "Lightsource.hpp"
#include <iostream>

void raytrace(Camera& cam, Mesh& mesh, World_Light& light_source);