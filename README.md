How to use this ray-tracer:

1. Install a C++ compiler, like `g++`, or use one provided by your operating system. If you need help doing this, you can find many helpful tutorials online. If you are using a compiler that isn't `g++`, you might need to alias `g++` to your compiler (like MacOS does), or set the environment variable `CXX` to the path of your C++ compiler.
2. Download the source code from this repo, by using the green Code button -> Download ZIP, or by running `git clone https://github.com/emilyf-reed/csci221-proj3-raytracing.git` and entering the `csci221-proj3-raytracing` directory.
3. Open a terminal window and type `make` to build the ray-tracer (or `CXX=/path/to/compiler make` if you're using a different compiler).
4. Then, type `make run`, which by default will generate an example scene and write it to the file `out.ppm`. You may be able to open this file with your image viewer, or use a program like `imagemagick` to view it or convert it to a different format.
5. To make your own scenes, you can edit `main.cpp` to construct and position different shapes and change the global properties of the scene like the resolution, camera position, and background color.
6. If you want to do something other than writing a ppm, you can use the return value of render(), which is a vector of colors that first increases in y coordinate (scanning downwards) before increasing in x coordinate (rightwards) at the end of a column. Information about the width and height of the image is available in renderer.get_width() and renderer.get_height().

If you are using MacOS, there is also a GUI available on the `gui` branch. See the instructions in the README on that branch if you would like to use it.