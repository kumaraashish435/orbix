package com.kumar.orbix

import android.content.Context
import android.opengl.GLSurfaceView

class MyGLView(context: Context) : GLSurfaceView(context) {

    private val renderer: MyRenderer

    init {
        setEGLContextClientVersion(3) // OpenGL ES 3.0

        renderer = MyRenderer()
        setRenderer(renderer)

        renderMode = RENDERMODE_CONTINUOUSLY
    }
}