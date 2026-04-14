#pragma once
#include <vector>
#include <map>
#include "Graph.hpp"

class AutoLayout {
public:
	
	// przyjmuje graf i zwrac go z wyliczonymi wspó³rzêdnymi 
	Graph layout(const Graph& graph);

private:
	//przypisujemy kazdemu nodow warstwe
	std::map<int, int> assignLayers(const Graph& graph);

	//znajdz node bez rodzica
	std::vector<int> findRoots(const Graph& graph);
};