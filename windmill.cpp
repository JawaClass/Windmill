#include <GLFW/glfw3.h>
#include <iostream>
#include "utils/blade.h"
#include "utils/reader.h"
#include "utils/timer.h"
#define READ_SPEED_INTERVAL_SECONDS 5

/* opens a window and uses legacy opengl to draw a windmill with 2 rotating blades.
    the speed of the rotation can be changed in speed.txt under ./utils and will be read 
    every <READ_SPEED_INTERVAL_SECONDS> seconds.
 */
int main() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Set GLFW error callback
    glfwSetErrorCallback([](int error, const char* description) { std::cerr << "Error: " << description << std::endl; });
    // Set GLFW to use OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // set COMPAT MODE for LEGACY OPENGL 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    // Create a windowed mode window and its OpenGL context
    GLFWwindow* window = glfwCreateWindow(800, 600, "Simple GLFW OpenGL Example", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Make the window's context current
    glfwMakeContextCurrent(window);

    // dont fille triangles
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // create 2 blades for the windmill and align them
    float vertices[6] = {
       -0.75f, -0.0f,
        0.0f,  0.1f,
        0.75f, -0.1f,
    };
    Blade blade(vertices);
    float vertices2[6] = {
       -0.75f, -0.0f,
        0.0f,  0.1f,
        0.75f, -0.1f,
    };
    Blade blade2(vertices2);
    blade2.turn(90);

    // read the initial speed
    int speed = readSpeed();

    // create a simple timer that timesout after <n> seconds
    Timer timer(READ_SPEED_INTERVAL_SECONDS);
    
    // Loop until the user closes the window
    while (!glfwWindowShouldClose(window)) {

        // read speed when timer is up and then reset timer to wait again
        if (timer.elapsed()) {
            speed = readSpeed();
            timer.reset();
        }
        // Rendering triangles start here
        glClear(GL_COLOR_BUFFER_BIT);

        // draw the feet of the windmill as a triangle
        glColor3f(0.4f, 0.4f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(-0.2f, -1.0f);
        glVertex2f(0.2f, -1.0f);
        glVertex2f(0.0f, 0.5f);
        glEnd();
        // draw and turn the blades of the windmill (as triangles)
        blade.draw();
        blade2.draw();
        blade.turn(speed);
        blade2.turn(speed);

        // Swap front and back buffers
        glfwSwapBuffers(window);
        // Poll for and process events
        glfwPollEvents();
    }

    // Terminate GLFW
    glfwTerminate();
    return 0;
}
 