CXX = g++
CXXFLAGS = -std=c++17
LDFLAGS = -lldns

main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp resolver.cpp $(LDFLAGS) -o main

clean:
	rm -f main