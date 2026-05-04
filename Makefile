CXX = g++
CXXFLAGS = -std=c++17
LDFLAGS = -lldns

.PHONY: all clean

all: main

main: main.cpp resolver.cpp
	$(CXX) $(CXXFLAGS) main.cpp resolver.cpp $(LDFLAGS) -o main

clean:
	rm -f main