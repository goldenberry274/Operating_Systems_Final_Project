#pragma once

#include "Graph.hpp"
#include "GraphAlgorithms.hpp"

#include <memory>
#include <string>
#include <exception>

class AlgorithmFactory{
public:
	static std::unique_ptr<GraphAlgorithms> create_algorithm(const std::string& name){
		if (name == "MAX_CLIQUE") return std::make_unique<MaxClique>();	
		if (name == "SCC") return std::make_unique<SCC>();
		if (name == "HAMILTON_CIRCUIT") return std::make_unique<HamiltonCircuit>();
		if (name == "NUMBER_OF_CLIQUES") return std::make_unique<NumberOfCliques>();
		throw std::invalid_argument("Unknown algorithm");
}
	
};
