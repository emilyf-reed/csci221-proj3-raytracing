How to use this ray-tracer:

1. Install C++ and its standard libraries. You will not need to install any other dependencies. If you need help doing this, you can find many helpful tutorials online.
2. Download the source code from this repo.
3. Open a terminal window and type 'make' (no quotes) to build the ray-tracer.
4. Then, type 'make run' to generate the standard scene, which will be presented in the form of a file ending in '.ppb'. You can click on this file to see the scene.
5. To make your own scenes, feel free to change the shapes or edit global scene properties in 'main.cpp'.
6. If you want to do something other than writing a ppb, you can use the return value of render(), which is a vector of colors that first increases in y coordinate (scanning downwards) before increasing in x coordinate (rightwards) at the end of a column. Information about the width and height of the image is available in renderer.get_width() and renderer.get_height().