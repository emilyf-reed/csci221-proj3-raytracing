CXX = g++
CXXFLAGS = -std=c++20 -g3 -O0 -fsanitize=address,undefined -Wall -Wextra -Wpedantic
DEBUG = gdb

main:
	mkdir -p build && $(CXX) $(CXXFLAGS) -o build/main src/main.cpp src/linear_algebra.cpp src/ppm.cpp src/ray.cpp src/render.cpp src/scene.cpp

run:
	./build/main

debug:
	$(DEBUG) ./build/main

clean:
	rm ./build/* 2>/dev/null || true
