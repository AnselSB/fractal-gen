#include "fractal.h"


void genSerpinsky(std::vector<Vertex>& vertices, Vertex A, Vertex B, Vertex C, int depth) {
	// first check to see if depth is 0 or less
	if (depth < 1) {
		vertices.push_back(A);
		vertices.push_back(B);
		vertices.push_back(C);

		return;
	}
	// halfway point between A and C
	Vertex D;
	D.pos = 0.5f * A.pos + 0.5f * C.pos;
	D.col = 0.5f * A.col + 0.5f * C.col;

	// halfway point between A and B
	Vertex E;
	E.pos = 0.5f * A.pos + 0.5f * B.pos;
	E.col = 0.5f * A.col + 0.5f * B.col;

	// halfway point between B and C
	Vertex F;
	F.pos = 0.5f * C.pos + 0.5f * B.pos;
	F.col = 0.5f * C.col + 0.5f * B.col;


	// call function again on new triangles that were formed
	genSerpinsky(vertices, A, E, D, depth - 1);
	genSerpinsky(vertices, E, B, F, depth - 1);
	genSerpinsky(vertices, C, D, F, depth - 1);

}

void genPythagTree(std::vector<Vertex>& vertices, Vertex A, Vertex B, Vertex C, Vertex D, int depth) {


}

int getSerpinskySize(int depth) {
	int size = 1;
	for (int i = 0; i < depth + 1; i++) {
		size = size * 3;
	}
	return size;
}


