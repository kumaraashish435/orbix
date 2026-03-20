package com.kumar.orbix

import android.opengl.GLSurfaceView
import javax.microedition.khronos.opengles.GL10
import javax.microedition.khronos.egl.EGLConfig

class MyRenderer : GLSurfaceView.Renderer {

    override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
        NativeLib.init()
    }

    override fun onDrawFrame(gl: GL10?) {
        NativeLib.render()
    }

    override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
        NativeLib.resize(width, height)
    }
}