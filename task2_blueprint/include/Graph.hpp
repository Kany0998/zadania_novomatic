#pragma once
#include <string>
#include <vector>

struct Node {
	int id;
	std::string name;
	int x;
	int y;
};

struct Edge {
	int from;
	int to;
};

struct Graph {
	std::vector<Node> nodes;
	std::vector<Edge> edges;
};