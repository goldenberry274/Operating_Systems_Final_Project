#include "Graph.hpp"
#include <cstdlib>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./Main <positive_graph_size>" << endl;
        return 0;
    }

    int size = atoi(argv[1]);  // fix: use argv[1], not argv[2]
    if (size <= 0) {
        cout << "Please provide a positive graph size." << endl;
        return 0;
    }

    Graph g(size);

    cout << "Edge input loop. Enter -1 at any point to quit." << endl;

    while (true) {
        int start, end;

        cout << "Enter start of edge: ";
        cin >> start;
        if (start == -1)
            break;

        cout << "Enter end of edge: ";
        cin >> end;
        if (end == -1)
            break;

        g.addEdge(static_cast<size_t>(start), static_cast<size_t>(end));
    }

    cout << "\nGraph structure:\n";
    g.print();

    cout << "\nEuler Circuit:\n";
    vector<size_t> circuit = g.eulerCircuit();

    if (!circuit.empty()) {
        for (size_t node : circuit) {
            cout << node << "-> ";
        }
        cout << endl;
    } else {
        cout << "No Euler circuit exists in the graph.\n";
    }

    return 0;
}

