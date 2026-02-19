CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: stats2 rhymes

stats2: stats2.cpp
	$(CXX) $(CXXFLAGS) stats2.cpp -o stats2

rhymes: rhymes.cpp
	$(CXX) $(CXXFLAGS) rhymes.cpp -o rhymes

clean:
	rm -f stats2 rhymes