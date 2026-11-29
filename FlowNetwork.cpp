#include<algorithm>
#include<limits>
#include<vector>
#include<climits>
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

//Ford-Fulkerson DFS 
std::int64_t FlowNetwork::dfs(int u, int sink, std::int64_t pushed, std::vector<bool>& visited)
{
    if (u == sink) //Augmenting pathway found
    {
        return pushed;
    }

    visited[u] = true;

    for (int edgeId : vertexes[u].adj)
    {
        const Edge& edge = edges[edgeId];
        std::int64_t remaining = edge.residual();

        if (!visited[edge.to] && remaining > 0)
        {
            std::int64_t bottleneck = dfs(edge.to, sink, std::min(pushed, remaining), visited);

            if (bottleneck > 0)
            {
                updateFlow(edgeId, bottleneck);
                return bottleneck;
            }
        }
    }

    return 0;
}

std::int64_t FlowNetwork::fordFulkerson(int src, int sink)
{
    //If source and sink are same vertex
    if (src == sink)
    {
        return 0;
    }

    std::int64_t totalFlow = 0;
    std::vector<bool> visited(vertexes.size()); //DFS array

    while (true)
    {
        std::fill(visited.begin(), visited.end(), false); //reset DFS

        std::int64_t pushed = dfs(src, sink, std::numeric_limits<std::int64_t>::max(), visited);

        if (pushed == 0)
        {
            break;
        }

        totalFlow += pushed;
    }

    return totalFlow;
}

std::int64_t FlowNetwork::pushRelabel(int src, int sink)
{
    preflow(src);

    int nextVertex = findOverflowing(src, sink);
    
    //runs until all nodes excess other than the start and end are 0
    while (nextVertex != -1)
    {
        if (!push(nextVertex))
        {
            relabel(nextVertex);
        }

        nextVertex = findOverflowing(src, sink);
    }
    
    return vertexes[sink].excess;
}

void FlowNetwork::preflow(int src)
{
    vertexes[src].height = vertexes.size();

    for (int id : vertexes[src].adj)
    {
        if (edges[id].cap != 0)
        {
            updateFlow(id, edges[id].cap);
            vertexes[edges[id].to].excess += edges[id].cap;
        }
    }
}

bool FlowNetwork::push(int vertex)
{
    for (int id : vertexes[vertex].adj)
    {
        //checks to make sure the current edge has space and to vertex is lower
        if (edges[id].residual() > 0 && vertexes[vertex].height > vertexes[edges[id].to].height)
        {
            //checks if the edge can't handle all the excess
            if (edges[id].residual() < vertexes[vertex].excess)
            {
                vertexes[edges[id].to].excess += edges[id].residual();
                vertexes[vertex].excess -= edges[id].residual();
                updateFlow(id, edges[id].residual());
            }
            else
            {
                vertexes[edges[id].to].excess += vertexes[vertex].excess;
                updateFlow(id, vertexes[vertex].excess);
                vertexes[vertex].excess = 0;
            }

            return true;
        }
    }
    
    return false;
}

void FlowNetwork::relabel(int vertex)
{
    int minHeight = INT_MAX;

    for (int id : vertexes[vertex].adj)
    {
        //skips maxed out edges
        if (edges[id].flow == edges[id].cap)
        {
            continue;
        }
        
        if (vertexes[edges[id].to].height < minHeight)
        {
            minHeight = vertexes[edges[id].to].height;
        }
    }
    
    //if no edge out of this vertex has room left
    if (minHeight == INT_MAX)
    {
        return;
    }
    
    //set height to one above the lowest neighbor with room so a push becomes possible
    vertexes[vertex].height = minHeight + 1;
}

int FlowNetwork::findOverflowing(int src, int sink)
{
    for (int i = 0; i < (int)vertexes.size(); i++)
    {
        if (i == src || i == sink)
        {
            continue;
        }
        
        if (vertexes[i].excess > 0)
        {
            return i;
        }
    }
    
    return -1;
}
