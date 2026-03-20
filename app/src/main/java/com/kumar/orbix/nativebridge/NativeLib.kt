package com.kumar.orbix

object NativeLib {
    init {
        System.loadLibrary("orbix")
    }

    external fun init()
    external fun render()
    external fun resize(width: Int, height: Int)
}