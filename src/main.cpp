#include <SFML/Graphics.hpp>
#include <set>          // BUG FIX: required for std::set<int> in traffic sim
#include <iostream>
#include <random>
#include <ctime>
#include "Graph.h"
#include "Algorithms.h"
#include "Renderer.h"
#include "CityData.h"
#include "AppState.h"

int main() {
    // ── Window ────────────────────────────────────────────────────────────
    const unsigned WIN_W = 1200;
    const unsigned WIN_H = 620;
    
    // Open in Fullscreen mode using native desktop resolution
    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(
        desktopMode,
        "City Traffic Navigation System — NUTECH DSA CEP",
        sf::Style::Fullscreen);
    window.setFramerateLimit(60);

    // Set a virtual view of 1200x620 so everything scales automatically to fullscreen
    sf::View view(sf::FloatRect(0.f, 0.f, static_cast<float>(WIN_W), static_cast<float>(WIN_H)));
    window.setView(view);

    sf::Font font;
    if (!font.loadFromFile("assets/font.ttf")) {
        std::cerr << "ERROR: assets/font.ttf not found.\n"
                  << "Copy any .ttf font file into the assets/ folder and retry.\n";
        return 1;
    }

    // ── City data ─────────────────────────────────────────────────────────
    std::vector<CityNode> nodes = buildNodes();
    std::vector<CityEdge> edges = buildEdges();
    const int N = static_cast<int>(nodes.size());

    Graph graph(N);
    graph.build(edges);

    // ── State ─────────────────────────────────────────────────────────────
    Renderer renderer(window, font);
    AlgoType currentAlgo = AlgoType::Dijkstra;
    int sourceId = -1, destId = -1;

    PathResult lastResult, dijkstraResult, astarResult, bfsResult;
    std::vector<int> currentPath;

    bool  isAnimating     = false;
    int   animStep        = 0;
    float animIntervalMs  = 280.f;
    sf::Clock animClock;

    std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));

    // Run all 3 algorithms, populate comparison table, set currentPath
    auto runAllAlgorithms = [&]() {
        if (sourceId < 0 || destId < 0) return;

        dijkstraResult = Algorithms::dijkstra(graph, sourceId, destId, N);
        astarResult    = Algorithms::aStar(graph, sourceId, destId, nodes);
        bfsResult      = Algorithms::bfs(graph, sourceId, destId, N);

        switch (currentAlgo) {
            case AlgoType::Dijkstra: lastResult = dijkstraResult; break;
            case AlgoType::AStar:    lastResult = astarResult;    break;
            case AlgoType::BFS:      lastResult = bfsResult;      break;
        }

        currentPath = lastResult.path;

        // Reset visual states
        for (auto& n : nodes) n.state = NodeState::Default;
        for (auto& e : edges)
            if (e.state != EdgeState::HighTraffic) e.state = EdgeState::Default;

        // Mark path nodes (source/dest keep their color via drawNode priority fix)
        for (int id : currentPath) nodes[id].state = NodeState::OnPath;

        isAnimating = false;
        animStep    = 0;
    };

    // Apply one animation step to node visual states
    auto applyStep = [&](int idx) {
        if (idx >= static_cast<int>(lastResult.steps.size())) return;
        const AlgoStep& s = lastResult.steps[idx];
        // Never override source/destination colors during animation
        bool isSrcOrDst = (s.nodeId == sourceId || s.nodeId == destId);
        if (isSrcOrDst) return;
        if (s.type == AlgoStep::Type::Settle)
            nodes[s.nodeId].state = NodeState::Visited;
        else if (s.type == AlgoStep::Type::Relax)
            nodes[s.nodeId].state = NodeState::InQueue;
    };

    // ── Event loop ────────────────────────────────────────────────────────
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            // Click on canvas → select source then destination
            if (event.type == sf::Event::MouseButtonReleased &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                // Map mouse coordinates from physical pixels to virtual view coordinates
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                if (mouse.x < Renderer::CANVAS_WIDTH) {
                    int hit = renderer.hitTestNode(nodes, mouse);
                    if (hit >= 0) {
                        if (sourceId < 0 || destId >= 0) {
                            // Start fresh selection
                            sourceId = hit; destId = -1;
                            currentPath.clear();
                            lastResult = PathResult{};
                            dijkstraResult = astarResult = bfsResult = PathResult{};
                            for (auto& n : nodes) n.state = NodeState::Default;
                        } else if (hit != sourceId) {
                            destId = hit;
                        }
                    }
                }
            }

            if (event.type == sf::Event::KeyReleased) {
                switch (event.key.code) {
                    case sf::Keyboard::D: currentAlgo = AlgoType::Dijkstra; break;
                    case sf::Keyboard::A: currentAlgo = AlgoType::AStar;    break;
                    case sf::Keyboard::B: currentAlgo = AlgoType::BFS;      break;
                    case sf::Keyboard::Space: runAllAlgorithms(); break;

                    case sf::Keyboard::R:
                        sourceId = destId = -1;
                        currentPath.clear();
                        lastResult = dijkstraResult = astarResult = bfsResult = PathResult{};
                        for (auto& n : nodes) n.state = NodeState::Default;
                        for (auto& e : edges) {
                            e.currentWeight = e.baseWeight;
                            e.state = EdgeState::Default;
                        }
                        graph.build(edges);
                        isAnimating = false; animStep = 0;
                        break;

                    case sf::Keyboard::V:
                        if (!lastResult.steps.empty()) {
                            if (!isAnimating &&
                                animStep >= static_cast<int>(lastResult.steps.size())) {
                                // Restart animation — reset node states first
                                for (auto& n : nodes) n.state = NodeState::Default;
                                animStep = 0;
                            }
                            isAnimating = !isAnimating;
                            animClock.restart();
                        }
                        break;

                    // Traffic simulation: spike 3 random edges 2×–4× base weight
                    case sf::Keyboard::T: {
                        std::uniform_int_distribution<int>   edgeDist(0, (int)edges.size()-1);
                        std::uniform_real_distribution<float> multDist(2.f, 4.f);
                        std::set<int> chosen;
                        while (static_cast<int>(chosen.size()) < 3)
                            chosen.insert(edgeDist(rng));
                        for (int idx : chosen) {
                            float newW = edges[idx].baseWeight * multDist(rng);
                            graph.updateEdgeWeight(edges[idx].from, edges[idx].to,
                                                   newW, edges);
                            edges[idx].state = EdgeState::HighTraffic;
                        }
                        currentPath.clear();
                        break;
                    }

                    // Clear traffic: restore all base weights
                    case sf::Keyboard::C:
                        for (auto& e : edges) {
                            graph.updateEdgeWeight(e.from, e.to, e.baseWeight, edges);
                            e.state = EdgeState::Default;
                        }
                        currentPath.clear();
                        break;

                    default: break;
                }
            }
        }

        // ── Step animation ────────────────────────────────────────────────
        if (isAnimating && !lastResult.steps.empty()) {
            if (animClock.getElapsedTime().asMilliseconds() >= animIntervalMs) {
                applyStep(animStep);
                ++animStep;
                animClock.restart();
                if (animStep >= static_cast<int>(lastResult.steps.size())) {
                    isAnimating = false;
                    // Restore final path highlighting
                    for (int id : currentPath) nodes[id].state = NodeState::OnPath;
                }
            }
        }

        // ── Render ────────────────────────────────────────────────────────
        window.clear(sf::Color(0x0F, 0x17, 0x2A));
        renderer.drawAll(nodes, edges, currentPath, sourceId, destId);
        renderer.drawSidebar(sourceId, destId, lastResult, currentAlgo,
                             dijkstraResult, astarResult, bfsResult,
                             animStep, static_cast<int>(lastResult.steps.size()), isAnimating);
        window.display();
    }
    return 0;
}
