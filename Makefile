CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -I/opt/homebrew/Cellar/fltk/1.4.5/include -D_LARGEFILE_SOURCE -D_LARGEFILE64_SOURCE -D_THREAD_SAFE -D_REENTRANT
LINKFLAGS = -L/opt/homebrew/Cellar/fltk/1.4.5/lib -lfltk -pthread -lpthread -framework Cocoa -weak_framework UniformTypeIdentifiers -weak_framework ScreenCaptureKit
RELEASE_FLAGS = -O3
DEBUG_FLAGS = -g3 -O0 -fsanitize=address,undefined
DEBUG = gdb
FILES = src/main.cpp src/linear_algebra.cpp src/ray.cpp src/render.cpp src/scene.cpp

main_release:
	mkdir -p build && $(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) $(LINKFLAGS) -o build/main $(FILES)

main_debug:
	mkdir -p build && $(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(LINKFLAGS) -o build/main $(FILES)

run:
	./build/main

debug:
	$(DEBUG) ./build/main

clean:
	rm ./build/* 2>/dev/null || true
