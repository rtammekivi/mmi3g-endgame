#ifndef CGAGLQNX_H
#define CGAGLQNX_H

#include "../browser/gf.h"
#include "CGSceneryTileLists.h"
#include "CGGRImage.h"
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

class CHBMutex;
class CGImageFactory;

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLContext;
typedef void *EGLSurface;

enum { EGL_BACK_BUFFER = 0x3084, EGL_DEPTH_SIZE = 0x3025, EGL_STENCIL_SIZE = 0x3026 };

struct gf_surface_info_t {
    unsigned sid;
    unsigned w;
    unsigned h;
    unsigned format;
    unsigned stride;
    unsigned reserved[12];
};

extern "C" {
int printf(const char *format, ...);
int *__get_errno_ptr();
int eglGetError();
int pthread_mutex_lock(CHBMutex *mutex);
int pthread_mutex_unlock(CHBMutex *mutex);
int eglDestroySurface(EGLDisplay display, EGLSurface surface);
int eglBindTexImage(EGLDisplay display, EGLSurface surface, int buffer);
int eglDestroyContext(EGLDisplay display, EGLContext context);
int eglMakeCurrent(EGLDisplay display, EGLSurface draw, EGLSurface read, EGLContext context);
EGLSurface eglCreatePixmapSurface(EGLDisplay display, EGLConfig config, gf_surface_t pixmap, const int *attributes);
int eglGetConfigAttrib(EGLDisplay display, EGLConfig config, int attribute, int *value);
int gf_surface_get_info(gf_surface_t surface, gf_surface_info_t *info);
EGLContext eglCreateContext(EGLDisplay display, EGLConfig config, EGLContext shared, const int *attributes);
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
extern const char s_0982ec94[] __asm__("s_0982ec94");
extern const char s_0982ecd8[] __asm__("s_0982ecd8");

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
    void addContext(EGLContext context, int depth) __asm__("FUN_08cf657c");
    void addSurface(gf_surface_t surface, int width, int height) __asm__("FUN_08cf7fdc");
    void addEglSurface(EGLSurface surface, int width, int height) __asm__("FUN_08cf7e5c");
    void begin(const CHBString &owner) __asm__("FUN_08cf74ac");
    void end() __asm__("FUN_08cf67f4");
    void addTexture(unsigned texture) __asm__("FUN_08cf64c4");
    void addTextureImage(int level, int format, int width, int height, int border, int type) __asm__("FUN_08cf8be8");
};

extern CGGMemTracker memTracker __asm__("d_09d0b444");

class CGMemTrackerScope {
public:
    CGMemTrackerScope(const CHBString &owner) { memTracker.begin(owner); }
    ~CGMemTrackerScope() { memTracker.end(); }
};

class CGGRGraphicLocker {
public:
    static void lock() __asm__("FUN_08d0f6cc");
    static void unlock() __asm__("FUN_08d0f6e8");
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

    int m_width;
    int m_height;
};

class CGWindowId {
public:
    int isValid() const __asm__("FUN_080d2eac");
    const CGSurfaceSize &surfaceSize() const __asm__("FUN_080d2ca4");
    const CGSurfaceSize &size() const __asm__("FUN_080d2cb6");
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

class CGRenderTarget {
public:
    CGRenderTarget() __asm__("FUN_08d0f59c");
    void set(EGLDisplay display, EGLSurface surface, EGLContext context) __asm__("FUN_08d0f5b4");
    void lock();
    void unlock() __asm__("FUN_08d0f6b0");

private:
    EGLDisplay m_display;
    EGLContext m_context;
    EGLSurface m_surface;
};

class CGSurface {
public:
    CGSurface();
    const CScreenSize &size() const { return reinterpret_cast<const CScreenSize &>(m_size); }
    const CScreenSize &visibleSize() const { return reinterpret_cast<const CScreenSize &>(m_visibleSize); }
    void setSize(const CScreenSize &size)
    {
        m_size.m_width = size.width();
        m_size.m_height = size.height();
    }

    CGSurfaceSize m_size;
    CGRenderTarget m_target;
    int m_colorDepth;
    CGSurfaceSize m_visibleSize;
    int m_bufferWidth;
    int m_bufferHeight;
    int m_hasAlphaChannel;
    int m_hasAlphaSurface;
};

class CGSurfaceQnx : public CGSurface {
public:
    CGSurfaceQnx();
    int isReady() const;
    CGWindowSurface *windowSurface(int id);
    void releaseOldestWindow(EGLDisplay display);
    CGWindowSurface *createGFSurface(const CGWindowId &window, gf_dev_t device);
    void createEGLSurface(EGLDisplay display, CGWindowSurface *window, const CGWindowId &id);
    void attachWindowSurface(EGLDisplay display, gf_dev_t device, const CGWindowId &window);
    void readBufferSize() __asm__("FUN_08d06f0c");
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
    int m_hasZBuffer;
};

struct gf_display;

struct CGDisplayInfo {
    unsigned m_layerCount;
    int m_mainLayer;
    unsigned short m_width;
    unsigned short m_height;
    int m_format;
    int m_refresh;
    unsigned m_reserved[6];
} __attribute__((packed));

struct CGDisplayFormat {
    CGDisplayFormat() __asm__("FUN_08d06758");

    int m_format;
    int m_flags;
};

class CGMutexLock {
public:
    CGMutexLock(CHBMutex *mutex) : m_mutex(mutex) { pthread_mutex_lock(m_mutex); }
    ~CGMutexLock() { pthread_mutex_unlock(m_mutex); }

private:
    CHBMutex *m_mutex;
};

class CGGlobalGFInitialization {
public:
    static void get(gf_dev_t &device, CHBMutex *&mutex, EGLDisplay &display, EGLConfig &config,
                    CGDisplayFormat &format, CGDisplayInfo &info, gf_display *&gfDisplay);
    static void addThread() __asm__("FUN_08d0a04c");
    static EGLConfig getZBufferConfig() __asm__("FUN_08d06bcc");
    static EGLConfig getConfig() __asm__("FUN_08d06c38");
    static void free() __asm__("FUN_08d082b0");
};

extern CGSurfaceQnx *sharedSurface __asm__("d_09a5aeb0");
extern int graphicsCount __asm__("d_09a5aeac");
extern CHBMutex graphicsMutex __asm__("d_09d0c908");

struct CGClearColor {
    CGClearColor(float red, float green, float blue, float alpha) __asm__("FUN_08cf9324");

    union {
        unsigned m_value;
        unsigned char m_channels[4];
    };
};

class CGShadowImageMap {
public:
    CGShadowImageMap() __asm__("FUN_08d0e4b0");
    CGShadowImageMap(const CGShadowImageMap &other);

private:
    int m_0[7];
};

struct gf_chroma_t {
    unsigned mode;
    gf_color_t color0;
    gf_color_t color1;
} __attribute__((packed));

class CGAGLBase {
public:
    enum { CoralMode = 1, CarmineMode, PbufferMode, FpgaMode };

    CGAGLBase(void *buffer);
    virtual ~CGAGLBase();

    void detectMode();
    void clear();
    void deleteImage(CGImage *image);
    void setOpenGL(int isOpenGL);
    void setViewport(CGSurface *surface, const CScreenRect &area);
    void loadExtensions();
    void setClipping(CGSurface *surface, const CScreenRect &area) __asm__("FUN_08d0e254");
    void disableClipping(CGSurface *surface) __asm__("FUN_08d0e2e0");
    void initState() __asm__("FUN_08d0e188");
    void *buffer() const { return m_buffer; }
    CGImage *shadowCorner(CGImageFactory *factory, unsigned char radius, unsigned char opacity) __asm__("FUN_08d0e858");

protected:
    CGClearColor m_clearColor;
    void *m_buffer;
    int m_mode;
    int m_isOpenGL;
    CGShadowImageMap m_shadowImages;
};

class CGAGLQnx : public CGAGLBase {
public:
    void setConfiguration(int configuration) __asm__("FUN_08d075c4");
    void activate() __asm__("FUN_08d075d2");
    int pixelFormat() __asm__("FUN_08d0ddd4");
    gf_dev_t device() const __asm__("FUN_08d07e28");
    int clientVersion() const __asm__("FUN_08d0e108");
    int displayFormat() const __asm__("FUN_08d0829c");
    const gf_chroma_t &chroma() const __asm__("FUN_08d09430");
    CGAGLQnx(void *buffer);
    void init();
    virtual ~CGAGLQnx();
    void bindSurface(CGSurfaceQnx *surface);
    int initPBufferSurface(CGSurfaceQnx *surface, const CGSurfaceQnx *const shared);
    void cleanup(CGSurfaceQnx *surface);
    void blit(CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &position);
    void blit(CGSurfaceQnx *source, const CScreenRect &area, CGSurfaceQnx *target, const CScreenPoint &position);
    void makeUncurrent() __asm__("FUN_08d07e38");
    CGImage *createImage(int width, int height, int id, CGImageSource *source);
    void initSurface(CGSurfaceQnx *surface);
    void createPbuffer(CGSurfaceQnx *surface) __asm__("FUN_08d08cd4");
    void recreateSurface(CGSurfaceQnx *surface, int isGrowing);
    int colorFormat(const CGSurfaceQnx *surface) const;
    int colorDepth(const CGSurfaceQnx *surface) const;
    void makeCurrent(CGSurfaceQnx *surface);
    void renderImage(CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                     const CScreenPoint &origin, const CGSurfaceColor &color, int isBlended);
    void renderShadow(CGImageFactory *factory, CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                      const CScreenPoint &origin, const CGSurfaceColor &color);
    void renderRectangle(CGSurfaceQnx *surface, const CScreenRect &area, const CGSurfaceColor &color);
    void renderSolidRectangle(CGSurfaceQnx *surface, const CScreenRect &area, const CGSurfaceColor &color);
    void renderAlphaRectangle(const CScreenRect &area, unsigned alpha, CGSurfaceQnx *surface);
    void clearSurface(CGSurfaceQnx *surface, const CScreenRect &area);
    void setClipping(CGSurfaceQnx *surface, const CScreenRect &area);
    void disableClipping(CGSurfaceQnx *surface);

private:
    static EGLConfig pbufferConfig() __asm__("FUN_08d07718");

    gf_dev_t m_device;
    CHBMutex *m_mutex;
    int m_56;
    EGLDisplay m_display;
    EGLConfig m_config;
    CGDisplayFormat m_displayFormat;
    gf_display *m_gfDisplay;
    int m_80[8];
};

#endif
