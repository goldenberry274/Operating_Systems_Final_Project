#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <iostream>
#include <set>
#include <string>
#include <cstring>

struct Edge {
    size_t start;
    size_t end;

    Edge(size_t start, size_t end);
    size_t get_start(){return start;}
    size_t get_end(){return end;}
    friend std::ostream& operator<<(std::ostream& output, const Edge& edge){
    	output << "Edge: " << edge.start << " -> " << edge.end << std::endl;
	return output;
    }

    bool operator<(const Edge& other) const {
        return std::tie(start, end) < std::tie(other.start, other.end);
    }
    
    bool operator==(const Edge& other) const{
        return start == other.start && end == other.end;
    }

    std::string to_string() const{
	std::string output = std::to_string(start) + "->" + std::to_string(end) + "\n";    
    	return output;
    }
};



class Graph {
private:
    int capacity;
    std::set<size_t> nodes;
    std::set<Edge> edges;
        
public:
    Graph(int size);
    bool addEdge(size_t startIdx, size_t endIdx);
    bool removeEdge(size_t startIdx, size_t endIdx);
    int get_capacity() const {return capacity;}
    size_t get_edge_num() const {return edges.size();}

    void print() const;
    std::string to_string() const;
    
    std::vector<size_t> eulerCircuit();
    std::vector<size_t> maxClique();
    size_t numberOfCliques();
    std::vector<size_t> hamiltonCircuit();
    std::vector<std::vector<size_t>> SCC();
};

#endif // GRAPH_HPP

