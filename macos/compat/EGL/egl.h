// EGL entry points used by src/switch/, mapped to an SDL2 window with an OpenGL core context.
#pragma once
#include <stdint.h>
#include "switch/display/native_window.h"
typedef void* EGLDisplay; typedef void* EGLSurface; typedef void* EGLContext; typedef void* EGLConfig;
typedef int32_t EGLint; typedef unsigned int EGLBoolean; typedef unsigned int EGLenum;
typedef NWindow* EGLNativeWindowType;
typedef void (*EGLProc)(void);
#define EGL_NO_DISPLAY ((EGLDisplay)0)
#define EGL_NO_SURFACE ((EGLSurface)0)
#define EGL_NO_CONTEXT ((EGLContext)0)
#define EGL_DEFAULT_DISPLAY ((void*)0)
#define EGL_OPENGL_API 0x30A2
#define EGL_OPENGL_BIT 0x0008
#define EGL_WINDOW_BIT 0x0004
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_SURFACE_TYPE 0x3033
#define EGL_RED_SIZE 0x3024
#define EGL_GREEN_SIZE 0x3023
#define EGL_BLUE_SIZE 0x3022
#define EGL_ALPHA_SIZE 0x3021
#define EGL_NONE 0x3038
#ifdef __cplusplus
extern "C" {
#endif
EGLDisplay eglGetDisplay(void* id);
EGLBoolean eglInitialize(EGLDisplay d, EGLint* major, EGLint* minor);
EGLBoolean eglBindAPI(EGLenum api);
EGLBoolean eglChooseConfig(EGLDisplay d, const EGLint* attr, EGLConfig* cfg, EGLint size, EGLint* num);
EGLSurface eglCreateWindowSurface(EGLDisplay d, EGLConfig c, EGLNativeWindowType w, const EGLint* attr);
EGLContext eglCreateContext(EGLDisplay d, EGLConfig c, EGLContext share, const EGLint* attr);
EGLBoolean eglMakeCurrent(EGLDisplay d, EGLSurface draw, EGLSurface read, EGLContext ctx);
EGLBoolean eglSwapInterval(EGLDisplay d, EGLint interval);
EGLBoolean eglSwapBuffers(EGLDisplay d, EGLSurface s);
EGLBoolean eglDestroyContext(EGLDisplay d, EGLContext c);
EGLBoolean eglDestroySurface(EGLDisplay d, EGLSurface s);
EGLBoolean eglTerminate(EGLDisplay d);
EGLProc eglGetProcAddress(const char* name);
#ifdef __cplusplus
}
#endif
