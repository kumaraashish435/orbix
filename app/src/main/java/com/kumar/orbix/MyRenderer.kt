package com.kumar.orbix

import android.opengl.GLES30
import android.opengl.GLSurfaceView
import javax.microedition.khronos.opengles.GL10
import javax.microedition.khronos.egl.EGLConfig

class MyRenderer : GLSurfaceView.Renderer {

    override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
        // Set background color (black)
        GLES30.glClearColor(0f, 0f, 0f, 1f)
    }

    override fun onDrawFrame(gl: GL10?) {
        // Clear screen
        GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT)
    }

    override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
        // Set viewport
        GLES30.glViewport(0, 0, width, height)
    }
}