#include "Graph.hpp"

class RandomGraph: public Graph{
	protected:
		float edge_prob;
		int edge_number = -1;
		void edge_initialization(float edge_prob);
		void edge_initialization_limit(float edge_prob, int edge_number);
		bool check_edge_num();
	public:
		RandomGraph(int size, float edge_prob);
		RandomGraph(int size, float edge_prob, int edge_number);
};
