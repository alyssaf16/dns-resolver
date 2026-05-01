CXX = clang++
CXXFLAGS = -std=c++17 -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lldns

main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp $(LDFLAGS) -o main
