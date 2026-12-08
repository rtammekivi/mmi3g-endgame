#ifndef HGEGL_H
#define HGEGL_H

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLSurface;
typedef void *EGLContext;

#define EGL_SUCCESS 0x3000
#define EGL_BAD_ALLOC 0x3003
#define EGL_ALPHA_SIZE 0x3021
#define EGL_BLUE_SIZE 0x3022
#define EGL_GREEN_SIZE 0x3023
#define EGL_RED_SIZE 0x3024
#define EGL_SURFACE_TYPE 0x3033
#define EGL_NONE 0x3038
#define EGL_LUMINANCE_SIZE 0x303d
#define EGL_COLOR_BUFFER_TYPE 0x303f
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_HEIGHT 0x3056
#define EGL_WIDTH 0x3057
#define EGL_CORE_NATIVE_ENGINE 0x305b
#define EGL_VG_ALPHA_FORMAT 0x3088
#define EGL_VG_ALPHA_FORMAT_NONPRE 0x308b
#define EGL_VG_ALPHA_FORMAT_PRE 0x308c
#define EGL_RGB_BUFFER 0x308e
#define EGL_LUMINANCE_BUFFER 0x308f
#define EGL_OPENVG_API 0x30a1
#define EGL_PBUFFER_BIT 1
#define EGL_OPENVG_BIT 2

#define EGL_IMAGE_STRIDE_HG 0x4105
#define EGL_IMAGE_SHIFT_R_HG 0x4100
#define EGL_IMAGE_SHIFT_G_HG 0x4101
#define EGL_IMAGE_SHIFT_B_HG 0x4102
#define EGL_IMAGE_SHIFT_A_HG 0x4103

extern int eglGetError(void) __asm__("FUN_0001e774");
extern int eglInitialize(EGLDisplay dpy, int *major, int *minor) __asm__("FUN_0001e7f0");
extern int eglGetConfigs(EGLDisplay dpy, EGLConfig *configs, int size, int *num) __asm__("FUN_0001e97c");
extern int eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, int attribute, int *value) __asm__("FUN_0001eab4");
extern int eglChooseConfig(EGLDisplay dpy, const int *attribs, EGLConfig *configs, int size, int *num)
    __asm__("FUN_0001ecac");
extern EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const int *attribs)
    __asm__("FUN_0001f194");
extern int eglDestroySurface(EGLDisplay dpy, EGLSurface surface) __asm__("FUN_0001fb20");
extern int eglBindAPI(int api) __asm__("FUN_0001fc70");
extern EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share, const int *attribs)
    __asm__("FUN_0001fd6c");
extern EGLDisplay eglGetDisplay(void *native) __asm__("FUN_000202e0");
extern int eglDestroyContext(EGLDisplay dpy, EGLContext ctx) __asm__("FUN_00020354");
extern int eglTerminate(EGLDisplay dpy) __asm__("FUN_0002049c");
extern int eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) __asm__("FUN_000207ec");
extern int eglWaitNative(int engine) __asm__("FUN_00021464");
extern int eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) __asm__("FUN_000214d8");
extern int eglReleaseThread(void) __asm__("FUN_00021750");
extern EGLSurface eglCreateImageSurfaceHG(EGLDisplay dpy, void *buffer, EGLConfig config, const int *attribs)
    __asm__("FUN_00021b50");

#endif
