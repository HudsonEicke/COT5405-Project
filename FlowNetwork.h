#ifndef FLOWNETWORK_H
#define FLOWNETWORK_H
#include<vector>
#include<queue>
#include"Graph.h"

class FlowNetwork
{
private:
    std::vector<Vertex> vertices;
    std::vector<Edge> edges;

    //For Push-Relabel
    std::queue<int> overflowingVertices;
    
    void updateFlow(int id, std::int64_t flow);
    //For Ford-Fulkerson DFS
    std::int64_t dfs(int u, int sink, std::int64_t pushed, std::vector<bool>& visited);

    //For Push-Relabel
    void preflow(int src);
    bool push(int vertex);
    void relabel(int vertex);

public:
    explicit FlowNetwork(int vertexCount);

    void addEdge(int src, int dest, std::int64_t cap);
    void reset();

    std::int64_t fordFulkerson(int src, int sink);
    std::int64_t pushRelabel(int src, int sink);
};
#endif
