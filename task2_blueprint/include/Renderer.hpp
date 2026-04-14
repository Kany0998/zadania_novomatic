#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Graph.hpp"

class Renderer {
public:
	Renderer(int width, int height, const std::string& title);
	~Renderer();

	// G³owna pêtla renderowania
	void run(const Graph& grapgh);

private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	TTF_Font* font;
	int width;
	int height;

	// Metoda do renderowania grafu
	void drawNode(const Node& node);
	void drawEdge(const Edge& edge, const Graph& graph);
	void drawArrow(int x1, int y1, int x2, int y2);

	// znajdz node po id
	const Node* findNodeById(int id, const Graph& graph);
};