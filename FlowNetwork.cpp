#include<algorithm>
#include<limits>
#include<vector>
#include<climits>
#include"FlowNetwork.h"

FlowNetwork::FlowNetwork(int vertexCount)
{
    this->vertices.resize(vertexCount);
    this->overflowingVertices = std::queue<int>();
}

void FlowNetwork::addEdge(int src, int dest, std::int64_t cap)
{
    int id = edges.size();

    Edge forwardEdge;
    forwardEdge.to = dest;
    forwardEdge.cap = cap;
    forwardEdge.flow = 0;
    edges.push_back(forwardEdge);
    vertices[src].adj.push_back(id);

    Edge backEdge;
    backEdge.to = src;
    backEdge.cap = 0;
    backEdge.flow = 0;
    edges.push_back(backEdge);
    vertices[dest].adj.push_back(id + 1);
}

void FlowNetwork::reset()
{
    for(Edge& edge : edges)
    {
        edge.flow = 0;
    }
    
    for(Vertex& vertex : vertices)
    {
        vertex.excess = 0;
        vertex.height = 0;
        vertex.currentEdge = 0;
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

    for (int edgeId : vertices[u].adj)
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
    std::vector<bool> visited(vertices.size()); //DFS array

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
    if (src == sink)
    {
        return 0;
    }
    

    preflow(src);

    //runs until all nodes excess other than the start and end are 0
    while (!overflowingVertices.empty())
    {
        int nextVertex = overflowingVertices.front();

        //skip either empty or src/sink vertices
        if (nextVertex == src || nextVertex == sink || vertices[nextVertex].excess == 0)
        {
            overflowingVertices.pop();
            continue;
        }
        
        if (!push(nextVertex))
        {
            relabel(nextVertex);
        }
    }
    
    return vertices[sink].excess;
}

void FlowNetwork::preflow(int src)
{
    vertices[src].height = vertices.size();

    for (int id : vertices[src].adj)
    {
        if (edges[id].cap != 0)
        {
            updateFlow(id, edges[id].cap);
            vertices[edges[id].to].excess += edges[id].cap;
            overflowingVertices.push(edges[id].to);
        }
    }
}

bool FlowNetwork::push(int vertex)
{
    for (int i = vertices[vertex].currentEdge; i < (int)vertices[vertex].adj.size(); i++)
    {
        int id = vertices[vertex].adj[i];

        //checks to make sure the current edge has space and to vertex is lower
        if (edges[id].residual() > 0 && vertices[vertex].height > vertices[edges[id].to].height)
        {
            //ensure vertex isn't already in queue
            if (vertices[edges[id].to].excess == 0)
            {
                overflowingVertices.push(edges[id].to);
            }

            //checks if the edge can't handle all the excess
            if (edges[id].residual() < vertices[vertex].excess)
            {
                vertices[edges[id].to].excess += edges[id].residual();
                vertices[vertex].excess -= edges[id].residual();
                updateFlow(id, edges[id].residual());
            }
            else
            {
                vertices[edges[id].to].excess += vertices[vertex].excess;
                updateFlow(id, vertices[vertex].excess);
                vertices[vertex].excess = 0;
            }

            //save what the last vertex looked at was
            vertices[vertex].currentEdge = i;

            return true;
        }
    }
    
    vertices[vertex].currentEdge = vertices[vertex].adj.size();

    return false;
}

void FlowNetwork::relabel(int vertex)
{
    int minHeight = INT_MAX;
    //reset since other edges verticies may now be possible
    vertices[vertex].currentEdge = 0;

    for (int id : vertices[vertex].adj)
    {
        //skips maxed out edges
        if (edges[id].flow == edges[id].cap)
        {
            continue;
        }
        
        if (vertices[edges[id].to].height < minHeight)
        {
            minHeight = vertices[edges[id].to].height;
        }
    }
    
    //if no edge out of this vertex has room left
    if (minHeight == INT_MAX)
    {
        return;
    }
    
    //set height to one above the lowest neighbor with room so a push becomes possible
    vertices[vertex].height = minHeight + 1;
}
