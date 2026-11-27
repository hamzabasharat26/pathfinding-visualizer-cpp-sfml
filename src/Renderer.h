// Renderer.h
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "CityData.h"
#include "AppState.h"

class Renderer {
public:
    explicit Renderer(sf::RenderWindow& window, sf::Font& font);

    // Draw full canvas: background, edges, nodes
    void drawAll(const std::vector<CityNode>& nodes,
                 const std::vector<CityEdge>& edges,
                 const std::vector<int>&       path,
                 int sourceId, int destId);

    // Draw right-side sidebar panel with stats, controls, comparison table
    void drawSidebar(int sourceId, int destId,
                     const PathResult& result,
                     AlgoType currentAlgo,
                     const PathResult& dijkstraResult,
                     const PathResult& astarResult,
                     const PathResult& bfsResult,
                     int animStep, int totalSteps,
                     bool isAnimating);

    // Returns node ID if click within NODE_RADIUS+4 of node center, else -1
    int hitTestNode(const std::vector<CityNode>& nodes, sf::Vector2f mousePos);

    static constexpr float NODE_RADIUS  = 18.f;
    static constexpr float CANVAS_WIDTH = 900.f;
    static constexpr int   SIDEBAR_X    = 910;

private:
    sf::RenderWindow& win_;
    sf::Font&         font_;

    // Dark professional color palette
    static const sf::Color COL_DEFAULT;
    static const sf::Color COL_SOURCE;
    static const sf::Color COL_DEST;
    static const sf::Color COL_IN_QUEUE;
    static const sf::Color COL_VISITED;
    static const sf::Color COL_ON_PATH;
    static const sf::Color COL_EDGE_DEFAULT;
    static const sf::Color COL_EDGE_PATH;
    static const sf::Color COL_EDGE_TRAFFIC;
    static const sf::Color COL_BG;
    static const sf::Color COL_SIDEBAR_BG;

    void drawEdge(const CityNode& from, const CityNode& to,
                  const CityEdge& edge, bool onPath);

    // BUG FIX: isSrc/isDst checked BEFORE NodeState::OnPath
    void drawNode(const CityNode& node, bool isSource, bool isDest);

    void drawLabel(const std::string& text, float x, float y,
                   unsigned size, sf::Color color);

    // Helper: draw a titled dark panel rectangle
    void drawPanel(const std::string& title, float x, float y, float w, float h);
};
