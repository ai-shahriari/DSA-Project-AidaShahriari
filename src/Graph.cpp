#include "Graph.hpp"

#include <iostream>
using namespace std;

bool Graph::addNode(int number) {
  

    if(hasNode(number))
    {
        return false;
    }

    Node* newNode = new Node(number);
    nodes_.insert(newNode);
    order_.pushBack(newNode);

    if(start_==nullptr)
    {
        start_ = newNode;
    }
    invalidateDijkstraCache();
    return true;
}
Edge* Graph::findEdge(int a, int b) const
{
    Node* from = nodes_.find(a);
    Node* to = nodes_.find(b);
    if(from == nullptr|| to == nullptr)
    {
        return nullptr;
    }
    for(auto item = from->edges.head();item!=nullptr;item = item->next)
    {
        if(item->value.target == to)
        {
            return &item->value;
        }
        
    }
    return nullptr;
    
}

bool Graph::addEdge(int a, int b, int cost) {
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);


    if(first == nullptr||second ==nullptr||a==b||cost<0)
    {
        return false;

    }
    if(findEdge(a,b)!=nullptr)
    {
        return false;
    }
    first->edges.pushBack(Edge{second,cost,false});
    second->edges.pushBack(Edge{first,cost,false});
    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int a, int b, int cost) {
    Edge* forward = findEdge(a,b);
    Edge* backward = findEdge(b,a);
    if(forward == nullptr || backward == nullptr || cost<0)
    {
        return false;
    }
    if(forward->cost!=cost)
    
    {
        forward->cost = cost ;
        backward ->cost = cost;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::closeEdge(int a, int b) {
    Edge* forward = findEdge(a,b);
    Edge* backward = findEdge(b,a);
    if(forward == nullptr || backward == nullptr)
    {
        return false;
    }
    if(!forward -> closed )
    {
        forward->closed = true;
        backward->closed = true;
        invalidateDijkstraCache();
    }

    return true;
}

bool Graph::openEdge(int a, int b) {
    Edge* forward = findEdge(a,b);
    Edge* backward = findEdge(b,a);
    if(backward==nullptr||forward==nullptr)
    {
        return false;
    }
    if(forward->closed)
    {
        forward->closed = false;
        backward->closed = false;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::hasNode(int number) const {




    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    if(start_!=nullptr)
    {
        dfs(start_);
    }
    cout<<'\n';
    for(auto item = order_.head();item!=nullptr;item=item->next)
    {
        item->value->visited = false;
    }
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
   

    ++graphVersion_;
}

void Graph::dfs(Node* node) {
    if(node != start_)
    {
        cout<<' ';
    }
    cout<<node->number;
    node->visited = true;
    for(auto item = node->edges.head();item!=nullptr;item =item->next)
    {
        const Edge& edge = item->value;
        if(!edge.closed && !edge.target->visited)
        {
            dfs(edge.target);
        }

    }

}