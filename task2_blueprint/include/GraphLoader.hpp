#pragma once
#include <string>
#include "Graph.hpp"

class GraphLoader {
public:
	// Wczytuje graf z JSON
	Graph loadFromJson(const std::string& filepath);

	// Wczytuje graf z stringa JSON
	Graph loadFromJsonString(const std::string& jsonString);
};