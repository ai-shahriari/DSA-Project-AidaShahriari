#ifndef NODE_HPP
#define NODE_HPP

#include "DynamicList.hpp"

struct Node;

struct Edge {
    Node* target;
    int cost;
    bool closed = false;
};

struct DijkstraResult {
    int destination;
    long long distance;
};
const long long unreachable = -1;

struct Node {
    int number;
    bool visited = false;
    long long tentative = unreachable;
    
    DynamicList<Edge> edges;

    // Cached distances from this node; valid only if
    // dijkstraCacheVersion == the graph's current version.
    DynamicList<DijkstraResult> dijkstraResults;
    int dijkstraCacheVersion = -1;

    explicit Node(int number) : number(number) {}
};

#endif
