#include "Star.h"

Star::Star() {
    vertices = {
            0.0f,  0.0f,   // center
            0.2f,  0.2f,
            -0.2f, -0.2f
    };
}

void Star::init() {
    if (vertices.empty()) return;

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER,
                 vertices.size() * sizeof(float),
                 vertices.data(),
                 GL_STATIC_DRAW);
}

void Star::draw(GLint positionLoc) {
    if (VBO == 0 || positionLoc < 0) return;

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glEnableVertexAttribArray(positionLoc);
    glVertexAttribPointer(positionLoc, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glDrawArrays(GL_POINTS, 0, vertices.size() / 2);
}