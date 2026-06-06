#pragma once

#include "Graph.hpp"
#include "vector_functions.hpp"
#include <vector>
#include <string>

class GraphAlgorithms{
	public:
		virtual std::string run(Graph*& g) = 0;
		virtual ~GraphAlgorithms() = default;
};


class MaxClique : public GraphAlgorithms{
	public:
		std::string run(Graph*& g) override {
			return vector_to_string(g->maxClique());
		}

};

class HamiltonCircuit : public GraphAlgorithms{
	public:
                std::string run(Graph*& g) override {
                        return vector_to_string(g->hamiltonCircuit());
                }

};

class NumberOfCliques : public GraphAlgorithms{
	public:
                std::string run(Graph*& g) override {
                        return std::to_string(g->numberOfCliques());
                }


};

class SCC: public GraphAlgorithms{
	public:
			std::string run(Graph*& g) override {
			std::vector<std::vector<size_t>> scc = g->SCC();
			std::string sccs = "";
			for (int i = 0; i < scc.size(); i++){
				sccs = sccs + vector_to_string(scc[i]);
			
			}
				return sccs;
			}
};
