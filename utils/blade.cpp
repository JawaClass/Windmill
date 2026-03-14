#include "blade.h"

Blade::Blade(float *vertices) {
    this->vertices = vertices;
}

void Blade::draw() {
    glColor3f(0.4f, 0.4f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(vertices[0], vertices[1]);
    glVertex2f(vertices[2], vertices[3]);
    glVertex2f(vertices[4], vertices[5]);
    glEnd();
}


void rotateVertices(float* vertices, int count, float angle) {
    // Convert angle to radians
    angle = angle * 3.14159f / 180.0f;

    // Compute sine and cosine of the angle
    float cosAngle = cos(angle);
    float sinAngle = sin(angle);

    // Apply rotation matrix to each vertex
    for (int i = 0; i < count; i += 2) {
        float x = vertices[i];
        float y = vertices[i + 1];

        vertices[i] = x * cosAngle - y * sinAngle;
        vertices[i + 1] = x * sinAngle + y * cosAngle;
    }
}


void Blade::turn(int speedMultiplier) {
    const int verticesSize = 6;
    // negating the angle so positive means clockwise and negative counter clockwise
    const int angle = 1 * -speedMultiplier;
    rotateVertices(this->vertices, verticesSize, angle);    
}