#include "RandomGraph.hpp"
#include "Graph.hpp"

#include <stdlib.h>
#include <time.h>

using namespace std;
long long nChoose2(int n){
	if (n < 2)
		return 0;
	return static_cast<long long>(n) * (n - 1) /2;
}

bool edge_added(double prob){
	return ((double) rand() / RAND_MAX) < prob;
}
void RandomGraph::edge_initialization(float edge_prob){
	int times = this->get_capacity();
	srand(time(0));
	for (size_t start = 0; start < times; start++){
		for (size_t end = 0; end < times; end++){
			if (end == start)
				continue;
			if (edge_added(edge_prob))
				addEdge(start, end);
		}
	}
}

void RandomGraph::edge_initialization_limit(float edge_prob, int edge_number) {
    srand(time(0));
    int times = this->get_capacity();

    while (this->get_edge_num() < edge_number) {
        for (size_t start = 0; start < times; start++) {
            for (size_t end = 0; end < times; end++) {
                if (start == end) continue;
                if (this->get_edge_num() >= edge_number) break;

                if (edge_added(edge_prob)) {
                    addEdge(start, end);
                }
            }
            if (this->get_edge_num() >= edge_number) break;
        }
    }
}

RandomGraph::RandomGraph(int size, float edge_prob) : Graph(size){
	if (edge_prob < 0 || edge_prob > 1)
		throw "Invalid argument";
	edge_initialization(edge_prob);
}

RandomGraph::RandomGraph(int size, float edge_prob, int edge_number) : Graph(size){
        if ((edge_prob < 0 || edge_prob > 1) || edge_number < 0 || edge_number > nChoose2(size)) 
		throw "Invalid argument";
	edge_initialization_limit(edge_prob, edge_number);
}
