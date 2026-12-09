#ifndef HGEGLI_H
#define HGEGLI_H

#include "hgegl.h"
#include "vgi.h"

#define EGL_NOT_INITIALIZED 0x3001
#define EGL_BAD_ATTRIBUTE 0x3004
#define EGL_BAD_CONFIG 0x3005
#define EGL_BAD_CONTEXT 0x3006
#define EGL_BAD_DISPLAY 0x3008
#define EGL_BAD_NATIVE_PIXMAP 0x300a
#define EGL_BAD_NATIVE_WINDOW 0x300b
#define EGL_BAD_PARAMETER 0x300c
#define EGL_BAD_SURFACE 0x300d
#define EGL_BUFFER_SIZE 0x3020
#define EGL_MAX_PBUFFER_HEIGHT 0x302a
#define EGL_MAX_PBUFFER_PIXELS 0x302b
#define EGL_MAX_PBUFFER_WIDTH 0x302c
#define EGL_MIN_SWAP_INTERVAL 0x303b
#define EGL_MAX_SWAP_INTERVAL 0x303c
#define EGL_OPENGL_ES_API 0x30a0
#define EGL_DONT_CARE (-1)
#define EGL_CONFIG_ID 0x3028
#define EGL_MATCH_NATIVE_PIXMAP 0x3041
#define EGL_SLOW_CONFIG 0x3050
#define EGL_NON_CONFORMANT_CONFIG 0x3051
#define EGL_TRANSPARENT_RGB 0x3052
#define EGL_BAD_MATCH 0x3009
#define EGL_BAD_ACCESS 0x3002
#define EGL_OPENGL_ES_BIT 1
#define EGL_OPENGL_ES2_BIT 4
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_LARGEST_PBUFFER 0x3058
#define EGL_NO_TEXTURE 0x305c
#define EGL_TEXTURE_RGBA 0x305e
#define EGL_TEXTURE_2D 0x305f
#define EGL_TEXTURE_FORMAT 0x3080
#define EGL_TEXTURE_TARGET 0x3081
#define EGL_MIPMAP_TEXTURE 0x3082
#define EGL_VG_COLORSPACE 0x3087
#define EGL_VG_COLORSPACE_sRGB 0x3089
#define EGL_VG_COLORSPACE_LINEAR 0x308a
#define EGL_VG_COLORSPACE_LINEAR_BIT 0x20
#define EGL_VG_ALPHA_FORMAT_PRE_BIT 0x40
#define EGL_IMAGE_UNK_HG 0x4104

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
typedef struct HGEGLSurface HGEGLSurface;
typedef struct HGEGLContext HGEGLContext;
typedef struct HGEGLDisplay HGEGLDisplay;

typedef struct HGEGLThread {
    int error;
    int api;
    HGEGLContext *context2;
    HGEGLSurface *read2;
    HGEGLSurface *draw;
    HGEGLContext *context;
    HGEGLSurface *read;
    HGEGLDisplay *display;
    HGEGLState *state;
    struct HGEGLThread *prev;
    struct HGEGLThread *next;
    int id;
    HGEGLRef ref;
} HGEGLThread;

typedef struct HGEGLImage {
    int unk00[4];
    void *handle;
    int unk14[5];
    short kind;
} HGEGLImage;

typedef struct HGEGLFuncs {
    void *(*create)();
    void (*destroy)(void *native);
    void (*destroyVG)(void *native);
    int (*flush)(void *context);
    void *unk10;
    void (*finish)(void);
    void *unk18[3];
    void (*release)(int what, void *image);
    void *unk28;
    void (*unbind)(void *handle, void *a, void *b);
    void *unk30;
    void (*format)(int *fmt);
    void *unk38;
} HGEGLFuncs;

struct HGEGLSurface {
    EGLConfig config;
    int stride;
    int unk08;
    int unk0c;
    int colorSpace;
    int alphaFormat;
    HGEGLSurface *prev;
    HGEGLSurface *next;
    HGEGLDisplay *display;
    HGEGLLock *lock;
    void *buffer;
    void *unk2c;
    void *unk30;
    void *unk34;
    EGLSurface handle;
    int owner;
    int type;
    HGEGLRef ref;
    int unk48;
    union {
        void *pixmap;
        int texFormat;
    } u4c;
    int texTarget;
    void *window;
    HGEGLImage *image;
    int unk5c;
    void *vgImage;
    void *unk64;
    struct {
        unsigned largest:4;
        unsigned mipmap:4;
        unsigned owner:4;
        unsigned unk12:4;
    } flags;
};

struct HGEGLContext {
    EGLConfig config;
    HGEGLDisplay *display;
    HGEGLContext *prev;
    HGEGLContext *next;
    void *native;
    void *vgContext;
    HGEGLLock *lock;
    int owner;
    EGLContext handle;
    HGEGLRef ref;
    unsigned short kind;
    short viewportSet;
};

struct HGEGLDisplay {
    int unk00;
    EGLDisplay handle;
    HGEGLDisplay *next;
    int unk0c;
    HGEGLSurface *surfaces;
    HGEGLContext *contexts;
    HGEGLLock *surfaceLock;
    HGEGLLock *contextLock;
    HGEGLRef ref;
    int surfaceSerial;
    int contextSerial;
    int initialized;
};

struct HGEGLState {
    int error;
    HGEGLDisplay *displays;
    HGEGLLock *displayLock;
    HGEGLThread *threads;
    HGEGLLock *lock;
    HGEGLFuncs *vg;
    HGEGLFuncs *gles1;
    HGEGLFuncs *gles2;
    int unk20[6];
    int owner;
    unsigned missing;
    int unk40[4];
};

extern HGEGLThread hgeglThread0 __asm__("d_0004ba34");
extern HGEGLState hgeglState __asm__("d_0004ba98");

extern HGEGLState *hgeglGetState(void) __asm__("FUN_000218bc");
extern void hgeglThreadExit(void) __asm__("FUN_00021a6c");
extern HGEGLThread *hgeglGetThread(void) __asm__("FUN_00021a78");
extern unsigned hgeglTag(void) __asm__("FUN_00021ab4");
extern int hgeglStateFree(void) __asm__("FUN_00021ac8");
extern void hgeglSetError(int error, HGEGLThread *t) __asm__("FUN_000222e0");
extern void hgeglRefInit(HGEGLRef *r) __asm__("FUN_00022340");
extern void hgeglRefInc(HGEGLRef *r) __asm__("FUN_00022354");
extern int hgeglRefKill(HGEGLRef *r) __asm__("FUN_00022366");
extern int hgeglRefDec(HGEGLRef *r) __asm__("FUN_00022380");
extern HGEGLThread *hgeglCurrentThread(void) __asm__("FUN_000223a8");
extern HGEGLThread *hgeglThreadFor(HGEGLState *s) __asm__("FUN_000223dc");
extern HGEGLThread *hgeglFindThread(void) __asm__("FUN_000224bc");
extern HGEGLThread *hgeglThreadCreate(HGEGLState *s, int id) __asm__("FUN_00022574");
extern void hgeglThreadAdd(HGEGLState *s, HGEGLThread *t) __asm__("FUN_00022658");
extern void hgeglThreadRemove(HGEGLState *s, HGEGLThread *t) __asm__("FUN_000226bc");
extern void hgeglLockFree(HGEGLLock *l) __asm__("FUN_00022780");
extern void hgeglLockRelease(HGEGLLock *l) __asm__("FUN_000227c8");
extern int hgeglLockUnlock(HGEGLLock *l) __asm__("FUN_0002281c");
extern void hgeglUnlockAll(HGEGLContext *c, HGEGLSurface *draw, HGEGLSurface *read) __asm__("FUN_00022870");
extern void hgeglSurfaceAdd(HGEGLDisplay *d, HGEGLSurface *sf) __asm__("FUN_00022ab8");
extern void hgeglSurfaceUnlink(HGEGLDisplay *d, HGEGLSurface *sf) __asm__("FUN_00022b00");
extern void hgeglContextAdd(HGEGLDisplay *d, HGEGLContext *c) __asm__("FUN_00022b48");
extern void hgeglContextUnlink(HGEGLDisplay *d, HGEGLContext *c) __asm__("FUN_00022b90");
extern HGEGLSurface *hgeglFindSurface(HGEGLDisplay *d, EGLSurface surface) __asm__("FUN_00022960");
extern void hgeglSurfaceRemove(HGEGLSurface *sf, HGEGLState *s) __asm__("FUN_00022bd8");
extern void hgeglSurfaceRelease(HGEGLSurface *sf) __asm__("FUN_00022fdc");
extern int hgeglValidAPI(int api) __asm__("FUN_000230e6");
extern int hgeglValidVersion(int api, int version) __asm__("FUN_00023104");
extern int hgeglHasAPI(int which, HGEGLState *s) __asm__("FUN_0002313a");
extern HGEGLContext *hgeglFindContext(HGEGLDisplay *d, EGLContext ctx) __asm__("FUN_00022a0c");
extern void hgeglContextUninit(HGEGLContext *c, HGEGLState *s);
extern void hgeglContextRemove(HGEGLContext *c, HGEGLState *s);
extern void hgeglContextDestroy(HGEGLContext *c, HGEGLDisplay *d) __asm__("FUN_000241d8");
extern EGLDisplay hgeglDisplayFor(void *native, HGEGLState *s) __asm__("FUN_0002481c");
extern void hgeglDisplayDestroy(HGEGLDisplay *d, HGEGLState *s) __asm__("FUN_00024908");
extern void hgeglWindowRelease(HGEGLSurface *sf) __asm__("FUN_00025094");
extern void hgeglPixmapRelease(HGEGLSurface *sf) __asm__("FUN_000250a0");
extern int hgeglDisplayOpen(HGEGLDisplay *d) __asm__("FUN_00025198");
extern void hgeglLoadVG(HGEGLState *s, int which) __asm__("FUN_000243c4");
extern void hgeglLoadGLES(HGEGLState *s, int which) __asm__("FUN_000243f4");
extern int hgeglValidWindow(void *window) __asm__("FUN_00025040");
extern int hgeglValidPixmap(void *pixmap) __asm__("FUN_0002504e");
extern int hgeglValidNative(void *native) __asm__("FUN_000251b2");
extern void hgeglThreadDestroy(HGEGLState *s, HGEGLThread *t) __asm__("FUN_00022730");
extern void hgeglStateRelease(HGEGLState *s) __asm__("FUN_00022f48");
extern int hgeglSurfaceFlush(HGEGLSurface *sf, HGEGLThread *t, HGEGLState *s) __asm__("FUN_0002307c");
extern int hgeglSurfacePost(HGEGLSurface *sf, int swap, HGEGLThread *t) __asm__("FUN_0002404c");
extern void hgeglSurfaceResolve(HGEGLSurface *sf) __asm__("FUN_00025088");
extern void hgeglStateInit(HGEGLState *s) __asm__("FUN_000251c2");
extern HGEGLDisplay *hgeglGetDisplay(EGLDisplay dpy, HGEGLState *s) __asm__("FUN_000228e0");
extern void hgeglContextInit(HGEGLContext *c, void *native, int api, int kind) __asm__("FUN_00023274");
extern void *hgeglContextCreateNative(HGEGLContext *share, HGEGLContext *first, int api, HGEGLState *s,
    int version) __asm__("FUN_00023170");
extern int hgeglConfigMaxSize(EGLConfig config, HGEGLState *s) __asm__("FUN_000232a8");
extern void hgeglConfigGet(int *attrs, EGLConfig config, HGEGLState *s) __asm__("FUN_0002331c");
extern int hgeglConfigValid(EGLConfig config, HGEGLState *s) __asm__("FUN_00023500");
extern int hgeglContextMatches(void *a, HGEGLContext *c, int api, int version) __asm__("FUN_00023580");
extern int hgeglConfigCount(void) __asm__("FUN_00023610");
extern int hgeglAttribIndex(int attribute) __asm__("FUN_00023620");
extern int hgeglIsBoolean(unsigned v) __asm__("FUN_00023714");
extern void hgeglSurfaceFormat(int *fmt, HGEGLSurface *sf, const int *attrs, HGEGLState *s) __asm__("FUN_00023d04");
extern int hgeglConfigMatches(const int *config, const int *wanted) __asm__("FUN_00023726");
extern int hgeglPixmapMatches(EGLConfig config, void *pixmap) __asm__("FUN_00024fb8");
extern void hgeglConfigSort(EGLConfig *list, int count, const int *wanted, HGEGLState *s) __asm__("FUN_00024cfc");
extern EGLConfig hgeglConfigPick(const int *wanted, EGLConfig *configs, int count, void *pixmap, HGEGLState *s,
    int n) __asm__("FUN_00024be8");
extern int hgeglDisplayInit(HGEGLDisplay *d) __asm__("FUN_00022d5c");
extern int hgeglBindGL(void *native, HGEGLSurface *draw, HGEGLSurface *read, int on, HGEGLThread *t,
    HGEGLFuncs *f) __asm__("FUN_00023e30");
extern int hgeglBindVG(void *vg, HGEGLSurface *sf, int on, HGEGLThread *t) __asm__("FUN_00023f74");

extern int vgiMutexInit(void *m) __asm__("FUN_00024f58");
extern void vgiMutexDestroy(void *m) __asm__("FUN_00024f70");
extern void vgiMutexLock(void *m) __asm__("FUN_00024f80");
extern void vgiMutexUnlock(void *m) __asm__("FUN_00024f8c");
extern int vgiThreadEqual(int a, int b) __asm__("FUN_00024f98");
extern int vgiThreadSelf(void) __asm__("FUN_00024fa8");

#endif
