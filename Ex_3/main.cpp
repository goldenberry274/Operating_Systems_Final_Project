#include "RandomGraph.hpp"
#include <iostream>
#include <cstdlib>
#include <cstring>

void print_usage() {
    std::cout << "Usage:\n"
              << "  ./Main -n <num_vertices> -p <probability> [-e <num_edges>]\n"
              << "  -n   Number of vertices (required)\n"
              << "  -p   Probability of edge creation (0.0 - 1.0) (required)\n"
              << "  -e   Maximum number of edges (optional)\n";
}

int main(int argc, char* argv[]) {
    int num_vertices = -1;
    float probability = -1.0f;
    int num_edges = -1;

    // Parse arguments
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            num_vertices = std::atoi(argv[++i]);
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            probability = std::atof(argv[++i]);
        } else if (strcmp(argv[i], "-e") == 0 && i + 1 < argc) {
            num_edges = std::atoi(argv[++i]);
        } else {
            std::cerr << "Unknown or incomplete argument: " << argv[i] << "\n";
            print_usage();
            return 1;
        }
    }

    // Validate required arguments
    if (num_vertices <= 0 || probability < 0.0f || probability > 1.0f) {
        std::cerr << "Error: Invalid or missing required arguments.\n";
        print_usage();
        return 1;
    }

    try {
        RandomGraph g = (num_edges == -1)
            ? RandomGraph(num_vertices, probability)
            : RandomGraph(num_vertices, probability, num_edges);

        std::cout << "Generated Graph:\n";
        g.print();

        std::cout << "\nEuler Circuit:\n";
        std::vector<size_t> circuit = g.eulerCircuit();
        if (!circuit.empty()) {
            for (size_t node : circuit)
                std::cout << node << "->";
            std::cout << std::endl;
        } else {
            std::cout << "No Euler circuit exists in the graph.\n";
        }

    } catch (const char* err) {
        std::cerr << "Error: " << err << "\n";
        return 1;
    }

    return 0;
}

