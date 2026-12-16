#include "linear_algebra.hpp"
#include "ray.hpp"
#include "render.hpp"
#include "scene.hpp"
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Value_Input.H>
#include <FL/fl_callback_macros.H>
#include <iostream>




void quikRender(Scene& scene){
    for (Shape shape : scene.get_shapes()){
        std::cout << "O" << std::endl;
    }
    Renderer erender{scene};
    erender.render();
    erender.write_to_file("bonus.ppm");
}

void adjust_sphere(Scene& scene, Fl_Value_Input** inputs){
    double x = inputs[0]->value();
    double y = inputs[1]->value();
    double z = inputs[2]->value();
    double r = inputs[3]->value();
    Shape newshape = Shape{Sphere{Vec3{x, y, z}, r}, Material{Vec3{255,0,0}, 0.3}};
    scene.add_shape(newshape);
}

void adjust_plane(Scene& scene, Fl_Value_Input** inputs){
    double x = inputs[0]->value();
    double y = inputs[1]->value();
    double z = inputs[2]->value();
    double xn = inputs[3]->value();
    double yn = inputs[4]->value();
    double zn = inputs[5]->value();
    Shape newshape = Shape{Plane{Vec3{x, y, z}, Vec3{xn,yn,zn}}, Material{Vec3{255,0,0}, 0.3}};
    scene.add_shape(newshape);
}


int main(int argc, char** argv) {

        Scene scene{};
        // general window attributes
        Fl_Window *window = new Fl_Window(800, 400);
        Fl_Box *title = new Fl_Box(250, 0, 300, 100, "Welcome to our ray tracer!");
        title->box(FL_NO_BOX);
        title->labelfont(FL_BOLD + FL_ITALIC);
        title->labelsize(36);
        title->labeltype(FL_SHADOW_LABEL);
        Fl_Button *submit = new Fl_Button(250, 345, 300, 40, "Generate my scene");
        FL_FUNCTION_CALLBACK_1(submit, quikRender, Scene&, scene);
        submit->labelsize(20);

        // sphere section
        Fl_Box *spheres = new Fl_Box(25, 75, 350, 250, "Add new sphere:");
        spheres->box(FL_UP_BOX);
        spheres->labelsize(20);
        spheres->align(FL_ALIGN_TOP + FL_ALIGN_INSIDE);
        Fl_Value_Input *inputs1 = new Fl_Value_Input(175, 110, 50, 25, "X-value:");
        inputs1->labelsize(16);

        Fl_Value_Input *inputs2 = new Fl_Value_Input(175, 150, 50, 25, "Y-value:");
        inputs2->labelsize(16);

        Fl_Value_Input *inputs3 = new Fl_Value_Input(175, 190, 50, 25, "Z-value:");
        inputs3->labelsize(16);

        Fl_Value_Input *inputs4 = new Fl_Value_Input(175, 230, 50, 25, "Radius:");
        inputs4->labelsize(16);

        Fl_Button *add_sphere = new Fl_Button(125, 275, 150, 25, "Add this sphere");
        add_sphere->labelsize(16);
        Fl_Value_Input* inputs[] = {inputs1, inputs2, inputs3, inputs4};
        FL_FUNCTION_CALLBACK_2(add_sphere, adjust_sphere, Scene&, scene, Fl_Value_Input**, inputs);


        // plane section

        Fl_Box *planes = new Fl_Box(425, 75, 350, 250, "Add new plane:");
        planes->box(FL_UP_BOX);
        planes->labelsize(20);
        planes->align(FL_ALIGN_TOP + FL_ALIGN_INSIDE);
        Fl_Value_Input *inputp1 = new Fl_Value_Input(500, 110, 50, 25, "X-value:");


        Fl_Value_Input *inputp2 = new Fl_Value_Input(500, 150, 50, 25, "Y-value:");


        Fl_Value_Input *inputp3 = new Fl_Value_Input(500, 190, 50, 25, "Z-value:");


        Fl_Value_Input *inputp4 = new Fl_Value_Input(650,110, 50, 25, "Normal X:");


        Fl_Value_Input *inputp5 = new Fl_Value_Input(650, 150, 50, 25, "Normal Y:");

        Fl_Value_Input *inputp6 = new Fl_Value_Input(650, 190, 50, 25, "Normal Z:");


        Fl_Button *add_plane = new Fl_Button(525, 275, 150, 25, "Add this plane");
        add_plane->labelsize(16);
        Fl_Value_Input* inputp[] = {inputp1, inputp2, inputp3, inputp4, inputp5, inputp6};
        FL_FUNCTION_CALLBACK_2(add_sphere, adjust_sphere, Scene&, scene, Fl_Value_Input**, inputs);

        window->end();
        window->show(argc,argv);

    Scene scene2{};
    scene2.add_shape(Shape{
        Plane{Vec3{0,0,0}, Vec3{0,0,1}},
        Material{Vec3{255,255,255}, 0}
    });
    scene2.add_shape(Shape{
        Sphere{Vec3{0.25, 0.45,0.4}, 0.4},
        Material{Vec3{255,0,0}, 0.3}
    });
    scene2.add_shape(Shape{
        Sphere{Vec3{1,1,0.25}, 0.25},
        Material{Vec3{0,255,0}, 0}
    });
    scene2.add_shape(Shape{
        Sphere{Vec3{0.8,0.3,0.15}, 0.1},
        Material{Vec3{0,0,255}, 0.7}
    });
    // additional properties can be found in scene.hpp
    scene2.background_color = Vec3{100, 100, 200};

    Renderer render{scene2};
    render.render();
    render.write_to_file("out.ppm");

    return Fl::run();
}
