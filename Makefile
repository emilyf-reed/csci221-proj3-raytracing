CXX = g++
CXXFLAGS = -std=c++20 -g3 -O0 -fsanitize=address,undefined -Wall -Wextra -Wpedantic
DEBUG = gdb

main:
	$(CXX) $(CXXFLAGS) -o build/main src/main.cpp src/linear_algebra.cpp

run:
	./main

debug:
	$(DEBUG) ./main

clean:
	rm ./main 2>/dev/null || true
