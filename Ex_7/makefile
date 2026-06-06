CXX = g++
CXXFLAGS = -Wall -g

SRV_SRC = Graph.cpp RandomGraph.cpp Server.cpp
CLI_SRC = Graph.cpp Client.cpp
SERVER = Server
CLIENT = Client

all: $(SERVER) $(CLIENT)

$(SERVER): $(SRV_SRC)
	$(CXX) $(CXXFLAGS) $(SRV_SRC) -o $(SERVER) -pg

$(CLIENT): $(CLI_SRC)
	$(CXX) $(CXXFLAGS) $(CLI_SRC) -o $(CLIENT) -pg

clean: 
	rm -f $(CLIENT) $(SERVER)
