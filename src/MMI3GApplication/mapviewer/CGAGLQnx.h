#ifndef CGAGLQNX_H
#define CGAGLQNX_H

#include "../browser/gf.h"
#include "CGSceneryTileLists.h"
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLContext;
typedef void *EGLSurface;

enum { EGL_BACK_BUFFER = 0x3084 };

extern "C" {
int printf(const char *format, ...);
int *__get_errno_ptr();
int eglGetError();
int eglDestroySurface(EGLDisplay display, EGLSurface surface);
int eglBindTexImage(EGLDisplay display, EGLSurface surface, int buffer);
int eglDestroyContext(EGLDisplay display, EGLContext context);
int eglMakeCurrent(EGLDisplay display, EGLSurface draw, EGLSurface read, EGLContext context);
EGLSurface eglCreatePbufferSurface(EGLDisplay display, EGLConfig config, const int *attributes);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08082e60");
const char *gfErrorName(int error) __asm__("FUN_09259818");
const char *eglErrorName(int error) __asm__("FUN_092598bc");
void dumpGraphicState() __asm__("FUN_09259d64");

extern const char s_0982eb4c[] __asm__("s_0982eb4c");
extern const char s_0982eb70[] __asm__("s_0982eb70");
extern const char s_0982eb80[] __asm__("d_0982eb80");
extern const char s_0982ebc8[] __asm__("s_0982ebc8");

#define CHECK_GF(line, call, text)                                                                       \
    if (int error = call) {                                                                              \
        const char *name = gfErrorName(error);                                                           \
        CHBString message;                                                                               \
        message.format(s_0982ebc8, s_0982eb70, line, name, text, *__get_errno_ptr());                    \
        trace.error(message.c_str());                                                                    \
        hbErrorLog(0, 1, message.c_str());                                                               \
        printf(s_0982eb80, message.c_str());                                                             \
    }

#define REPORT_EGL_ERROR(line)                                                                           \
    {                                                                                                    \
        const char *name = eglErrorName(eglGetError());                                                  \
        CHBString message;                                                                               \
        message.format(s_0982eb4c, s_0982eb70, line, name);                                              \
        hbErrorLog(0, 1, message.c_str());                                                               \
        printf(s_0982eb80, message.c_str());                                                             \
        dumpGraphicState();                                                                              \
    }

class CGGMemTracker {
public:
    void freeEglSurface(EGLSurface surface) __asm__("FUN_08cf7a18");
    void freeSurface(gf_surface_t surface) __asm__("FUN_08cf7b2c");
};

extern CGGMemTracker memTracker __asm__("d_09d0b444");

class CGGRGraphicLocker {
public:
    static void lock() __asm__("FUN_08d0f6cc");
    static void unlock() __asm__("FUN_08d0f6e8");
};

class CGWindowId {
public:
    int surfaceId() const __asm__("FUN_080d2d24");
    int alphaSurfaceId() const __asm__("FUN_080d2d34");
    int isShared() const __asm__("FUN_080d2d44");
    int id() const __asm__("FUN_080d2c94");
};

class CGWindowSurface {
public:
    enum { NoWindow = 0x7fffffff };

    CGWindowSurface() __asm__("FUN_08d0676c");
    void set(int id, gf_surface_t surface, gf_surface_t alphaSurface, int isOwned) __asm__("FUN_08d06812");
    void setEglSurface(EGLSurface surface) __asm__("FUN_08d0682e");
    int id() const __asm__("FUN_08d0683e");
    gf_surface_t surface() const __asm__("FUN_08d0684e");
    gf_surface_t alphaSurface() const __asm__("FUN_08d0685e");
    EGLSurface eglSurface() const __asm__("FUN_08d0686e");
    int isOwned() const __asm__("FUN_08d0687e");

private:
    int m_id;
    gf_surface_t m_surface;
    gf_surface_t m_alphaSurface;
    EGLSurface m_eglSurface;
    int m_isOwned;
};

class CGSurfaceSize {
public:
    CGSurfaceSize(int width, int height) : m_width(width), m_height(height) {}
    ~CGSurfaceSize() {}
    CGSurfaceSize &operator=(const CGSurfaceSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }
    int width() const { return m_width; }
    int height() const { return m_height; }

private:
    int m_width;
    int m_height;
};

class CGSurface {
public:
    CGSurface() __asm__("FUN_08d0ddf4");

    CGSurfaceSize m_size;
    int m_8[4];
    CGSurfaceSize m_visibleSize;
    int m_32[4];
};

class CGSurfaceQnx : public CGSurface {
public:
    CGSurfaceQnx();
    int isReady() const;
    CGWindowSurface *windowSurface(int id);
    void releaseOldestWindow(EGLDisplay display);
    CGWindowSurface *createGFSurface(const CGWindowId &window, gf_dev_t device);
    void emptyWindowSurfaceCache(EGLDisplay display);
    void detachWindowSurface(EGLDisplay display, int isDestroyed);

    enum { WindowCount = 3 };

    CGWindowSurface *m_window;
    gf_surface_t m_gfSurface;
    gf_surface_t m_gfAlphaSurface;
    gf_context_t m_gfContext;
    gf_context_t m_gfAlphaContext;
    CGWindowSurface m_windows[WindowCount];
    EGLSurface m_eglSurface;
    EGLContext m_eglContext;
    int m_surfaceId;
    int m_140;
    int m_144;
    int m_148;
};

class CGAGLBase {
public:
    CGAGLBase() __asm__("FUN_08d0e4c8");
    virtual ~CGAGLBase();

protected:
    int m_4[11];
};

struct CGSurfacePair {
    CGSurfacePair() __asm__("FUN_08d06758");

    int m_0[2];
};

class CGAGLQnx : public CGAGLBase {
public:
    CGAGLQnx();
    virtual ~CGAGLQnx();
    void bindSurface(CGSurfaceQnx *surface);
    int initPBufferSurface(CGSurfaceQnx *surface, const CGSurfaceQnx *const shared);
    void cleanup(CGSurfaceQnx *surface);
    void blit(CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &position);
    void blit(CGSurfaceQnx *source, const CScreenRect &area, CGSurfaceQnx *target, const CScreenPoint &position);
    void makeUncurrent() __asm__("FUN_08d07e38");

private:
    static EGLConfig pbufferConfig() __asm__("FUN_08d07718");

    int m_48;
    int m_52;
    int m_56;
    EGLDisplay m_display;
    gf_dev_t m_device;
    CGSurfacePair m_surfaces;
    int m_76;
    int m_80[8];
};

#endif
