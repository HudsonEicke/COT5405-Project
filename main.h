#include"FlowNetwork.h"
void runTest(std::ofstream& file, int x, int vertices, int edges, int maxCap, unsigned int seed);
void testRunner(unsigned int seed);
std::unique_ptr<FlowNetwork> generateFlowNetwork(int vertexCount, int edgeCount, int* trueEdgeCount, int minCap, int maxCap, unsigned int seed);