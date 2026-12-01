#ifndef HGEGLI_H
#define HGEGLI_H

#include "hgegl.h"
#include "vgi.h"

#define EGL_NOT_INITIALIZED 0x3001
#define EGL_BAD_ATTRIBUTE 0x3004
#define EGL_BAD_CONFIG 0x3005
#define EGL_BAD_DISPLAY 0x3008
#define EGL_BAD_PARAMETER 0x300c
#define EGL_BAD_SURFACE 0x300d
#define EGL_BUFFER_SIZE 0x3020
#define EGL_MAX_PBUFFER_HEIGHT 0x302a
#define EGL_MAX_PBUFFER_PIXELS 0x302b
#define EGL_MAX_PBUFFER_WIDTH 0x302c
#define EGL_MIN_SWAP_INTERVAL 0x303b
#define EGL_MAX_SWAP_INTERVAL 0x303c
#define EGL_OPENGL_ES_API 0x30a0

typedef struct HGEGLRef {
    short count;
    char dead;
} HGEGLRef;

typedef struct HGEGLLock {
    int mutex;
    HGEGLRef ref;
    int unk08;
} HGEGLLock;

typedef struct HGEGLState HGEGLState;

typedef struct HGEGLThread {
    int error;
    int api;
    int unk08[6];
    HGEGLState *state;
    struct HGEGLThread *prev;
    struct HGEGLThread *next;
    int id;
    HGEGLRef ref;
} HGEGLThread;

typedef struct HGEGLDisplay {
    int unk00[6];
    void *mutex;
    int unk1c[4];
    int initialized;
} HGEGLDisplay;

typedef struct HGEGLSurface {
    int unk00[9];
    HGEGLLock *lock;
    int unk28[7];
    HGEGLRef ref;
} HGEGLSurface;

struct HGEGLState {
    int error;
    HGEGLDisplay *display;
    HGEGLLock *lock2;
    HGEGLThread *threads;
    HGEGLLock *lock;
    void *unk14;
    void *unk18;
    void *unk1c;
    int unk20[6];
    int owner;
    int unk3c[5];
};

extern HGEGLState *hgeglGetState(void) __asm__("FUN_000218bc");
extern HGEGLThread *hgeglGetThread(void) __asm__("FUN_00021a78");
extern unsigned hgeglTag(void) __asm__("FUN_00021ab4");
extern void hgeglSetError(int error, HGEGLThread *t) __asm__("FUN_000222e0");
extern void hgeglRefInit(HGEGLRef *r) __asm__("FUN_00022340");
extern void hgeglRefInc(HGEGLRef *r) __asm__("FUN_00022354");
extern int hgeglRefKill(HGEGLRef *r) __asm__("FUN_00022366");
extern int hgeglRefDec(HGEGLRef *r) __asm__("FUN_00022380");
extern HGEGLThread *hgeglFindThread(void) __asm__("FUN_000224bc");
extern void hgeglLockRelease(HGEGLLock *l) __asm__("FUN_000227c8");
extern void hgeglLockUnlock(HGEGLLock *l) __asm__("FUN_0002281c");
extern HGEGLSurface *hgeglFindSurface(HGEGLDisplay *d, EGLSurface surface) __asm__("FUN_00022960");
extern void hgeglSurfaceRemove(HGEGLSurface *sf, HGEGLState *s) __asm__("FUN_00022bd8");
extern int hgeglValidAPI(int api) __asm__("FUN_000230e6");
extern int hgeglHasAPI(int which, HGEGLState *s) __asm__("FUN_0002313a");
extern HGEGLDisplay *hgeglGetDisplay(EGLDisplay dpy, HGEGLState *s) __asm__("FUN_000228e0");
extern int hgeglConfigMaxSize(EGLConfig config, HGEGLState *s) __asm__("FUN_000232a8");
extern void hgeglConfigGet(int *attrs, EGLConfig config, HGEGLState *s) __asm__("FUN_0002331c");
extern int hgeglConfigValid(EGLConfig config, HGEGLState *s) __asm__("FUN_00023500");
extern int hgeglConfigCount(void) __asm__("FUN_00023610");
extern int hgeglAttribIndex(int attribute) __asm__("FUN_00023620");
extern int hgeglDisplayInit(HGEGLDisplay *d) __asm__("FUN_00022d5c");

extern int vgiMutexInit(void *m) __asm__("FUN_00024f58");
extern void vgiMutexDestroy(void *m) __asm__("FUN_00024f70");
extern void vgiMutexLock(void *m) __asm__("FUN_00024f80");
extern void vgiMutexUnlock(void *m) __asm__("FUN_00024f8c");
extern int vgiThreadEqual(int a, int b) __asm__("FUN_00024f98");
extern int vgiThreadSelf(void) __asm__("FUN_00024fa8");

#endif
