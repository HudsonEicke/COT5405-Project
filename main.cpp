#include<iostream>
#include<stdexcept>
#include<memory>
#include<random>
#include"Graph.h"
#include"FlowNetwork.h"
#include"main.h"

int main(int argc, char const *argv[])
{
    int trueEdges = 0;
    unsigned int seed = 12345;

    std::unique_ptr<FlowNetwork> network = generateFlowNetwork(100, 500, &trueEdges, 1, 20, seed);

    std::cout << trueEdges << std::endl;

    return 0;
}

std::unique_ptr<FlowNetwork> generateFlowNetwork(int vertexCount, int edgeCount, int* trueEdgeCount, int minCap, int maxCap, unsigned int seed)
{
    if (vertexCount < 2 || edgeCount < 1 || minCap < 0 || maxCap < minCap)
    {
        throw std::invalid_argument("generateFlowNetwork: received invalid input");
    }

    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> capDist(minCap, maxCap);

    int edgePerVertex = edgeCount / vertexCount;
    int extraEdgeCount = edgeCount % vertexCount;
    int extraCountRemain = extraEdgeCount;
    int step = 1;
    if (extraEdgeCount != 0)
    {
        step = vertexCount / extraEdgeCount;
    }

    std::unique_ptr<FlowNetwork> network = std::make_unique<FlowNetwork>(vertexCount);

    std::vector<bool> picked(vertexCount, false);
    std::vector<bool> hasIncoming(vertexCount, false);
    std::vector<int> chosen;
    int placed = 0;

    for (int i = 0; i < vertexCount - 1; i++)
    {
        int edgeForVertex = edgePerVertex;

        if (extraCountRemain != 0 && i % step == 0)
        {
            edgeForVertex++;
            extraCountRemain--;
        }

        int range = vertexCount - 1 - i;
        std::uniform_int_distribution<int> destDist(i + 1, vertexCount - 1);
        int count = 0;
        chosen.clear();
        
        while (count < edgeForVertex && count < range)
        {
            int dest = destDist(rng);

            if (picked[dest])
            {
                continue;
            }

            picked[dest] = true;
            chosen.push_back(dest);

            network->addEdge(i, dest, capDist(rng));
            hasIncoming[dest] = true;
            placed++;
            count++;
        }

        for (int dest : chosen)
        {
            picked[dest] = false;
        }
    }
    
    for (int v = vertexCount - 1; v >= 1; v--)
    {
        if (!hasIncoming[v])
        {
            std::uniform_int_distribution<int> srcDist(0, v - 1);
            network->addEdge(srcDist(rng), v, capDist(rng));
            hasIncoming[v] = true;
            placed++;
        }
    }

    *trueEdgeCount = placed;

    return network;
}
