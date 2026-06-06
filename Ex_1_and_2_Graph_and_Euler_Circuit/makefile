CXX = g++
CXXFLAGS = -Wall -g

SRC = Graph.cpp main.cpp
DST = Main

all: $(DST)

$(DST): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(DST) -pg

clean: 
	rm -f $(DST)
