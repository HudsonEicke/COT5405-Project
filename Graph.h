#ifndef GRAPH_H
#define GRAPH_H
#include<cstdint>
#include<vector>

struct Edge
{
    int to;
    std::int64_t cap;
    std::int64_t flow;

    std::int64_t residual() const { return cap - flow; }
};

struct Vertex
{
    std::vector<int> adj;

    //For Ford-Fulkerson

    //For Push-Relabel
    int height = 0;
    std::int64_t excess = 0;
};

#endif