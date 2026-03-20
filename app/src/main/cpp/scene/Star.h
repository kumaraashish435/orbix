#pragma once
#include <vector>
#include <GLES3/gl3.h>

class Star {
public:
    Star();
    void init();
    void draw(GLint positionLoc);

private:
    std::vector<float> vertices;
    GLuint VBO = 0;
};