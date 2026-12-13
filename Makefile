# Build:  make        Run:  ./tdm   (Windows: tdm.exe)
# Without make:  g++ -std=c++17 -Wall -Isrc src/*.cpp src/*/*.cpp -o tdm
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
SRC = $(wildcard src/*.cpp src/*/*.cpp)

tdm: $(SRC) $(wildcard src/*/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o tdm

clean:
	rm -f tdm tdm.exe

.PHONY: clean
