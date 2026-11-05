#include<vector>
#include"FlowNetwork.h"

FlowNetwork::FlowNetwork(int vertexCount)
{
    this->vertexes.resize(vertexCount);
}

void FlowNetwork::addEdge(int src, int dest, std::int64_t cap)
{
    int id = edges.size();

    Edge forwardEdge;
    forwardEdge.to = dest;
    forwardEdge.cap = cap;
    forwardEdge.flow = 0;
    edges.push_back(forwardEdge);
    vertexes[src].adj.push_back(id);

    Edge backEdge;
    backEdge.to = src;
    backEdge.cap = 0;
    backEdge.flow = 0;
    edges.push_back(backEdge);
    vertexes[dest].adj.push_back(id + 1);
}

void FlowNetwork::reset()
{
    for(Edge& edge : edges)
    {
        edge.flow = 0;
    }
    
    for(Vertex& vertex : vertexes)
    {
        vertex.excess = 0;
        vertex.height = 0;
    }
}

void FlowNetwork::updateFlow(int id, std::int64_t flow)
{
    edges[id].flow += flow;
    edges[id ^ 1].flow -= flow;
}

std::int64_t FlowNetwork::fordFulkerson(int src, int sink)
{
    return 0; //replace when implemented
}

//add private methods for fordFulkerson here

std::int64_t FlowNetwork::pushRelabel(int src, int sink)
{
    return 0; //replace when implemented
}

void FlowNetwork::preflow(int src)
{
    
}

bool FlowNetwork::push(int vertex)
{
    return false; //replace when implemented
}

void FlowNetwork::relabel(int vertex)
{

}