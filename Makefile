CXX = g++
CXXFLAGS = -std=c++17 -I$(shell brew --prefix ldns)/include -I$(shell brew --prefix openssl)/include
LDFLAGS = -L$(shell brew --prefix ldns)/lib -L$(shell brew --prefix openssl)/lib -lldns -lssl -lcrypto

.PHONY: all clean

all: main

main: main.cpp resolver.cpp
	$(CXX) $(CXXFLAGS) main.cpp resolver.cpp $(LDFLAGS) -o main

clean:
	rm -f main