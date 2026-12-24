/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d86bc _ZN14CGGRCaptureJobC1EP10CGGROpenGL=0x092eff68 _ZN16CGGRTextureImageC1Eiii=0x092cf0a0 */
#include "CGGROpenGL.h"
#include "CGGRTextureImage.h"
#include "CHBJobThread.h"
#include "CHBString.h"

void glFinish() __asm__("FUN_080498d8");
int isValid(const SGGRPosition &size) __asm__("FUN_08d067f0");

class CGGRCaptureJob : public CHBJob {
public:
    CGGRCaptureJob(CGGROpenGL *openGL);
    virtual int execute();

private:
    int m_36;
};

static inline bool operator==(const SGGRPosition &size, const SGGRPosition &other)
{
    return size.m_x == other.m_x && size.m_y == other.m_y;
}

static inline int operator!=(const SGGRPosition &size, const SGGRPosition &other)
{
    return !(size == other);
}

static inline int compare(const SGGRPosition &size, const SGGRPosition &other)
{
    return size.m_x == other.m_x && size.m_y == other.m_y;
}

class CGGRMemTracker {
public:
    void pushConsumer(const CHBString &consumer) __asm__("FUN_08cf74ac");
    void popConsumer() __asm__("FUN_08cf67f4");
};

extern const CHBTraceInfo traceMapType __asm__("d_09d89764");
extern const CHBTraceInfo traceFinish __asm__("d_09d89818");
extern const CHBTraceInfo traceCreateTexture __asm__("d_09d89848");
extern CGGRMemTracker memTracker __asm__("d_09d0b444");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textFinish[] __asm__("s_09a07280");
extern const char textMapType[] __asm__("s_09a071a8");
extern const char textStopJobs[] __asm__("s_09a071b8");
extern const char textNoGlobe[] __asm__("s_09a071d0");
extern const char textOpenGL[] __asm__("s_09a074bc");
extern const char textTexture[] __asm__("s_09a0778c");
extern const char textCreated[] __asm__("s_09a077ac");

enum { MapTypeFlat = 1, MapTypePerspective, MapTypeDetail, MapTypeGlobe };

class CGGRMemScope {
public:
    CGGRMemScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGGRMemScope() { memTracker.popConsumer(); }
};

CGGRTile *CGGROpenGL::tile(int index)
{
    int offset = index - m_newTiles.count();
    if (offset >= 0)
        return m_oldTiles[offset];
    return m_newTiles[index];
}

void CGGROpenGL::setMapType(const unsigned &type)
{
    CHBTrace trace(&traceMapType);
    trace.info(textMapType, type);
    CGGRLock lock(m_mutex);
    trace.info(textStopJobs);
    if (m_flatRenderer)
        m_tileCache.release();
    CGGRRenderer *renderer = 0;
    switch (type) {
    case MapTypeFlat: {
        CGGRRenderer *flat = m_flatRenderer;
        if (flat) {
            m_type = type;
            renderer = flat;
            if (m_detailRenderer == flat)
                flat->setMode(0);
        }
        break;
    }
    case MapTypePerspective:
        if (m_perspectiveRenderer) {
            renderer = m_perspectiveRenderer;
            m_type = type;
        }
        break;
    case MapTypeDetail: {
        CGGRRenderer *detail = m_detailRenderer;
        if (detail) {
            m_type = type;
            renderer = detail;
            if (detail == m_flatRenderer)
                detail->setMode(2);
        }
        break;
    }
    case MapTypeGlobe:
        if (m_globeRenderer) {
            renderer = m_globeRenderer;
            m_type = type;
        } else {
            trace.info(textNoGlobe);
            renderer = m_flatRenderer;
            m_type = MapTypeFlat;
        }
        break;
    }
    if (!renderer)
        hbAssertFailed(1679, fileCGGROpenGL);
    if (m_renderer && m_renderer != renderer) {
        CGGRNameView *view = (CGGRNameView *)m_renderer->view();
        if (view) {
            pthread_mutex_lock((CHBMutex *)view->m_names.m_mutex);
            CGGRNameContext &names = view->m_names;
            names.releaseNames(names.m_context);
            pthread_mutex_unlock((CHBMutex *)view->m_names.m_mutex);
        }
    }
    m_lastRenderer = m_renderer;
    m_renderer = renderer;
}

CGGRTextureImage *CGGROpenGL::createTexture(int width, int height, int hasAlpha, const void *pixels)
{
    CHBTrace trace(&traceCreateTexture);
    trace.info(textTexture, width, height, hasAlpha);
    CGGRLock lock(m_mutex);
    CGGRTextureImage *image = new CGGRTextureImage(0, 1, 0);
    m_images.insertSorted((CGGRImage *const &)image);
    if (image) {
        m_texture.m_mutex.lock();
        m_surface.prepare(m_texture.m_size);
        CGGRMemScope scope(textOpenGL);
        image->load(width, height, hasAlpha, pixels);
        m_surface.deactivate();
        m_texture.m_mutex.unlock();
    }
    trace.info(textCreated, image);
    return image;
}

void CGGROpenGL::capture()
{
    if (!m_capture) {
        hbAssertFailed(1520, fileCGGROpenGL);
        return;
    }
    const CGGRCapture &target = m_capture->m_capture;
    if (m_frame.m_size != target.size()) {
        m_frame.m_size = target.size();
        m_surface.setSize(m_frame.m_size);
    }
    CGGRMemScope scope(textOpenGL);
    m_surface.beginCapture(m_captureSurfaces[1]);
    m_surface.capture(m_frame.m_size, target);
    m_surface.endCapture();
}

int CGGROpenGL::finish(int *result)
{
    CGGRLock lock(m_mutex);
    CHBTrace trace(&traceFinish);
    trace.info(textFinish);
    if (!m_isDrawing)
        hbAssertFailed(1053, fileCGGROpenGL);
    *result = 0;
    int isUnfinished = 0;
    if (isValid(m_frame.m_size)) {
        drawFrame(result);
        m_frame.m_mutex.lock();
        if (m_surface.kind() == 3 || !m_surface.kind())
            glFinish();
        CGGRSurface &surface = m_surface;
        surface.deactivate();
        m_frame.m_mutex.unlock();
        surface.swap(m_frame.m_size);
        if (m_surfaceCount > 0 && m_capture && m_capture->m_isEnabled) {
            if (m_semaphore.isSignaled())
                surface.finish();
            else
                m_semaphore.wait(-1);
            m_jobs.add(new CGGRCaptureJob(this), 127);
        }
        if (m_renderer)
            isUnfinished = m_renderer->finish();
    }
    m_isDrawing = 0;
    return isUnfinished;
}
