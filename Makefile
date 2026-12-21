CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wconversion -O2
SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)

huff: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

clean:
	rm -f huff

.PHONY: clean
