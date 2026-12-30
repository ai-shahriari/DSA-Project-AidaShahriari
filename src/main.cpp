#include <iostream>
#include <string>

#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

int main() {
    int nodeCount = 0;
    int edgeCount = 0;
    std::cin >> nodeCount >> edgeCount;

    Graph graph;

    for (int i = 0; i < nodeCount; ++i) {
        int number;
        std::cin >> number;
        graph.addNode(number);
    }
    for (int i = 0; i < edgeCount; ++i) {
        int a, b, cost;
        std::cin >> a >> b >> cost;
        graph.addEdge(a, b, cost);
    }

    DynamicList<int> participants = DynamicList<int>();

    std::string command;
    while (std::cin >> command) {
        if (command == "exit") {
            break;
        } else if (command == "test") {
            graph.printDfsOrder();
        } else if (command == "join") {
            int node;
            std::cin >> node;

            if (graph.hasNode(node)) {
                participants.pushBack(node);
                graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: no such café." << std::endl;
            }

        } else if (command == "left") {
            int node;
            std::cin >> node;

            if (participants.removeFirstIf([node](const int& n) {return n == node;})) {
                graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: no participant at such café." << std::endl;
            }

        } else if (command == "update") {
            int u = 0, v = 0, cost = 0;
            std::cin >> u >> v >> cost;

            if (graph.updateEdge(u, v, cost)) {
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: street must already exist, and cost must be non-negative." << std::endl;
            }

        } else if (command == "close") {
            int u = 0, v = 0;
            std::cin >> u >> v;

            if (graph.closeEdge(u, v)) {
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: street must already exist." << std::endl;
            }

        } else if (command == "open") {
            int u = 0, v = 0;
            std::cin >> u >> v;

            if (graph.openEdge(u, v)) {
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: street must already exist.";
            }
            
        } else if (command == "mode") {
            std::string mode;
            std::cin >> mode;

            if (mode == "fair") {
                graph.setFairMode();
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else if (mode == "weighted") {
                double alpha = 0.0;
                std::cin >> alpha;

                if (alpha >= 0 && alpha <= 1) {
                    graph.setWeightedMode(alpha);
                    if (!participants.isEmpty())
                        graph.printFairMeetingNodes(participants);
                }
                else {
                    std::cerr << "Error: alpha out of range." << std::endl;
                }
            }
    
        } else if (command == "add") {
            int u = 0, v = 0, cost = 0;
            std::cin >> u >> v >> cost;

            if (graph.addEdge(u, v, cost)) {
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: street has to be between two existing cafés, and should not previously exist." << std::endl;
            }

        } else if (command == "remove") {
            int u = 0, v = 0;
            std::cin >> u >> v;

            if (graph.removeEdge(u, v)) {
                if (!participants.isEmpty())
                    graph.printFairMeetingNodes(participants);
            } else {
                std::cerr << "Error: street must previously exist." << std::endl;
            }

        } else {
            std::cerr << "Error: no such command." << std::endl;
        }
        
    }
    return 0;
}
