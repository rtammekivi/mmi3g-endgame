/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListIiEixEi=0x080d3950 */
#include "CGGlobeRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

struct SGStandardFile {
    int m_0;
};

extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

enum {
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_FLAT = 0x1d00,
    GL_VERTEX_ARRAY = 0x8074,
    GL_ARRAY_BUFFER = 0x8892
};

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern const CHBTraceInfo tracePrepareSurface __asm__("d_09d89ca0");
extern const CHBTraceInfo traceCreateTextures __asm__("d_09d89c94");
extern const CHBTraceInfo traceReleaseTextures __asm__("d_09d89c64");
extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern void (*glBindBuffer)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glDeleteBuffers)(int count, const unsigned *buffers) __asm__("d_09a5af6c");
extern const char textPrepare[] __asm__("d_09a094d4");
extern const char textColorDepth[] __asm__("s_09a094dc");
extern const char textGlobeTextures[] __asm__("s_09a09650");
extern const char textFileError[] __asm__("s_09a09660");
extern const char textError[] __asm__("s_09a09678");
extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");

template <> const int &CHBList<int>::operator[](int index) const;

class CGGMemScope {
public:
    CGGMemScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGGMemScope() { memTracker.popConsumer(); }
};

static inline void setViewport(const SGGlobePoint &size)
{
    glViewport(0, 0, size.m_x, size.m_y);
}

static inline void setProjection(const SGGlobePoint &size)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    setOrthogonalProjection(0.0f, size.m_x, 0.0f, size.m_y, -1.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
}

static inline void resetState()
{
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glEnableClientState(GL_VERTEX_ARRAY);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(0);
    glShadeModel(GL_FLAT);
}

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCGGlobeRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

void CGGlobeRenderer::prepareSurface()
{
    CHBTrace trace(&tracePrepareSurface);
    if (m_isCaptured) {
        m_context.m_surface->prepare(m_capture.m_size);
        fprintf(&standardError, textPrepare);
        setViewport(m_capture.m_size);
        setProjection(m_capture.m_size);
        resetState();
    } else {
        m_context.m_surface->prepare(m_target.m_size);
    }
}

void CGGlobeRenderer::createTextures()
{
    CHBTrace trace(&traceCreateTextures);
    SGGlobeTarget &target = m_target;
    target.m_size.m_x = m_textureLength;
    target.m_size.m_y = m_textureLength;
    target.m_colorDepth = CGOpenGLConfiguration::instance().value(CHBString(textColorDepth));
    CGGMemScope scope(textGlobeTextures);
    int configuration = (*m_configurations)[0];
    m_context.m_surface->setConfiguration(configuration);
    m_context.m_surface->create(target.m_size);
    m_context.m_surface->resetConfiguration();
    m_target.m_mutex.lock();
    prepareSurface();
    glViewport(0, m_target.m_bottom - target.m_size.m_y, target.m_size.m_x, target.m_size.m_y);
    setProjection(target.m_size);
    resetState();
    m_context.m_surface->deactivate();
    m_target.m_mutex.unlock();
    m_context.m_device->m_mutex.lock();
    m_context.m_surface->prepare(m_context.m_device->m_size);
    checkError(trace, 468);
    resetState();
    m_context.m_device->m_mutex.unlock();
}

void CGGlobeRenderer::releaseTextures()
{
    CHBTrace trace(&traceReleaseTextures);
    m_target.m_mutex.lock();
    m_context.m_surface->prepare(m_target.m_size);
    checkError(trace, 612);
    CGGMemScope scope(textGlobeTextures);
    if (m_hasBuffer && m_hasBufferObjects) {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        memTracker.freeMglDeleteBuffersOES(1, (const int *)&m_buffer);
        glDeleteBuffers(1, &m_buffer);
    }
    deleteTextures();
    if (m_context.m_nameView) {
        m_context.m_nameView->setContext(0);
        m_context.m_nameView->setDevice(0);
    }
    m_context.m_surface->deactivate();
    m_target.m_mutex.unlock();
    if (m_isCaptured) {
        m_context.m_surface->release(m_capture.m_size);
        m_isCaptured = 0;
    }
}
