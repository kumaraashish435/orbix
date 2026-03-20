package com.kumar.orbix.ui.main

import android.content.Context
import android.opengl.GLSurfaceView
import com.kumar.orbix.MyRenderer

class MyGLView(context: Context) : GLSurfaceView(context) {

    private val renderer: MyRenderer

    init {
        setEGLContextClientVersion(3) // OpenGL ES 3.0

        renderer = MyRenderer()
        setRenderer(renderer)

        renderMode = RENDERMODE_CONTINUOUSLY
    }
}