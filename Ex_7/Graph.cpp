#include "Graph.hpp"
#include <cmath>
#include <algorithm>
#include <limits>
#include <functional>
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

std::vector<size_t> Graph::maxClique() {
    std::vector<size_t> result;
    std::map<size_t, std::set<size_t>> adj;
    for (const auto &e : edges) {
        adj[e.start].insert(e.end);
        adj[e.end].insert(e.start);
    }

    std::set<size_t> R, P(nodes.begin(), nodes.end()), X;

    std::function<void(std::set<size_t>, std::set<size_t>, std::set<size_t>)> bronKerbosch;
    bronKerbosch = [&](std::set<size_t> R, std::set<size_t> P, std::set<size_t> X) {
        if (P.empty() && X.empty()) {
            if (R.size() > result.size()) {
                result.assign(R.begin(), R.end());
            }
            return;
        }
        std::set<size_t> P_copy = P;
        for (auto v : P_copy) {
            std::set<size_t> newR = R;
            newR.insert(v);
            std::set<size_t> newP, newX;
            for (auto u : P) if (adj[v].count(u)) newP.insert(u);
            for (auto u : X) if (adj[v].count(u)) newX.insert(u);
            bronKerbosch(newR, newP, newX);
            P.erase(v);
            X.insert(v);
        }
    };

    bronKerbosch(R, P, X);
    return result;
}

size_t Graph::numberOfCliques() {
    std::map<size_t, std::set<size_t>> adj;
    for (const auto &e : edges) {
        adj[e.start].insert(e.end);
        adj[e.end].insert(e.start);
    }

    size_t count = 0;
    std::set<size_t> R, P(nodes.begin(), nodes.end()), X;

    std::function<void(std::set<size_t>, std::set<size_t>, std::set<size_t>)> bronKerbosch;
    bronKerbosch = [&](std::set<size_t> R, std::set<size_t> P, std::set<size_t> X) {
        if (P.empty() && X.empty()) {
            count++;
            return;
        }
        std::set<size_t> P_copy = P;
        for (auto v : P_copy) {
            std::set<size_t> newR = R; newR.insert(v);
            std::set<size_t> newP, newX;
            for (auto u : P) if (adj[v].count(u)) newP.insert(u);
            for (auto u : X) if (adj[v].count(u)) newX.insert(u);
            bronKerbosch(newR, newP, newX);
            P.erase(v);
            X.insert(v);
        }
    };

    bronKerbosch(R, P, X);
    return count;
}

std::vector<size_t> Graph::hamiltonCircuit() {
    if (nodes.empty()) return {};
    int n = nodes.size();
    std::map<size_t,int> nodeIdx;
    std::vector<size_t> idxToNode(n);
    int i=0;
    for (auto node : nodes) { nodeIdx[node]=i; idxToNode[i]=node; i++; }

    std::vector<std::vector<bool>> adj(n, std::vector<bool>(n,false));
    for (auto &e : edges) {
        int u=nodeIdx[e.start], v=nodeIdx[e.end];
        adj[u][v]=true; adj[v][u]=true;
    }

    int FULL = (1<<n) -1;
    std::vector<std::vector<int>> dp(1<<n, std::vector<int>(n,-1));
    std::vector<std::vector<int>> parent(1<<n, std::vector<int>(n,-1));

    for (int i=0;i<n;i++) dp[1<<i][i]=i;

    for (int mask=1;mask<=FULL;mask++){
        for (int u=0; u<n; u++){
            if (!(mask&(1<<u)) || dp[mask][u]==-1) continue;
            for (int v=0; v<n; v++){
                if (!(mask&(1<<v)) && adj[u][v]){
                    int next_mask = mask | (1<<v);
                    dp[next_mask][v] = u;
                    parent[next_mask][v] = u;
                }
            }
        }
    }

    int last=-1;
    for (int i=0;i<n;i++) if (dp[FULL][i]!=-1 && adj[i][0]) last=i;

    if (last==-1) return {}; // no Hamiltonian cycle

    std::vector<size_t> path(n+1);
    int mask=FULL;
    int u=last;
    for (int i=n-1;i>=0;i--){
        path[i]=idxToNode[u];
        int tmp = parent[mask][u];
        mask ^= (1<<u);
        u = tmp;
    }
    path[n]=path[0];
    return path;
}

std::vector<std::vector<size_t>> Graph::SCC() {
    std::map<size_t,std::vector<size_t>> adj;
    for (auto &e : edges) adj[e.start].push_back(e.end);

    std::map<size_t,int> index, lowlink;
    std::vector<std::vector<size_t>> result;
    std::vector<size_t> stack;
    std::set<size_t> onStack;
    int idx=0;

    std::function<void(size_t)> tarjan = [&](size_t v){
        index[v]=lowlink[v]=idx++;
        stack.push_back(v); onStack.insert(v);

        for (auto w : adj[v]){
            if (!index.count(w)){
                tarjan(w);
                lowlink[v]=std::min(lowlink[v],lowlink[w]);
            } else if (onStack.count(w)){
                lowlink[v]=std::min(lowlink[v], index[w]);
            }
        }

        if (lowlink[v]==index[v]){
            std::vector<size_t> component;
            size_t w;
            do{
                w=stack.back(); stack.pop_back(); onStack.erase(w);
                component.push_back(w);
            } while(w!=v);
            result.push_back(component);
        }
    };

    for (auto v : nodes) if (!index.count(v)) tarjan(v);

    return result;
}
