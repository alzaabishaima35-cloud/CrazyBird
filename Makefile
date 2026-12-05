CXX = clang++
CXXFLAGS = -std=c++17 -I/opt/homebrew/include
LIBS = -L/opt/homebrew/lib -lraylib

all: Stage1 Stage2

Stage1: Stage1.cpp
	$(CXX) $(CXXFLAGS) Stage1.cpp $(LIBS) -o Stage1

Stage2: Stage2.cpp
	$(CXX) $(CXXFLAGS) Stage2.cpp $(LIBS) -o Stage2

clean:
	rm -f Stage1 Stage2f