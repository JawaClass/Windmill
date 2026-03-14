#ifndef BLADE_H
#define BLADE_H

#include <cmath>
#include <GLFW/glfw3.h>


class Blade {

public:
    float *vertices; /* a blade gets drawn as a triangle and consists of 3 vertices (6 floats) */
    Blade(float *vertices);
    void draw(); /* draws the blade as triangle*/
    void turn(int speedMultiplier); /* turns the vertices clock wise by positive multiplier */
};

#endif
