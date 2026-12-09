CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic
RELEASE_FLAGS = -O3
DEBUG_FLAGS = -g3 -O0 -fsanitize=address,undefined
DEBUG = gdb
FILES = src/main.cpp src/linear_algebra.cpp src/ppm.cpp src/ray.cpp src/render.cpp src/scene.cpp

main_release:
	mkdir -p build && $(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) -o build/main $(FILES)

main_debug:
	mkdir -p build && $(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) -o build/main $(FILES)

run:
	./build/main

debug:
	$(DEBUG) ./build/main

clean:
	rm ./build/* 2>/dev/null || true
