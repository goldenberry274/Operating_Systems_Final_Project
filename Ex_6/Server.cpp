#include "Graph.hpp"
#include "RandomGraph.hpp"
#include "GraphAlgorithms.hpp"
#include "AlgorithmFactory.hpp"
#include "vector_functions.hpp"

#include <iostream>
#include <exception>
#include <memory>
#include <signal.h>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define THREAD_POOL_SIZE 4


using namespace std;

mutex mtx;
condition_variable cv;
queue<int> client_queue;
bool shutdownServer = false;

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

void follower_thread(Graph*& g) {
    while (true) {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [] { return !client_queue.empty() || shutdownServer; });

        if (shutdownServer && client_queue.empty())
            return;

        int client_sock = client_queue.front();
        client_queue.pop();
        lock.unlock();

        char buffer[BUFFER_SIZE];

        while (true) {
            memset(buffer, 0, BUFFER_SIZE);
            int nbytes = recv(client_sock, buffer, sizeof(buffer), 0);
            if (nbytes <= 0) break;
            process_command(buffer, client_sock, g);
        }

        close(client_sock);
        if (g) delete g;
    }
}


int main(){
    cout << "Starting Leader-Follower Server...\n";
    Graph* g = nullptr;
    signal(SIGINT, handler);
    signal(SIGTERM, handler);
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9034);

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    vector<thread> thread_pool;
    for (int i = 0; i < THREAD_POOL_SIZE; ++i)
        thread_pool.emplace_back(follower_thread, ref(g));

    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) continue;

        {
            lock_guard<mutex> lock(mtx);
            client_queue.push(client_fd);
        }
        cv.notify_one();
    }

    shutdownServer = true;
    cv.notify_all();
    for (auto& t : thread_pool) t.join();
    close(server_fd);
    return 0;
}
