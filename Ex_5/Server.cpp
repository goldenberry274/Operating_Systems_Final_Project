#include "Graph.hpp"
#include "GraphAlgorithms.hpp"
#include "AlgorithmFactory.hpp"
#include "vector_functions.hpp"
#include <iostream>
#include <exception>
#include <memory>
#include <string>
#include <cstring>
#include <signal.h>
#include <sstream>
#include <vector>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/select.h>

#define BUFFER_SIZE 1024

using namespace std;

void handler(int sig){
	exit(0);
}
void send_message(int client_sock, const string& msg) {
    send(client_sock, msg.c_str(), msg.length(), 0);
}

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
    
 
	if (cmd == "EULER"){	
		if (!g){
		    send_message(client_sock, "Graph doesn't exist.\n");
		    return;
	        }
	        vector<size_t> euler = g->eulerCircuit();
	        string result = vector_to_string(euler);
	        
		send_message(client_sock, result);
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

	if (cmd == "MAX_CLIQUE" || cmd == "SCC" || cmd == "HAMILTON_CIRCUIT" || cmd == "NUMBER_OF_CLIQUES"){
		if (!g){
			send_message(client_sock, "Couldn't perform the algorithm on the graph because it doesn't exists");
			return;
		}

		try{
			unique_ptr<GraphAlgorithms> algorithm = AlgorithmFactory::create_algorithm(cmd);
			string message = algorithm->run(g) + "\n";
			
			send_message(client_sock, message);

		}catch(const exception& e){
			 send_message(client_sock, string("Error: ") + e.what());
		
		}
		return;
		
	}
        send_message(client_sock, "Invalid command received.\n");
}
int main(){
	cout << "Starting server of graph and Euler circuit..." << endl;
	signal(SIGINT, handler);
        signal(SIGTERM, handler);
	Graph* g = nullptr;
        int port = 9034;
        int server_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (server_sock < 0) {
            perror("Socket creation failed");
            return 1;
        }

        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(port);

        if (bind(server_sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("Bind failed");
            return 1;
        }

        if (listen(server_sock, 5) < 0) {
            perror("Listen failed");
            return 1;
        }

        cout << "Server listening on port " << port << endl;

        fd_set master_set, read_fds;
        int fdmax = server_sock;
        FD_ZERO(&master_set);
        FD_SET(server_sock, &master_set);
	
	while(true){
              read_fds = master_set;

              if (select(fdmax + 1, &read_fds, nullptr, nullptr, nullptr) == -1) {
                  perror("select");
                  exit(4);
              }

            for (int i = 0; i <= fdmax; ++i) {
                if (FD_ISSET(i, &read_fds)) {
                    if (i == server_sock) {
                        int newfd = accept(server_sock, nullptr, nullptr);
                        if (newfd == -1) {
                            perror("accept");
                        } else {
                            FD_SET(newfd, &master_set);
                            if (newfd > fdmax) fdmax = newfd;
                            cout << "New connection accepted (fd=" << newfd << ")" << endl;
                        }
                    } else {
                        char buffer[BUFFER_SIZE];
                        memset(buffer, 0, BUFFER_SIZE);
                        int nbytes = recv(i, buffer, sizeof(buffer), 0);
                        if (nbytes <= 0) {
                            close(i);
                            FD_CLR(i, &master_set);
                            cout << "Connection closed (fd=" << i << ")" << endl;
                        } else {
                            string cmd(buffer);
                            process_command(cmd, i, g);
                        }
                    }
                }
            }
        }        
        
	close(server_sock);
	return 0;


}
