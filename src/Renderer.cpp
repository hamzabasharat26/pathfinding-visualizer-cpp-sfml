// Renderer.cpp
#include "Renderer.h"
#include <set>          // BUG FIX: required for std::set<std::pair<int,int>>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

// Dark professional color palette
const sf::Color Renderer::COL_DEFAULT      = sf::Color(0x1E,0x40,0xAF);  // blue
const sf::Color Renderer::COL_SOURCE       = sf::Color(0x15,0x80,0x3D);  // green
const sf::Color Renderer::COL_DEST         = sf::Color(0xB9,0x1C,0x1C);  // red
const sf::Color Renderer::COL_IN_QUEUE     = sf::Color(0x08,0x91,0xB2);  // cyan
const sf::Color Renderer::COL_VISITED      = sf::Color(0x7C,0x3A,0xED);  // purple
const sf::Color Renderer::COL_ON_PATH      = sf::Color(0xD9,0x77,0x06);  // amber
const sf::Color Renderer::COL_EDGE_DEFAULT = sf::Color(0x9C,0xA3,0xAF);  // gray
const sf::Color Renderer::COL_EDGE_PATH    = sf::Color(0xD9,0x77,0x06);  // amber
const sf::Color Renderer::COL_EDGE_TRAFFIC = sf::Color(0xEF,0x44,0x44);  // red
const sf::Color Renderer::COL_BG           = sf::Color(0x1E,0x29,0x3B);  // dark canvas
const sf::Color Renderer::COL_SIDEBAR_BG   = sf::Color(0x0F,0x17,0x2A);  // darker sidebar

Renderer::Renderer(sf::RenderWindow& win, sf::Font& font)
    : win_(win), font_(font) {}

void Renderer::drawAll(const std::vector<CityNode>& nodes,
                       const std::vector<CityEdge>& edges,
                       const std::vector<int>&       path,
                       int srcId, int dstId)
{
    // Build fast lookup of edges that lie on the current path
    std::set<std::pair<int,int>> pathEdgeSet;
    for (int i = 0; i + 1 < static_cast<int>(path.size()); ++i)
        pathEdgeSet.insert({path[i], path[i+1]});

    // Canvas background (fixed virtual height of 620)
    sf::RectangleShape bg(sf::Vector2f(CANVAS_WIDTH, 620.f));
    bg.setFillColor(COL_BG);
    win_.draw(bg);

    // Draw edges first (behind nodes)
    for (const auto& e : edges) {
        bool onPath = pathEdgeSet.count({e.from, e.to}) ||
                      pathEdgeSet.count({e.to, e.from});
        drawEdge(nodes[e.from], nodes[e.to], e, onPath);
    }

    // Draw nodes on top
    for (const auto& n : nodes)
        drawNode(n, n.id == srcId, n.id == dstId);
}

void Renderer::drawEdge(const CityNode& a, const CityNode& b,
                        const CityEdge& e, bool onPath)
{
    sf::Color color = onPath ? COL_EDGE_PATH
                   : (e.state == EdgeState::HighTraffic ? COL_EDGE_TRAFFIC
                                                        : COL_EDGE_DEFAULT);
    float thickness = onPath ? 4.f : (e.state == EdgeState::HighTraffic ? 3.f : 1.5f);

    sf::Vector2f dir(b.x - a.x, b.y - a.y);
    float length = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    float angle  = std::atan2(dir.y, dir.x) * 180.f / 3.14159265f;

    sf::RectangleShape line(sf::Vector2f(length, thickness));
    line.setFillColor(color);
    line.setPosition(a.x, a.y);
    line.setRotation(angle);
    line.setOrigin(0, thickness / 2.f);
    win_.draw(line);

    // Weight label at midpoint with background pill
    float mx = (a.x + b.x) / 2.f;
    float my = (a.y + b.y) / 2.f;

    sf::RectangleShape pill(sf::Vector2f(24, 14));
    pill.setFillColor(sf::Color(0x1E,0x29,0x3B,220));
    pill.setPosition(mx - 12, my - 7);
    win_.draw(pill);

    std::string wStr = std::to_string(static_cast<int>(std::round(e.currentWeight)));
    drawLabel(wStr, mx, my, 10, sf::Color(0xF1,0xF5,0xF9));
}

void Renderer::drawNode(const CityNode& n, bool isSrc, bool isDst)
{
    // BUG FIX: check isSrc/isDst BEFORE OnPath so green/red are never overridden
    sf::Color fillColor =
        isSrc                             ? COL_SOURCE   :
        isDst                             ? COL_DEST     :
        (n.state == NodeState::OnPath)    ? COL_ON_PATH  :
        (n.state == NodeState::Visited)   ? COL_VISITED  :
        (n.state == NodeState::InQueue)   ? COL_IN_QUEUE : COL_DEFAULT;

    float r = (isSrc || isDst) ? NODE_RADIUS + 3.f : NODE_RADIUS;

    // Outer glow ring for source / destination
    if (isSrc || isDst) {
        sf::CircleShape ring(r + 5.f);
        ring.setOrigin(r + 5.f, r + 5.f);
        ring.setPosition(n.x, n.y);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(2.f);
        ring.setOutlineColor(fillColor);
        win_.draw(ring);
    }

    sf::CircleShape circle(r);
    circle.setOrigin(r, r);
    circle.setPosition(n.x, n.y);
    circle.setFillColor(fillColor);
    circle.setOutlineThickness(1.5f);
    circle.setOutlineColor(sf::Color(0xF1,0xF5,0xF9,80));
    win_.draw(circle);

    // Node ID label inside circle
    drawLabel(std::to_string(n.id), n.x, n.y, 11, sf::Color::White);

    // Node name below circle (truncate at 14 chars)
    std::string name = n.name.size() > 14 ? n.name.substr(0, 13) + "." : n.name;
    drawLabel(name, n.x, n.y + r + 12, 10, sf::Color(0xCB,0xD5,0xE1));
}

void Renderer::drawLabel(const std::string& text, float x, float y,
                         unsigned size, sf::Color color)
{
    sf::Text t;
    t.setFont(font_);
    t.setString(text);
    t.setCharacterSize(size);
    t.setFillColor(color);
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(x, y);
    win_.draw(t);
}

// BUG FIX: implement drawPanel (was declared but missing — caused linker error)
void Renderer::drawPanel(const std::string& title, float x, float y, float w, float h)
{
    sf::RectangleShape panel(sf::Vector2f(w, h));
    panel.setPosition(x, y);
    panel.setFillColor(sf::Color(0x1E,0x29,0x3B,230));
    panel.setOutlineThickness(1.f);
    panel.setOutlineColor(sf::Color(0x33,0x41,0x55));
    win_.draw(panel);
    if (!title.empty())
        drawLabel(title, x + w / 2.f, y + 10.f, 11, sf::Color(0xF1,0xF5,0xF9));
}

int Renderer::hitTestNode(const std::vector<CityNode>& nodes, sf::Vector2f mouse)
{
    for (const auto& n : nodes) {
        float dx = mouse.x - n.x;
        float dy = mouse.y - n.y;
        if (std::sqrt(dx*dx + dy*dy) <= NODE_RADIUS + 4.f)
            return n.id;
    }
    return -1;
}

void Renderer::drawSidebar(int srcId, int dstId,
                           const PathResult& result,
                           AlgoType algo,
                           const PathResult& dr, const PathResult& ar,
                           const PathResult& br,
                           int animStep, int totalSteps, bool isAnimating)
{
    float sx  = static_cast<float>(SIDEBAR_X);
    float sw  = 1200.f - sx - 8.f; // fixed virtual width of 1200
    float maxY = 620.f - 10.f;     // fixed virtual height of 620
    float y   = 8.f;

    // BUG FIX: draw sidebar background before any text
    sf::RectangleShape sidebarBg(sf::Vector2f(sw + 8.f, 620.f));
    sidebarBg.setPosition(sx - 4.f, 0.f);
    sidebarBg.setFillColor(COL_SIDEBAR_BG);
    win_.draw(sidebarBg);

    // Helper lambdas — check Y-bounds before drawing
    auto safe = [&]() { return y < maxY; };

    auto line = [&](const std::string& label, const std::string& val,
                    sf::Color vc = sf::Color(0xF1,0xF5,0xF9)) {
        if (!safe()) return;
        drawLabel(label,      sx + 6,      y + 8, 10, sf::Color(0x94,0xA3,0xB8));
        drawLabel(val,        sx + sw - 6, y + 8, 10, vc);
        y += 20.f;
    };

    auto header = [&](const std::string& t) {
        if (!safe()) return;
        sf::RectangleShape bar(sf::Vector2f(sw, 18));
        bar.setPosition(sx, y);
        bar.setFillColor(sf::Color(0x33,0x41,0x55));
        win_.draw(bar);
        drawLabel(t, sx + sw / 2.f, y + 9, 10, sf::Color(0xF1,0xF5,0xF9));
        y += 24.f;
    };

    // Title block
    if (safe()) { drawLabel("CITY TRAFFIC NAV", sx + sw/2, y + 10, 13, sf::Color(0x3B,0x82,0xF6)); y += 26.f; }
    if (safe()) { drawLabel("NUTECH DSA CEP",   sx + sw/2, y,       10, sf::Color(0x64,0x74,0x8B)); y += 22.f; }

    // Algorithm
    header("Algorithm");
    std::string algoName = (algo == AlgoType::Dijkstra) ? "Dijkstra's" :
                           (algo == AlgoType::AStar)    ? "A* Search"   : "BFS";
    line("Active:", algoName, sf::Color(0xFB,0xBF,0x24));
    std::string cplx = (algo == AlgoType::BFS) ? "O(V+E)" : "O((V+E)logV)";
    line("Complexity:", cplx);
    y += 4.f;

    // Selection
    header("Selection");
    line("Source:", srcId < 0 ? "none" : std::to_string(srcId));
    line("Dest:",   dstId < 0 ? "none" : std::to_string(dstId));
    y += 4.f;

    // Path result
    if (result.found) {
        header("Path Result");
        std::string pathStr;
        for (int i = 0; i < static_cast<int>(result.path.size()); ++i) {
            pathStr += std::to_string(result.path[i]);
            if (i + 1 < static_cast<int>(result.path.size())) pathStr += ">";
        }
        if (pathStr.size() > 15) pathStr = pathStr.substr(0, 13) + "..";
        line("Route:", pathStr, sf::Color(0xFB,0xBF,0x24));

        std::ostringstream cost;
        cost << std::fixed << std::setprecision(1) << result.totalCost << " min";
        line("Cost:", cost.str(), sf::Color(0x34,0xD3,0x99));
        line("Hops:", std::to_string(result.hopsCount));
        y += 4.f;
    }

    // DSA stats
    header("DSA Stats");
    line("Explored:", std::to_string(result.nodesExplored));
    line("PQ ops:",   std::to_string(result.pqOperations));
    line("Relaxations:", std::to_string(result.relaxations));
    y += 4.f;

    // Animation
    if (totalSteps > 0 && safe()) {
        header("Visualizer");
        line("Step:", std::to_string(animStep) + "/" + std::to_string(totalSteps));
        line("Status:", isAnimating ? "Playing..." : "Paused");
        y += 4.f;
    }

    // Comparison table
    if ((dr.found || ar.found || br.found) && safe()) {
        header("Comparison");
        auto fc = [](const PathResult& r) -> std::string {
            if (!r.found) return "N/A";
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1) << r.totalCost;
            return oss.str();
        };
        line("Dijkstra:", fc(dr));
        line("A*:",       fc(ar));
        line("BFS:",      fc(br));
        line("Dijk PQ:", dr.found ? std::to_string(dr.pqOperations) : "-");
        line("A* PQ:",   ar.found ? std::to_string(ar.pqOperations) : "-");
        y += 4.f;
    }

    // Controls
    if (safe()) {
        header("Controls");
        line("Click", "set src/dst");
        line("Space", "run");
        line("D/A/B", "algorithm");
        line("V",     "animate");
        line("T",     "traffic sim");
        line("C",     "clear traffic");
        line("R",     "reset");
    }
}
