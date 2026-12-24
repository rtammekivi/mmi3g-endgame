/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CGGRPixelBufferC1EPvii=0x0931f4f0 _Znwj=0x0807e738 _ZN8CGGRTileC1EP10CGGROpenGLRK13CGGRTransformRK10SGGRLimitsPK12SGGRTileInfo=0x092d12b4 _ZN13CGGRTransformC1Ev=0x08d59844 _ZN8SGGRRectC1ERK12SGGRPositionS2_=0x080bc2a0 */
#include "CGGROpenGL.h"
#include "CHBString.h"

void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");

class CGGRPixelBuffer {
public:
    CGGRPixelBuffer(void *pixels, int size, int format);

private:
    int m_0[4];
};

class CGGRMemTracker {
public:
    void pushConsumer(const CHBString &consumer) __asm__("FUN_08cf74ac");
    void popConsumer() __asm__("FUN_08cf67f4");
};

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern const CHBTraceInfo traceReadPixels __asm__("d_09d897f4");
extern const CHBTraceInfo traceStart __asm__("d_09d897e8");
extern CGGRMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceCreateTile __asm__("d_09d89890");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textCreateTile[] __asm__("s_09a07588");
extern const char textErrorReturned[] __asm__("s_09a07484");
extern const char textLine[] __asm__("d_09a074a8");
extern const char textWrongFormat[] __asm__("s_09a074ac");
extern const char textOpenGL[] __asm__("s_09a074bc");
extern const char textKeepSurfaces[] __asm__("s_09a074c4");

enum { FormatPalette = 7 };

class CGGRMemScope {
public:
    CGGRMemScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGGRMemScope() { memTracker.popConsumer(); }
};

int CGGROpenGL::readPixels(int width, int height, int format, void *pixels)
{
    CHBTrace trace(&traceReadPixels);
    int size = 0;
    if (format == FormatPalette) {
        size = 1;
    } else {
        CHBString text;
        text.format(textErrorReturned, fileCGGROpenGL, 1378, textWrongFormat);
        hbSyslog(0, 1, text.c_str());
        hbPrintf(textLine, text.c_str());
    }
    int bytes = width * height * size;
    CGGRPixelBuffer *buffer = new CGGRPixelBuffer(pixels, bytes, format);
    return readPixels(width, height, 0, buffer);
}

void CGGROpenGL::start()
{
    CHBTrace trace(&traceStart);
    if (m_renderer)
        m_renderer->stop();
    CGGRMemScope scope(textOpenGL);
    if (!CGOpenGLConfiguration::instance().value(CHBString(textKeepSurfaces)))
        m_surface.setSize(m_size);
    m_isStarted = 1;
}

void CGGROpenGL::drawBitmap(const CGGRImage *image, const SGGRPosition &position, int x, int y, int width, int height)
{
    CGGRLock lock(m_mutex);
    if (m_renderer)
        m_surface.drawImage(m_size, image, SGGRRect(position, SGGRPosition(width, height)), SGGRPosition(x, y), *(const SGGRColor *)m_renderer->scale(), 1);
}

void CGGROpenGL::setTransform(int, const SGGRPosition &center, const SGGRLimits &limits, float angle, float scale, const SGGRPosition &size)
{
    beginTransform();
    if (!m_tile) {
        hbAssertFailed(1159, fileCGGROpenGL);
        return;
    }
    CGGRTransform transform;
    setTransform(transform, angle, center, scale, size);
    m_tile->setTransform(transform, limits);
}

void CGGROpenGL::setHighlighted(int isHighlighted)
{
    for (int i = 0; i < m_renderers.count(); i++) {
        CGGRRenderer *renderer = m_renderers[i];
        if (renderer)
            renderer->setHighlighted(isHighlighted);
    }
}

CGGRTile *CGGROpenGL::createTile(const SGGRPosition &center, const SGGRLimits &limits, float angle, float scale, int isNew, const SGGRTileInfo *info, const SGGRPosition &size)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceCreateTile);
    const SGGRPoint &point = (const SGGRPoint &)center;
    trace.info(textCreateTile, angle, scale, point.x(), point.y());
    if (m_tile)
        hbAssertFailed(681, fileCGGROpenGL);
    CGGRTransform transform;
    setTransform(transform, angle, center, scale, size);
    m_tile = new CGGRTile(this, transform, limits, info);
    m_tileCount++;
    m_tiles.insertSorted(m_tile);
    if (isNew)
        m_newTiles.append(m_tile);
    return m_tile;
}
