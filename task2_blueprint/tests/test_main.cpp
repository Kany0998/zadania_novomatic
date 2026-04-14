#include <gtest/gtest.h>
#include "GraphLoader.hpp"
#include "AutoLayout.hpp"

class AutoLayoutTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Graf testowy z pocz¹tkowymi wspó³rzêdnymi wszystkich nodów ustawionymi na (0, 0)
        graph.nodes = {
            {1, "Event BeginPlay", 0, 0},
            {2, "Branch", 0, 0},
            {3, "Play Sound (True)", 0, 0},
            {4, "Spawn Actor (False)", 0, 0}
        };
        graph.edges = {
            {1, 2},
            {2, 3},
            {2, 4}
        };
    }

    Graph graph;
    AutoLayout layout;
};

// Sprawdza, czy po obliczeniu layoutu Nody nie nak³adaj¹ siê na siebie
TEST_F(AutoLayoutTest, NodesHaveDifferentPositions) {
    Graph result = layout.layout(graph);

    for (int i = 0; i < static_cast<int>(result.nodes.size()); i++) {
        for (int j = i + 1; j < static_cast<int>(result.nodes.size()); j++) {
            bool different = result.nodes[i].x != result.nodes[j].x || result.nodes[i].y != result.nodes[j].y;
            EXPECT_TRUE(different) << "Nody " << i << " i " << j << " maja te same wspolrzedne!";
        }
    }
}

// Sprawdza, czy uk³ad nie modyfikuje po³¹czeñ miêdzy nodami
TEST_F(AutoLayoutTest, EdgesPreservedAfterLayout) {
    Graph result = layout.layout(graph);

    // Liczba edgy musi byc taka sama
    EXPECT_EQ(result.edges.size(), graph.edges.size());

    // Kazdy edge musi miec te same from i to
    for (int i = 0; i < static_cast<int>(result.edges.size()); i++) {
        EXPECT_EQ(result.edges[i].from, graph.edges[i].from);
        EXPECT_EQ(result.edges[i].to, graph.edges[i].to);
    }
}

// Sprawdza, czy layout zachowuje to¿samoœæ nodow
TEST_F(AutoLayoutTest, NodesPreservedAfterLayout) {
    Graph result = layout.layout(graph);

    // Liczba nodow musi byc taka sama
    EXPECT_EQ(result.nodes.size(), graph.nodes.size());

    // Ka¿dy node powinien zachowaæ to samo id i nazwê
    for (int i = 0; i < static_cast<int>(result.nodes.size()); i++) {
        EXPECT_EQ(result.nodes[i].id, graph.nodes[i].id);
        EXPECT_EQ(result.nodes[i].name, graph.nodes[i].name);
    }
}

// Sprawdza, czy node pocz¹tkowy znajduje siê w pierwszej warstwie
TEST_F(AutoLayoutTest, RootHasSmallestX) {
    Graph result = layout.layout(graph);

    // Event BeginPlay jest rootem - powinien miec najmniejsze x
    float rootX = result.nodes[0].x;
    for (const Node& node : result.nodes) {
        EXPECT_GE(node.x, rootX) << "Node " << node.name << " ma mniejsze x niz root!";
    }
}

// Sprawdza, czy nody w tej samej warstwie maj¹ ró¿ne pozycje pionowe
TEST_F(AutoLayoutTest, SameLayerNodesDifferentY) {
    Graph result = layout.layout(graph);

    // Play Sound i Spawn Actor powinny znaleŸæ siê w tej samej warstwie
    const Node* playSound = nullptr;
    const Node* spawnActor = nullptr;

    for (const Node& node : result.nodes) {
        if (node.name == "Play Sound (True)") playSound = &node;
        if (node.name == "Spawn Actor (False)") spawnActor = &node;
    }

    ASSERT_NE(playSound, nullptr);
    ASSERT_NE(spawnActor, nullptr);
    EXPECT_EQ(playSound->x, spawnActor->x);  // ta sama warstwa = to samo x
    EXPECT_NE(playSound->y, spawnActor->y);  // rozne y zeby sie nie nakladaly
}

// Sprawdza, czy GraphLoader poprawnie odczytuje graf z tekstu JSON
TEST(GraphLoaderTest, LoadFromString) {
    GraphLoader loader;
    std::string json = R"({
        "nodes": [
            {"id": 1, "name": "Start", "x": 0, "y": 0},
            {"id": 2, "name": "End", "x": 0, "y": 0}
        ],
        "edges": [
            {"from": 1, "to": 2}
        ]
    })";

    Graph graph = loader.loadFromJsonString(json);

    // Sprawdzamy liczbe nodow i edgy
    EXPECT_EQ(graph.nodes.size(), 2);
    EXPECT_EQ(graph.edges.size(), 1);

    // Sprawdzamy dane nodow
    EXPECT_EQ(graph.nodes[0].id, 1);
    EXPECT_EQ(graph.nodes[1].name, "End");

    // Sprawdzamy dane edgy
    EXPECT_EQ(graph.edges[0].from, 1);
    EXPECT_EQ(graph.edges[0].to, 2);
}