#include "GraphLoader.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <nlohmann/json.hpp>


Graph GraphLoader::loadFromJson(const std::string& filepath) {
	std::ifstream file(filepath);
	if (!file.is_open()) {
		std::cerr << "Nie mozna otworzyc pliku: " << filepath << std::endl;
		return Graph{};
	}

	std::stringstream buffer;
	buffer << file.rdbuf();
	return loadFromJsonString(buffer.str());
}

Graph GraphLoader::loadFromJsonString(const std::string& jsonString) {
	Graph graph;

	try {
		nlohmann::json data = nlohmann::json::parse(jsonString);

		for (const auto& n : data["nodes"]) {
			Node node;
			node.id = n["id"];
			node.name = n["name"];
			// gdy nie ma x lub y, ustawiamy na 0
			node.x = n.value("x", 0.0f);
			node.y = n.value("y", 0.0f);
			graph.nodes.push_back(node);
		}

		for (const auto& e : data["edges"]) {
			Edge edge;
			edge.from = e["from"];
			edge.to = e["to"];
			graph.edges.push_back(edge);
		}
	}
	catch (const std::exception& ex) {
		std::cerr << "Blad podczas parsowania JSON: " << ex.what() << std::endl;
	}
	return graph;
}