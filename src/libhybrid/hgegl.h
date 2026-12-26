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

extern int hgEglGetError(void);
extern int hgEglInitialize(EGLDisplay dpy, int *major, int *minor);
extern int hgEglGetConfigs(EGLDisplay dpy, EGLConfig *configs, int size, int *num);
extern int hgEglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, int attribute, int *value);
extern int hgEglChooseConfig(EGLDisplay dpy, const int *attribs, EGLConfig *configs, int size, int *num);
extern EGLSurface hgEglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const int *attribs);
extern int hgEglDestroySurface(EGLDisplay dpy, EGLSurface surface);
extern int hgEglBindAPI(int api);
extern EGLContext hgEglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share, const int *attribs);
extern EGLDisplay hgEglGetDisplay(void *native);
extern int hgEglDestroyContext(EGLDisplay dpy, EGLContext ctx);
extern int hgEglTerminate(EGLDisplay dpy);
extern int hgEglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx);
extern int hgEglWaitNative(int engine);
extern int hgEglSwapBuffers(EGLDisplay dpy, EGLSurface surface);
extern int hgEglReleaseThread(void);
extern EGLSurface hgEglCreateImageSurfaceHG(EGLDisplay dpy, void *buffer, EGLConfig config, const int *attribs);

#endif
