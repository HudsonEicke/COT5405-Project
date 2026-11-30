#include<iostream>
#include<stdexcept>
#include<memory>
#include<random>
#include<array>
#include<cstdint>
#include<chrono>
#include<fstream>
#include<string>
#include<limits>
#include"Graph.h"
#include"FlowNetwork.h"
#include"main.h"

//edge experiment
constexpr int EDGE_TEST_VERTICES = 1000;
constexpr std::int64_t EDGE_TEST_MAX_CAP = 10;
constexpr std::array<int, 5> EDGE_TEST_EDGE_COUNTS = {1000, 2000, 4000, 8000, 16000};

//vertex experiment
constexpr int VERTEX_TEST_EDGES = 4000;
constexpr std::int64_t VERTEX_TEST_MAX_CAP = 10;
constexpr std::array<int, 5> VERTEX_TEST_VERTEX_COUNTS = {200, 400, 800, 1600, 3200};

//capacity experiment
constexpr int CAP_TEST_VERTICES = 200;
constexpr int CAP_TEST_EDGES = 4000;
constexpr std::array<std::int64_t, 5> CAP_TEST_MAX_CAPS = {10, 100, 1000, 10000, 100000};

constexpr unsigned int DEFAULT_SEED = 12345;

int main(int argc, char const *argv[])
{
    unsigned int seed = DEFAULT_SEED;

    //uses first argument as the seed if one is given
    if (argc > 1)
    {
        std::string arg = argv[1];
        std::size_t pos = 0;
        unsigned long value = 0;

        try
        {
            //stoul accepts a leading '-' and wraps it, so reject it here
            if (arg.empty() || arg[0] == '-')
            {
                throw std::invalid_argument("negative");
            }
            value = std::stoul(arg, &pos);
        }
        catch (const std::exception&)
        {
            pos = 0;
        }

        //invalid seed entered
        if (pos != arg.size() || value > std::numeric_limits<unsigned int>::max())
        {
            std::cerr << "Usage: " << argv[0] << " [seed]" << std::endl;
            std::cerr << "seed must be a non-negative integer no larger than " << std::numeric_limits<unsigned int>::max() << std::endl;
            return 1;
        }

        seed = static_cast<unsigned int>(value);
    }

    testRunner(seed);

    return 0;
}

//runs a singular test
void runTest(std::ofstream& file, int x, int vertices, int edges, int maxCap, unsigned int seed)
{
    int trueEdges = 0;
    std::unique_ptr<FlowNetwork> network = generateFlowNetwork(vertices, edges, &trueEdges, 1, maxCap, seed);

    int src = 0;
    int sink = vertices - 1;

    //ford fulkerson tests
    network->reset();
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    std::int64_t ffFlow = network->fordFulkerson(src, sink);
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::int64_t ffTime = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    std::cout << "Ford Fulkerson ran in " << ffTime << " nanoseconds with " << vertices << " verticies, " << trueEdges << " edges, and a max capacity of " << maxCap << std::endl;

    //push relabel tests
    network->reset();
    start = std::chrono::steady_clock::now();
    std::int64_t prFlow = network->pushRelabel(src, sink);
    end = std::chrono::steady_clock::now();
    std::int64_t prTime = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    std::cout << "Push Relabel ran in " << prTime << " nanoseconds with " << vertices << " verticies, " << trueEdges << " edges, and a max capacity of " << maxCap << std::endl;

    //ensures both got the same flow
    if (prFlow != ffFlow)
    {
        std::cout << "flows don't match at " << x << std::endl;
    }

    file << x << "," << vertices << "," << trueEdges << "," << ffFlow << "," << ffTime << "," << prTime << std::endl;
}

//runs all tests of the experiment
void testRunner(unsigned int seed)
{
    std::ofstream edgeFile("edge_test.csv");
    edgeFile << "edges,vertices,true_edges,max_flow,ford_fulkerson_ns,push_relabel_ns" << std::endl;
    std::cout << "Edge Test" << std::endl;

    for (int edges : EDGE_TEST_EDGE_COUNTS)
    {
        runTest(edgeFile, edges, EDGE_TEST_VERTICES, edges, EDGE_TEST_MAX_CAP, seed);
    }

    std::ofstream vertexFile("vertex_test.csv");
    vertexFile << "vertices,vertices,true_edges,max_flow,ford_fulkerson_ns,push_relabel_ns" << std::endl;
    std::cout << std::endl << "Vertex Test" << std::endl;

    for (int vertices : VERTEX_TEST_VERTEX_COUNTS)
    {
        runTest(vertexFile, vertices, vertices, VERTEX_TEST_EDGES, VERTEX_TEST_MAX_CAP, seed);
    }

    std::ofstream capFile("capacity_test.csv");
    capFile << "max_cap,vertices,true_edges,max_flow,ford_fulkerson_ns,push_relabel_ns" << std::endl;
    std::cout << std::endl << "Capacity Test" << std::endl;

    for (int cap : CAP_TEST_MAX_CAPS)
    {
        runTest(capFile, cap, CAP_TEST_VERTICES, CAP_TEST_EDGES, cap, seed);
    }
}

//generates a random flow network that will have a path from source to sink
std::unique_ptr<FlowNetwork> generateFlowNetwork(int vertexCount, int edgeCount, int* trueEdgeCount, int minCap, int maxCap, unsigned int seed)
{
    if (vertexCount < 2 || edgeCount < 1 || minCap < 0 || maxCap < minCap)
    {
        throw std::invalid_argument("generateFlowNetwork: received invalid input");
    }

    //sets seed for randomizers
    std::mt19937 rng(seed);

    //sets up randomizer for capacity picks
    std::uniform_int_distribution<int> capDist(minCap, maxCap);

    int edgePerVertex = edgeCount / vertexCount;
    int extraEdgeCount = edgeCount % vertexCount;
    int extraCountRemain = extraEdgeCount;
    int step = 1;

    //determines steps before extra edge
    if (extraEdgeCount != 0)
    {
        step = vertexCount / extraEdgeCount;
    }

    std::unique_ptr<FlowNetwork> network = std::make_unique<FlowNetwork>(vertexCount);

    std::vector<bool> picked(vertexCount, false);
    std::vector<bool> hasIncoming(vertexCount, false);
    std::vector<int> chosen;
    int placed = 0;

    //loop will only choose forward edges to ensure sink node has an incoming edge
    for (int i = 0; i < vertexCount - 1; i++)
    {
        int edgeForVertex = edgePerVertex;

        if (extraCountRemain != 0 && i % step == 0)
        {
            edgeForVertex++;
            extraCountRemain--;
        }

        int range = vertexCount - 1 - i;

        //sets up randomizer for dest picks
        std::uniform_int_distribution<int> destDist(i + 1, vertexCount - 1);
        int count = 0;
        chosen.clear();
        
        //runs until all edges are used or all vertices have been chosen
        while (count < edgeForVertex && count < range)
        {
            int dest = destDist(rng);

            //skips if already picked
            if (picked[dest])
            {
                continue;
            }

            //saves that it has been picked
            picked[dest] = true;
            chosen.push_back(dest);

            //adds edge with randomized capacity
            network->addEdge(i, dest, capDist(rng));

            //saves that dest has incoming edge
            hasIncoming[dest] = true;
            placed++;
            count++;
        }

        //reset picked for next vertex
        for (int dest : chosen)
        {
            picked[dest] = false;
        }
    }
    
    //runs to make sure all vertices have at least 1 incoming edge to ensure a path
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

    //reports how many edges were actually used
    *trueEdgeCount = placed;

    return network;
}
