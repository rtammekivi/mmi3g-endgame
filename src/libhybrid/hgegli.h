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

extern HGEGLThread hgeglThread0;
extern HGEGLState hgeglState;

extern HGEGLState *hgeglGetState(void);
extern void hgeglThreadExit(void);
extern HGEGLThread *hgeglGetThread(void);
extern unsigned hgeglTag(void);
extern int hgeglStateFree(void);
extern void hgeglSetError(int error, HGEGLThread *t);
extern void hgeglRefInit(HGEGLRef *r);
extern void hgeglRefInc(HGEGLRef *r);
extern int hgeglRefKill(HGEGLRef *r);
extern int hgeglRefDec(HGEGLRef *r);
extern HGEGLThread *hgeglCurrentThread(void);
extern HGEGLThread *hgeglThreadFor(HGEGLState *s);
extern HGEGLThread *hgeglFindThread(void);
extern HGEGLThread *hgeglThreadCreate(HGEGLState *s, int id);
extern void hgeglThreadAdd(HGEGLState *s, HGEGLThread *t);
extern void hgeglThreadRemove(HGEGLState *s, HGEGLThread *t);
extern void hgeglLockFree(HGEGLLock *l);
extern void hgeglLockRelease(HGEGLLock *l);
extern int hgeglLockUnlock(HGEGLLock *l);
extern void hgeglUnlockAll(HGEGLContext *c, HGEGLSurface *draw, HGEGLSurface *read);
extern void hgeglSurfaceAdd(HGEGLDisplay *d, HGEGLSurface *sf);
extern void hgeglSurfaceUnlink(HGEGLDisplay *d, HGEGLSurface *sf);
extern void hgeglContextAdd(HGEGLDisplay *d, HGEGLContext *c);
extern void hgeglContextUnlink(HGEGLDisplay *d, HGEGLContext *c);
extern HGEGLSurface *hgeglFindSurface(HGEGLDisplay *d, EGLSurface surface);
extern void hgeglSurfaceRemove(HGEGLSurface *sf, HGEGLState *s);
extern void hgeglSurfaceRelease(HGEGLSurface *sf);
extern int hgeglValidAPI(int api);
extern int hgeglValidVersion(int api, int version);
extern int hgeglHasAPI(int which, HGEGLState *s);
extern HGEGLContext *hgeglFindContext(HGEGLDisplay *d, EGLContext ctx);
extern void hgeglContextUninit(HGEGLContext *c, HGEGLState *s);
extern void hgeglContextRemove(HGEGLContext *c, HGEGLState *s);
extern void hgeglContextDestroy(HGEGLContext *c, HGEGLDisplay *d);
extern EGLDisplay hgeglDisplayFor(void *native, HGEGLState *s);
extern void hgeglDisplayDestroy(HGEGLDisplay *d, HGEGLState *s);
extern void hgeglWindowRelease(HGEGLSurface *sf);
extern void hgeglPixmapRelease(HGEGLSurface *sf);
extern int hgeglDisplayOpen(HGEGLDisplay *d);
extern void hgeglLoadVG(HGEGLState *s, int which);
extern void hgeglLoadGLES(HGEGLState *s, unsigned which);
extern int hgeglValidWindow(void *window);
extern int hgeglValidPixmap(void *pixmap);
extern int hgeglValidNative(void *native);
extern void hgeglThreadDestroy(HGEGLState *s, HGEGLThread *t);
extern void hgeglStateRelease(HGEGLState *s);
extern int hgeglSurfaceFlush(HGEGLSurface *sf, HGEGLThread *t, HGEGLState *s);
extern int hgeglSurfacePost(HGEGLSurface *sf, int swap, HGEGLThread *t);
extern void hgeglSurfaceResolve(HGEGLSurface *sf);
extern void hgeglStateInit(HGEGLState *s);
extern HGEGLDisplay *hgeglGetDisplay(EGLDisplay dpy, HGEGLState *s);
extern void hgeglContextInit(HGEGLContext *c, void *native, int api, int kind);
extern void *hgeglContextCreateNative(HGEGLContext *share, HGEGLContext *first, int api, HGEGLState *s,
    int version);
extern int hgeglConfigMaxSize(EGLConfig config, HGEGLState *s);
extern void hgeglConfigGet(int *attrs, EGLConfig config, HGEGLState *s);
extern int hgeglSurfaceBuffers(HGEGLSurface *sf, int on, HGEGLState *s);
extern int hgeglConfigValid(EGLConfig config, HGEGLState *s);
extern int hgeglContextMatches(void *a, HGEGLContext *c, int api, int version);
extern int hgeglConfigCount(void);
extern int hgeglAttribIndex(int attribute);
extern int hgeglIsBoolean(unsigned v);
extern void hgeglSurfaceFormat(int *fmt, HGEGLSurface *sf, const int *attrs, HGEGLState *s);
extern int hgeglConfigMatches(const int *config, const int *wanted);
extern int hgeglPixmapMatches(EGLConfig config, void *pixmap);
extern void hgeglConfigSort(EGLConfig *list, int count, const int *wanted, HGEGLState *s);
extern EGLConfig hgeglConfigPick(const int *wanted, EGLConfig *configs, int count, void *pixmap, HGEGLState *s,
    int n);
extern int hgeglDisplayInit(HGEGLDisplay *d);
extern int hgeglBindGL(void *native, HGEGLSurface *draw, HGEGLSurface *read, int on, HGEGLThread *t,
    HGEGLFuncs *f);
extern int hgeglBindVG(void *vg, HGEGLSurface *sf, int on, HGEGLThread *t);

extern int vgiMutexInit(void *m);
extern void vgiMutexDestroy(void *m);
extern void vgiMutexLock(void *m);
extern void vgiMutexUnlock(void *m);
extern int vgiThreadEqual(int a, int b);
extern int vgiThreadSelf(void);

#endif
