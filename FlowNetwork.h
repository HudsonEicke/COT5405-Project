#ifndef FLOWNETWORK_H
#define FLOWNETWORK_H
#include<vector>
#include"Graph.h"

class FlowNetwork
{
private:
    std::vector<Vertex> vertexes;
    std::vector<Edge> edges;
    
    void updateFlow(int id, std::int64_t flow);

    //For Ford-Fulkerson

    //For Push-Relabel
    void preflow(int s);
    bool push(int u);
    void relabel(int u);

public:
    explicit FlowNetwork(int vertexCount);

    void addEdge(int src, int dest, std::int64_t cap);
    void reset();

    std::int64_t fordFulkerson(int source, int sink);
    std::int64_t pushRelabel(int source, int sink);
};
#endif