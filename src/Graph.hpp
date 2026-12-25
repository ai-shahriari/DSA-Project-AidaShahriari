#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "HashTable.hpp"

// Mutators return false on invalid input and leave the graph unchanged.
class Graph {
public:
    bool addNode(int number);
    bool addEdge(int a, int b, int cost);
    bool updateEdge(int a, int b, int cost);
    bool closeEdge(int a, int b);
    bool openEdge(int a, int b);
    bool removeEdge(int a, int b);

    bool hasNode(int number) const;

    void printDfsOrder();
    void printFairMeetingNodes(const DynamicList<int>& participants);

    void setFairMode();
    bool setWeightedMode(double alpha);

private:
    HashTable nodes_;
    Node* start_ = nullptr;
    DynamicList<Node*>order_;
    Edge* findEdge(int a,int b) const;
    void dijkstra(Node* source);
    double score(const DynamicList<long long>& distances) const;
    void findFairMeetingNodes(const DynamicList<int>&participants,DynamicList<int>& result);


    double alpha_ = 1.0;     // 1.0 = fair mode
    int graphVersion_ = 0;

    static constexpr double kScoreTolerance = 1e-6;

    void dfs(Node* node);
    void invalidateDijkstraCache();

// TODO: private helpers (visited reset, distance computation).
};

#endif