#include "Graph.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <map>
#include <string>

using namespace std;

// Edge implementation
Edge::Edge(size_t start, size_t end) : start(start), end(end) {}

// Graph constructor
Graph::Graph(int size) : capacity(size) {
	for (int i = 0; i < capacity; i++){
		nodes.insert(i);
	}
}


bool Graph::addEdge(size_t startIdx, size_t endIdx) {
    if (startIdx < 0 || startIdx >= nodes.size() ||
        endIdx < 0 || endIdx >= nodes.size()) {
        cerr << "Invalid edge indices!" << endl;
        return false;
    }
    Edge newEdge(startIdx, endIdx);
    for (auto it = edges.begin(); it != edges.end(); ++it){
        if (*it == newEdge)
            return false;
    }
    edges.insert(newEdge);
    return true;
}

bool Graph::removeEdge(size_t startIdx, size_t endIdx){
    Edge remove_me(startIdx, endIdx);
    auto it = edges.find(remove_me);
    if (it == edges.end())
      return false;
    edges.erase(remove_me);
    return true;
}
void Graph::print() const {
    cout << "Edges:\n";
    for (const Edge& e : edges)
        cout << "Edge: " << e << endl;
}

string Graph::to_string() const{
	string graph_string = "\nGraph:\n";
	for (auto it = edges.begin(); it != edges.end(); ++it){
		graph_string += (*it).to_string();
	}
	graph_string += "\n";	
	return graph_string;
}
std::vector<size_t> Graph::eulerCircuit() {
    if (nodes.empty()) return {};

    // Build adjacency list and compute in/out degrees
    std::map<size_t, std::vector<size_t>> adj;
    std::map<size_t, int> in_degree;
    std::map<size_t, int> out_degree;

    for (const Edge& e : edges) {
        adj[e.start].push_back(e.end);
        out_degree[e.start]++;
        in_degree[e.end]++;
        // Ensure nodes with zero out-degree are still present in adj
        if (adj.find(e.end) == adj.end()) adj[e.end] = {};
    }

    // Check in-degree == out-degree for all nodes
    for (const size_t node : nodes) {
        if (in_degree[node] != out_degree[node]) {
            std::cout << "Eulerian circuit not possible: in-degree != out-degree at node " << node << "\n";
            return {};
        }
    }

    // Check if the graph is strongly connected using DFS on original and reversed graph
    auto dfs = [&](size_t start, const std::map<size_t, std::vector<size_t>>& graph) {
        std::set<size_t> visited;
        std::vector<size_t> stack{start};

        while (!stack.empty()) {
            size_t u = stack.back();
            stack.pop_back();
            if (visited.count(u)) continue;
            visited.insert(u);
            if (graph.count(u)){
                for (size_t v : graph.at(u)) {
                	if (!visited.count(v)) stack.push_back(v);
            	}
            }
        }
        return visited;
    };

    size_t start_node = *nodes.begin();
    auto visited1 = dfs(start_node, adj);

    // Build reversed graph
    std::map<size_t, std::vector<size_t>> reverse_adj;
    for (const Edge& e : edges) {
        reverse_adj[e.end].push_back(e.start);
        if (reverse_adj.find(e.start) == reverse_adj.end())
            reverse_adj[e.start] = {};
    }

    auto visited2 = dfs(start_node, reverse_adj);

    if (visited1.size() != nodes.size() || visited2.size() != nodes.size()) {
        std::cout << "Graph is not strongly connected.\n";
        return {};
    }

    // Hierholzer's algorithm
    std::map<size_t, size_t> edge_index;
    std::vector<size_t> circuit;
    std::vector<size_t> stack;

    stack.push_back(start_node);

    while (!stack.empty()) {
        size_t u = stack.back();
        auto& nbrs = adj[u];
        size_t& idx = edge_index[u];

        if (idx < nbrs.size()) {
            stack.push_back(nbrs[idx]);
            idx++;
        } else {
            circuit.push_back(u);
            stack.pop_back();
        }
    }

    if (circuit.size() != edges.size() + 1) {
        std::cout << "Eulerian circuit not found: unused edges may remain.\n";
        return {};
    }

    std::reverse(circuit.begin(), circuit.end());
    return circuit;
}
