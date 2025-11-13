CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

all: matrices

matrices: Lab11.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f matrices matrices.exe
