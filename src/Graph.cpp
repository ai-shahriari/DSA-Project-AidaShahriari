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

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {

        DynamicList<int>result;
    findFairMeetingNodes(participants,result);
    if(result.isEmpty())
    {
        cout<<"None\n";
        return;
    }
    for(auto item = result.head();item!=nullptr;item = item->next)
    {
        if(item!=result.head())
        {
            cout<<' ';
            
        }
        cout<<item->value;
    }
    cout<<'\n';


}

void Graph::setFairMode() {
    alpha_ = 1.0;
}

bool Graph::setWeightedMode(double alpha) {
    if(!(alpha>=0.0 && alpha<=1.0))
    {
        return false;
    }
    alpha_ = alpha;
    return true;
    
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
void Graph::dijkstra(Node* source)
{
    for(auto item = order_.head();item!=nullptr;item = item->next)
    {
        item->value->tentative = unreachable;
        item->value->visited = false;
    }
    source->tentative = 0;
    while(true)
    {
        Node* current = nullptr;
        for(auto item = order_.head();item!=nullptr;item = item->next)
        {
            Node* node = item->value;
            if(node->visited||node->tentative == unreachable)
            {
                continue;
            }
            if(current ==  nullptr||node->tentative<current->tentative)
            {
                current = node;
            }

        }
        if(current == nullptr)
        {
            break;
        }
        current ->visited = true;
        for(auto item = current ->edges.head();item!=nullptr;item = item->next)
        {
            const Edge& edge = item->value;
            if(edge.closed||edge.target->visited)
            {
                continue;
            }
            long long candidate = current ->tentative+edge.cost;
            if(edge.target -> tentative == unreachable||candidate<edge.target->tentative)
            {
                edge.target->tentative =candidate;
            }
        }
    }
    source ->dijkstraResults.clear();
    for(auto item = order_.head();item!=nullptr;item = item->next)
    {
        source->dijkstraResults.pushBack(DijkstraResult{item->value->number, item ->value->tentative});
        item -> value ->visited = false;
    }
    source->dijkstraCacheVersion = graphVersion_;
}
double Graph :: score(const DynamicList<long long>&distances)const
{
    long long n = distances.size();
    double sum = 0.0;
    double differences = 0.0;

    for(auto i = distances.head();i!=nullptr;i=i->next)
    {
        sum+=i->value;
        for(auto j = i->next;j!=nullptr;j=j->next)
        {
            long long diff = i->value - j->value;
            differences+= diff<0 ? - diff : diff;
        }
    }
    double fair = n> 1? differences/(n*(n-1)/2):0.0;
    double average = sum/n;
    return alpha_ * fair + (1.0 - alpha_) * average;
}
void Graph::findFairMeetingNodes(const DynamicList<int>&participants,DynamicList<int>&result)
{
    result.clear();
    if(participants.isEmpty())
    {
        return;
    }
    DynamicList<DynamicList<DijkstraResult>::Item*>cursors;
    for(auto p = participants.head();p!=nullptr;p=p->next)
    {
        Node* source = nodes_.find(p->value);
        if(source==nullptr)
        {
            return;
        }
        if(source->dijkstraCacheVersion!=graphVersion_)
        {
            dijkstra(source);
        }
        cursors.pushBack(source->dijkstraResults.head());
    }
    struct Candidate
    {
        int number;
        double score;
    };
    DynamicList<Candidate>candidates;
    double best = 0.0;
    for(auto cafe = order_.head();cafe!=nullptr;cafe=cafe->next)
    {
        DynamicList<long long>distances;
        bool reachable = true;
        for(auto c = cursors.head();c!=nullptr;c=c->next)
        {
            long long d = c->value->value.distance;
            c->value = c->value->next;
            if(d == unreachable)
            {
                reachable = false;
            }
            distances.pushBack(d);
        }
        if(!reachable)
        {
            continue;
        }
        double value = score(distances);
        if(candidates.isEmpty()||value<best)
        {
            best = value;
        }
        candidates.pushBack(Candidate{cafe->value->number,value});

    }
    int previous = 0;
    bool first = true;
    while(true)
    {
        int next = 0;
        bool found = false;
        for(auto item = candidates.head();item!=nullptr;item=item->next)
        {
            const Candidate& c = item->value;
            if(c.score - best > kScoreTolerance)
            {
                continue;
            }
            if(!first && c.number <=previous)
            {
                continue;
            }
            if(!found||c.number<next)
            {
                next = c.number;
                found = true;
            }

        }
        if(!found)
        {
            break;
        }
        result.pushBack(next);
        previous = next;
        first = false;
    }
    

}
bool Graph::removeEdge(int a,int b)
{
    if(findEdge(a,b)==nullptr)
    {
        return false;
    }
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    first->edges.removeFirstIf([second](const Edge& e){return e.target == second;});
    second->edges.removeFirstIf([first](const Edge& e){return e.target==first;});
    invalidateDijkstraCache();
    return true;
}
