#include <iostream>
#include <string>
#include <cstring>
#include <signal.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define BEEJ_PORT 9034

using namespace std;

void handler(int sig){
        exit(0);
}

int connect_to_server(const string& hostname, int port) {
    int sockfd;
    struct addrinfo hints{}, *res, *p;
    string port_str = to_string(port);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;       // Allow IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;   // TCP

    int status = getaddrinfo(hostname.c_str(), port_str.c_str(), &hints, &res);
    if (status != 0) {
        cerr << "getaddrinfo error: " << gai_strerror(status) << endl;
        exit(1);
    }

    for (p = res; p != nullptr; p = p->ai_next) {
        sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sockfd < 0) continue;

        if (connect(sockfd, p->ai_addr, p->ai_addrlen) == 0) {
            break;  // Success
        }

        close(sockfd);
    }

    if (p == nullptr) {
        cerr << "ERROR: Could not connect to server\n";
        freeaddrinfo(res);
        exit(1);
    }

    freeaddrinfo(res);
    return sockfd;
}

void interact_with_server(int sockfd) {
    string input;
    char buffer[BUFFER_SIZE];

    cout << "Connected to server\n";
    cout << "Available commands:\nNEWGRAPH <positive_number>- creates new graph with the numbers entered.\nADDEDGE <start> <finish>- adds the edge to the graph.\nREMOVEEDGE <start> <finish> - removes the edge from the graph.\nEULER - Get a Euler circuit if one exists or get shown that one doesn't.\nTOSTRING - get the graph as a string\nMAX_CLIQUE - get the clique with the highest number of nodes.\nSCC - get strongly connected components.\nHAMILTON_CIRCUIT - finds a hamilton circuit within the graph.\nNUMBER_OF_CLIQUES - returns the number of cliques in the graph.\n";


    while (true) {
        cout << "> ";
        getline(cin, input);

        if (input == "Quit") break;

        if (send(sockfd, input.c_str(), input.length(), 0) < 0) {
            perror("ERROR writing to socket");
            break;
        }

        memset(buffer, 0, BUFFER_SIZE);
        int n = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
        if (n <= 0) {
            cout << "Connection closed by server.\n";
            break;
        }

        cout << "[Server] " << buffer;
    }
}

int main(){
    string hostname = "127.0.0.1";
    signal(SIGINT, handler);
    signal(SIGTERM, handler);
    int port = 9034;
    int sockfd = connect_to_server(hostname, port);
    interact_with_server(sockfd);
    close(sockfd);

    return 0;
}
