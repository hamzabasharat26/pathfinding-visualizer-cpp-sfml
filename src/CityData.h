#pragma once
#include <string>
#include <vector>
#include "AppState.h"

struct CityNode {
    int         id;
    std::string name;
    float       x;      // pixel position on the 900×580 canvas
    float       y;
    NodeState   state = NodeState::Default;
};

struct CityEdge {
    int       from;
    int       to;
    float     baseWeight;     // original travel time (minutes)
    float     currentWeight;  // modified by traffic simulation
    EdgeState state = EdgeState::Default;
};

// 14 nodes — Islamabad-inspired locations
// Coordinates fit within a 900×580 canvas
inline std::vector<CityNode> buildNodes() {
    return {
        {  0, "NUTECH Gate",          120,  90 },
        {  1, "F-9 Park",             290,  70 },
        {  2, "Centaurus Mall",        450,  80 },
        {  3, "Blue Area",             590, 130 },
        {  4, "F-7 Markaz",            700, 200 },
        {  5, "G-9 Karachi Co.",       120, 200 },
        {  6, "Pak Secretariat",       360, 185 },
        {  7, "Zero Point",            510, 235 },
        {  8, "Faisal Mosque",         210, 330 },
        {  9, "Melody Market",         380, 320 },
        { 10, "G-11 Markaz",           130, 420 },
        { 11, "Shaheen Chowk",         300, 440 },
        { 12, "I-8 Chowk",             470, 410 },
        { 13, "Faizabad Interchange",  620, 345 },
    };
}

// All roads are bidirectional — Graph::build adds both directions
// Weights are travel times in minutes. VERIFY: pixel_dist(a,b)/50.0 < weight for A* admissibility
inline std::vector<CityEdge> buildEdges() {
    return {
        {  0,  1,  7,  7 },
        {  1,  2,  9,  9 },
        {  2,  3,  6,  6 },
        {  3,  4,  8,  8 },
        {  0,  5,  5,  5 },
        {  1,  6, 10, 10 },
        {  2,  6,  7,  7 },
        {  3,  7,  6,  6 },
        {  4,  7,  9,  9 },
        {  5,  8, 12, 12 },
        {  6,  8,  8,  8 },
        {  6,  9,  6,  6 },
        {  7,  9,  7,  7 },
        {  7, 13, 10, 10 },
        {  8, 10,  9,  9 },
        {  8, 11,  7,  7 },
        {  9, 11,  8,  8 },
        {  9, 12,  9,  9 },
        { 10, 11,  6,  6 },
        { 11, 12,  8,  8 },
        { 12, 13,  7,  7 },
        {  5,  6, 14, 14 },
    };
}
