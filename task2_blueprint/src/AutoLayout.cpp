#include "AutoLayout.hpp"
#include <queue>

Graph AutoLayout::layout(const Graph& graph) {
	Graph result = graph;

	// Przypisujemy warstwy
	std::map<int, int> layers = assignLayers(graph);

	// Grupujemy nodow wed³ug warstw
	std::map<int, std::vector<int>> layerNodes;
	for (const auto& pair : layers) {
		layerNodes[pair.second].push_back(pair.first);
	}

	//Obliczanie wspolrzednych
	float layerHeight = 300.0f; // Odleg³oœæ miêdzy warstwami
	float nodeWidth = 100.0f; // Odleg³oœæ pionowa miêdzy nodami w tej samej warstwie

	for (const auto& pair : layerNodes) {
		int layer = pair.first;
		const std::vector<int>& nodeIds = pair.second;

		// Wypoœrodkowanie nodów w tej warstwie
		float totalHeight = (nodeIds.size() - 1) * nodeWidth;
		float startY = 150.0f - totalHeight / 2.0f; // centrowanie nodów w warstwie

		for (int i = 0; i < static_cast<int>(nodeIds.size()); i++) {
			int nodeId = nodeIds[i];

			// Aktualizacja wspó³rzêdnych nodu
			for (Node& node : result.nodes) {
				if (node.id == nodeId) {
					node.x = 100 + layer * static_cast<int>(layerHeight);
					node.y = startY + i * nodeWidth;
					break;
				}
			}
		}
	}
	return result;
}

std::vector<int> AutoLayout::findRoots(const Graph& graph) {
	
	std::vector<int> roots;
	std::map<int, bool> hasParent;

	// Inicjalizacja mapy hasParent
	for (const Node& node : graph.nodes) {
		hasParent[node.id] = false;
	}

	// Sprawdzanie edgy, aby znaleŸæ nodów bez rodzica
	for (const Edge& edge : graph.edges) {
		hasParent[edge.to] = true; // Nod docelowy ma rodzica
	}

	// Dodawanie nodów bez rodzica do listy roots
	for (const auto& pair : hasParent) {
		if (!pair.second) {
			roots.push_back(pair.first);
		}
	}
	return roots;
}

std::map<int, int>AutoLayout::assignLayers(const Graph& graph) {
	std::map<int, int> layers;

	//Inicjalizacja warstw dla wysztkich nodów na warstwe 0
	for (const Node& node : graph.nodes) {
		layers[node.id] = 0;
	}

	//BFS od rootów , kazdy node dziecka jest o 1 warstwe dalej niz jego rodzic
	std::vector<int> roots = findRoots(graph);
	std::queue<int> q;

	for (int rootId : roots) {
		q.push(rootId);
		layers[rootId] = 0; // Rooty s¹ na warstwie 0
	}

	while (!q.empty()) {
		int currentId = q.front();
		q.pop();

		// Znajdowanie dzieci aktualnego nodu
		for (const Edge& edge : graph.edges) {
			if (edge.from == currentId) {
				int newLayer = layers[currentId] + 1;

				//Aktualizacja warstwy dziecka, jeœli jest wiêksza ni¿ obecna
				if (newLayer > layers[edge.to]) {
					layers[edge.to] = newLayer;
					q.push(edge.to);
				}
			}
		}
	}
	return layers;
}