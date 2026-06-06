#include "Graph.hpp"
#include "RandomGraph.hpp"
#include "GraphAlgorithms.hpp"
#include "AlgorithmFactory.hpp"
#include "vector_functions.hpp"
#include "ActiveObject.hpp"

#include <iostream>
#include <exception>
#include <memory>
#include <string>
#include <cstring>
#include <sstream>
#include <signal.h>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

using namespace std;

void handler(int sig){
        exit(0);
}


void send_message(int client_sock, const string& msg) {
    send(client_sock, msg.c_str(), msg.length(), 0);
}

ActiveObject euler_worker;
ActiveObject max_clique_worker;
ActiveObject clique_worker;
ActiveObject hamilton_worker;
ActiveObject scc_worker;

void process_command(const string& command, int client_sock, Graph*& g){


	stringstream ss(command);
	string cmd;
    ss >> cmd;
    cout << "Command is: " << cmd << endl;

	if (cmd == "NEWGRAPH") {
        if (g) {
            delete g;
            g = nullptr;
            send_message(client_sock, "Previous graph was deleted!\n");
        }

        int n;
		ss >> n;
        g = new Graph(n);
        send_message(client_sock, "Graph was created!\n");
        return;
    }
    if (cmd == "RANDOM_GRAPH"){
        if (g) {
            delete g;
            g = nullptr;
            send_message(client_sock, "Previous graph was deleted!\n");
        }
		int n;
		float edge_prob;
		ss >> n >> edge_prob;
		g = new RandomGraph(n, edge_prob);
		send_message(client_sock, "New Random Graph was created!\n");
    	return;
    }
    if (cmd == "RANDOM_GRAPH_ERDOS-RENYL"){
    	if (g) {
            delete g;
            g = nullptr;
            send_message(client_sock, "Previous graph was deleted!\n");
        }

		int n, edge_num;
		float edge_prob;
		ss >> n >> edge_prob >> edge_num;
		g = new RandomGraph(n, edge_prob, edge_num);
		send_message(client_sock, "New Random Graph was created!\n");

		return;
    }


	if (cmd == "EULER"){
		euler_worker.submit([client_sock, &g]() {
			if (!g) {
				send_message(client_sock, "Graph doesn't exist.\n");
				return;
			}
			auto euler = g->eulerCircuit();
			send_message(client_sock, vector_to_string(euler) + "\n");
		});
		return;
	}

	if (cmd == "ADDEDGE"){

	  	if (!g){
		    send_message(client_sock, "Graph doesn't exist. Use NEWGRAPH <positive_integer> to create one.\n");
		    return;
	        }
		size_t start, finish;
		ss >> start >> finish;
		cout << "Start of edge: " << start << ". End of edge: " << finish << endl;
		if (g->addEdge(start, finish)){
		    send_message(client_sock, "Edge was added!\n");
		}
		else{
		    send_message(client_sock, "Edge couldn't be added!\n");
		}

		return;
	}

	if (cmd == "REMOVEEDGE"){
	  	if (!g){
		    send_message(client_sock, "Graph doesn't exist. Use NEWGRAPH <positive_integer> to create one.\n");
		    return;
	        }
                size_t start, finish;
                ss >> start >> finish;
                cout << "Start of edge: " << start << ". End of edge: " << finish << endl;


		if (g->removeEdge(start, finish)){
			send_message(client_sock, "Edge was removed!\n");
		}
		else{
			send_message(client_sock, "Edge couldn't be removed because it doesn't exist!\n");
		}
	        return;
	}

        if (cmd == "TOSTRING"){
			if (!g){
				send_message(client_sock, "Graph doesn't exist.\n");
				return;
	        }
	        string graph_as_string = g->to_string();

	        send_message(client_sock, graph_as_string);
			return;
        }
	if (cmd == "MAX_CLIQUE"){
                max_clique_worker.submit([client_sock, &g]() {
                        if (!g) {
                        send_message(client_sock, "Graph doesn't exist.\n");
                        return;
                        }
                vector<size_t> max_clique = g->maxClique();
                send_message(client_sock, vector_to_string(max_clique) + "\n");
                });
                return;

	}

        if (cmd == "NUMBER_OF_CLIQUES"){
                clique_worker.submit([client_sock, &g]() {
                        if (!g) {
                        send_message(client_sock, "Graph doesn't exist.\n");
                        return;
                        }
                size_t clique_number = g->numberOfCliques();
                send_message(client_sock, to_string(clique_number) + "\n");
                });
                return;

        }
        if (cmd == "SCC"){
                scc_worker.submit([client_sock, &g]() {
                        if (!g) {
                        send_message(client_sock, "Graph doesn't exist.\n");
                        return;
                        }
                vector<vector<size_t>> sccs = g->SCC();
		string message = "";
		for (int i = 0; i < sccs.size(); i++){
			message += vector_to_string(sccs[i]);
		}
                send_message(client_sock, message + "\n");
                });
                return;

        }

        if (cmd == "HAMILTON_CIRCUIT"){
                hamilton_worker.submit([client_sock, &g]() {
                        if (!g) {
                        send_message(client_sock, "Graph doesn't exist.\n");
                        return;
                        }
                vector<size_t> hamilton = g->hamiltonCircuit();
                send_message(client_sock, vector_to_string(hamilton) + "\n");
                });
                return;

        }

        send_message(client_sock, "Invalid command received.\n");
}



int main() {
    cout << "Starting ActiveObject Server...\n";
    Graph* g = nullptr;
    signal(SIGINT, handler);
    signal(SIGTERM, handler);
    // Create the server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        cerr << "Socket creation failed.\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9034);

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cerr << "Bind failed.\n";
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        cerr << "Listen failed.\n";
        close(server_fd);
        return 1;
    }

    cout << "Server listening on port 9034...\n";

    // Accept loop
    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            cerr << "Accept failed.\n";
            continue;
        }

        // Handle client in a worker thread (doesn't block the accept loop)
		std::thread([client_fd, &g]() {
		char buffer[BUFFER_SIZE] = {0};
		while (true) {
			int bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
			if (bytes_read > 0) {
				buffer[bytes_read] = '\0';
				std::string command(buffer, bytes_read);
				std::cout << "Received command: " << command << std::endl;

				process_command(command, client_fd, g);
			} else {
				std::cerr << "Client disconnected or error reading.\n";
				close(client_fd);
				break;
			}
		}
		}).detach();
	}
    close(server_fd);
    return 0;
}
