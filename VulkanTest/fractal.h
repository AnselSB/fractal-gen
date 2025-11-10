#pragma once
#include "Vertex.h"
#include <vector>

void genSerpinsky(std::vector<Vertex>& vertices, Vertex A, Vertex B, Vertex C, int depth);

void genPythagTree(std::vector<Vertex>& vertices, Vertex A, Vertex B, Vertex C, Vertex D, int depth);


int getSerpinskySize(int depth);

