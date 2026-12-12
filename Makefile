CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: autocomplete run_tests

autocomplete: main.cpp trie.cpp trie.hpp
	$(CXX) $(CXXFLAGS) -o autocomplete main.cpp trie.cpp

run_tests: tests.cpp trie.cpp trie.hpp
	$(CXX) $(CXXFLAGS) -o run_tests tests.cpp trie.cpp

test: run_tests
	./run_tests

clean:
	rm -f autocomplete run_tests *.o
