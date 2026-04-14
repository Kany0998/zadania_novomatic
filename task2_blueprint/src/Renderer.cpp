#include "Renderer.hpp"
#include <iostream>
#include <cmath>

Renderer::Renderer(int width, int height, const std::string& title)
    : width(width), height(height), window(nullptr), renderer(nullptr), font(nullptr) {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return;
    }

    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init Error: " << TTF_GetError() << std::endl;
        return;
    }

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, NULL);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    font = TTF_OpenFont("../data/DejaVuSans.ttf", 13);
    if (!font) {
        std::cerr << "TTF_OpenFont Error: " << TTF_GetError() << std::endl;
    }
}

Renderer::~Renderer() {
    if (font) {
        TTF_CloseFont(font);
    }

    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }

    if (window) {
        SDL_DestroyWindow(window);
    }

    TTF_Quit();
    SDL_Quit();
}

void Renderer::run(const Graph& graph) {
    bool isRunning = true;
    SDL_Event event;

    while (isRunning) {
        //obs³uga eventów
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                isRunning = false;
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                isRunning = false;
            }
        }

        // t³o
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // krawêdzie najpierw
        for (const Edge& edge : graph.edges) {
            drawEdge(edge, graph);
        }

        // nody na wierzchu
        for (const Node& node : graph.nodes) {
            drawNode(node);
        }

        SDL_RenderPresent(renderer);
    }
}

const Node* Renderer::findNodeById(int id, const Graph& graph) {
    for (const Node& node : graph.nodes) {
        if (node.id == id) return &node;
    }
    return nullptr;
}

void Renderer::drawNode(const Node& node) {
    int width = 160;
    int height = 50;

    SDL_Rect rect = {
        static_cast<int>(node.x) - width / 2,
        static_cast<int>(node.y) - height / 2,
        width, height
    };

    // wype³nienie
    SDL_SetRenderDrawColor(renderer, 70, 130, 180, 255);
    SDL_RenderFillRect(renderer, &rect);

    // obramowanie
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &rect);

    // tekst
    if (font) {
        SDL_Color textColor = { 255, 255, 255, 255 };
        SDL_Surface* surface = TTF_RenderText_Blended(font, node.name.c_str(), textColor);
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                int tw = surface->w;
                int th = surface->h;
                SDL_Rect textRect = {
                    static_cast<int>(node.x) - tw / 2,
                    static_cast<int>(node.y) - th / 2,
                    tw, th
                };
                SDL_RenderCopy(renderer, texture, nullptr, &textRect);
                SDL_DestroyTexture(texture);
            }
            SDL_FreeSurface(surface);
        }
    }
}

void Renderer::drawEdge(const Edge& edge, const Graph& graph) {

    const Node* fromNode = findNodeById(edge.from, graph);
    const Node* toNode = findNodeById(edge.to, graph);

	// jeœli któryœ z nodów nie istnieje, pomiñ rysowanie tej krawêdzi
    if (!fromNode || !toNode) return;

    int nodeW = 160;

    // punkt startowy - prawa krawêdŸ fromNode
    int x1 = static_cast<int>(fromNode->x + nodeW / 2);
    int y1 = static_cast<int>(fromNode->y);

    // punkt koñcowy - lewa krawêdŸ toNode
    int x2 = static_cast<int>(toNode->x - nodeW / 2);
    int y2 = static_cast<int>(toNode->y);

    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    drawArrow(x1, y1, x2, y2);
}

void Renderer::drawArrow(int x1, int y1, int x2, int y2) {

	//g³ówna linia
    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

    float angle = atan2f(static_cast<float>(y2 - y1), static_cast<float>(x2 - x1));
    float arrowSize = 12.0f;

    int ax1 = x2 - static_cast<int>(arrowSize * cosf(angle - 0.4f));
    int ay1 = y2 - static_cast<int>(arrowSize * sinf(angle - 0.4f));
    int ax2 = x2 - static_cast<int>(arrowSize * cosf(angle + 0.4f));
    int ay2 = y2 - static_cast<int>(arrowSize * sinf(angle + 0.4f));

    // rysowanie fragmentów strza³ki
    SDL_RenderDrawLine(renderer, x2, y2, ax1, ay1);
    SDL_RenderDrawLine(renderer, x2, y2, ax2, ay2);
}