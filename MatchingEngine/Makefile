CXX      := g++
CXXFLAGS := -std=c++20 -Wall
SRCS     := Orderbook.cpp

all: orderbook benchmark server

orderbook: main.cpp $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

benchmark: benchmark.cpp $(SRCS)
	$(CXX) $(CXXFLAGS) -O2 -o $@ $^

server: server_main.cpp TCPServer.cpp $(SRCS)
	$(CXX) $(CXXFLAGS) -O2 -o $@ $^

clean:
	rm -f orderbook benchmark server
