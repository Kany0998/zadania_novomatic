#include <iostream>
#include "GraphLoader.hpp"
#include "AutoLayout.hpp"
#include "Renderer.hpp"

int main(int argc, char* argv[]) {
    std::string filepath;

    if (argc >= 2) {
		filepath = argv[1];
    }
    else
    {
        filepath = "../data/graph.json";
    }

	//Wczytanie grafu z pliku JSON
	GraphLoader loader;
	Graph graph = loader.loadFromJson(filepath);

    if (graph.nodes.empty()) {
        std::cerr << "Nie wczytano zadnych nodow z pliku: " << filepath << std::endl;
		return 1;
    }

	std::cout << "Wczytano: " << graph.nodes.size() <<" Nodow oraz: " << graph.edges.size() << " Krawedzi" << std::endl;

    //obliczenia layoutu
	AutoLayout layout;
	Graph layoutGraph = layout.layout(graph);

    // Wyswietlenie wynikow wspolrzednych w konsoli
	std::cout << "Wspolrzedne nodow po layoutowaniu:" << std::endl;
    for (const Node& node : layoutGraph.nodes) {
		std::cout << "Node ID: " << node.id << ", Name: " << node.name << ", X: " << node.x << ", Y: " << node.y << std::endl;
    }


	// Wizualizacja grafu
    Renderer renderer(1200, 800, "Blueprint Auto Layout");
    renderer.run(layoutGraph);
}