CXX = g++
CXXFLAGS = -std=c++20 -g3 -O0 -fsanitize=address,undefined -Wall -Wextra -Wpedantic
DEBUG = gdb

main:
	mkdir -p build && $(CXX) $(CXXFLAGS) -o build/main src/main.cpp src/linear_algebra.cpp src/shapes.cpp src/renderingandcollision.cpp

run:
	./build/main

debug:
	$(DEBUG) ./build/main

clean:
	rm ./build/* 2>/dev/null || true
