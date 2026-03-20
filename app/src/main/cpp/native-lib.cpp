#include <jni.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include "scene/Star.h"

#define LOG_TAG "OrbixNative"
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// =====================
// GLOBALS (ONLY HERE)
// =====================
GLuint program = 0;
GLint positionLoc = -1;
Star star;

// =====================
// SHADERS
// =====================
const char* vertexShaderSrc = R"(#version 300 es
in vec2 position;

void main() {
    gl_Position = vec4(position, 0.0, 1.0);
    gl_PointSize = 32.0;
}
)";

const char* fragmentShaderSrc = R"(#version 300 es
precision mediump float;

out vec4 color;

void main() {
    color = vec4(1.0, 1.0, 1.0, 1.0);
}
)";

// =====================
// SHADER HELPER
// =====================
GLuint createShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint logLength;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            char* log = new char[logLength];
            glGetShaderInfoLog(shader, logLength, nullptr, log);
            LOGE("Shader compile error: %s", log);
            delete[] log;
        }
        return 0;
    }

    return shader;
}

// =====================
// INIT
// =====================
extern "C"
JNIEXPORT void JNICALL
Java_com_kumar_orbix_NativeLib_init(JNIEnv*, jobject) {

    glClearColor(0.0f, 0.0f, 0.1f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLuint vs = createShader(GL_VERTEX_SHADER, vertexShaderSrc);
    GLuint fs = createShader(GL_FRAGMENT_SHADER, fragmentShaderSrc);

    if (vs == 0 || fs == 0) {
        LOGE("Failed to create shaders: vs=%d, fs=%d", vs, fs);
        return;
    }

    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        GLint logLength;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            char* log = new char[logLength];
            glGetProgramInfoLog(program, logLength, nullptr, log);
            LOGE("Program link error: %s", log);
            delete[] log;
        }
        program = 0;
        return;
    }

    positionLoc = glGetAttribLocation(program, "position");

    if (positionLoc < 0) {
        LOGE("Failed to get attribute location for 'position'");
        program = 0;
        return;
    }

    star.init();
}

// =====================
// RENDER
// =====================
extern "C"
JNIEXPORT void JNICALL
Java_com_kumar_orbix_NativeLib_render(JNIEnv*, jobject) {

    if (program == 0 || positionLoc < 0) {
        // Clear anyway to avoid flickering old buffers if initialization failed
        glClear(GL_COLOR_BUFFER_BIT);
        return;
    }

    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(program);

    star.draw(positionLoc);
}

// =====================
// RESIZE
// =====================
extern "C"
JNIEXPORT void JNICALL
Java_com_kumar_orbix_NativeLib_resize(JNIEnv*, jobject, jint width, jint height) {
    glViewport(0, 0, width, height);
}