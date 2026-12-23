/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListIiEixEi=0x080d3950 _ZN7CG3DFogC1Ei=0x09353dd8 _Znwj=0x0807e738 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 */
#include "CG3DRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

class CG3DFog {
public:
    CG3DFog(int configuration);

private:
    int m_0[47];
};

struct SGStandardFile {
    int m_0;
};

extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glDeleteTextures(int amount, const unsigned *textures) __asm__("FUN_0804cbd0");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glDeleteBuffersOES)(int amount, const int *buffers) __asm__("d_09a5af6c");

extern void (*glGenBuffersOES)(int amount, int *buffers) __asm__("d_09a5af68");
extern void (*glBufferDataOES)(unsigned target, int size, const void *data, unsigned usage) __asm__("d_09a5af74");
extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glBlendFunc(unsigned source, unsigned target) __asm__("FUN_0804d084");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

template <> const int &CHBList<int>::operator[](int index) const;

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_PERSPECTIVE_CORRECTION_HINT = 0xc52,
    GL_NICEST = 0x1102,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_FLAT = 0x1d00,
    GL_VERTEX_ARRAY = 0x8074,
    GL_ARRAY_BUFFER = 0x8892,
    GL_STATIC_DRAW = 0x88e4
};

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern const CHBTraceInfo traceFreeGraphicMemory __asm__("d_09d8a088");
extern const CHBTraceInfo tracePrepareSurface __asm__("d_09d8a10c");
extern const CHBTraceInfo traceCreateBuffer __asm__("d_09d8a07c");
extern const CHBTraceInfo traceAllocateGraphicMemory __asm__("d_09d8a094");
extern const CHBTraceInfo traceInitialize __asm__("d_09d8a100");
extern const char textColorDepth[] __asm__("s_09a0a638");
extern const CHBTraceInfo traceSleep __asm__("d_09d8a0dc");
extern const CHBTraceInfo traceWakeUp __asm__("d_09d8a0f4");
extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const char fileCG3DRenderer[] __asm__("s_09a0a6d0");
extern const char textFileError[] __asm__("s_09a0a7ac");
extern const char textError[] __asm__("s_09a0a7c4");
extern const char textMap[] __asm__("s_09a0a7dc");
extern const char textKeepGraphicMemory[] __asm__("s_09a0a7e4");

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

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCG3DRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

void CG3DRenderer::deleteTextures()
{
    memTracker.freeMglDeleteTextures(1, (const int *)&m_ids[0]);
    glDeleteTextures(1, &m_ids[0]);
    m_ids[0] = 0;
    for (int i = 1; i < m_ids.count(); i++) {
        memTracker.freeMglDeleteTextures(1, (const int *)&m_ids[i]);
        glDeleteTextures(1, &m_ids[i]);
        m_ids[i] = 0;
    }
    memTracker.freeMglDeleteTextures(1, (const int *)&m_shadowTexture);
    glDeleteTextures(1, &m_shadowTexture);
    m_shadowTexture = 0;
}

void CG3DRenderer::freeGraphicMemory()
{
    CHBTrace trace(&traceFreeGraphicMemory);
    m_device->m_mutex.lock();
    m_context.m_surface->prepare(m_device->m_size);
    checkError(trace, 661);
    CGGMemScope scope(textMap);
    if (m_hasBuffer && m_buffer) {
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
        memTracker.freeMglDeleteBuffersOES(1, &m_buffer);
        glDeleteBuffersOES(1, &m_buffer);
        m_buffer = 0;
    }
    deleteTextures();
    m_context.m_surface->deactivate();
    m_device->m_mutex.unlock();
    if (m_buffered.m_surface) {
        m_context.m_surface->release(m_target.m_size);
        m_buffered.m_surface = 0;
    }
}

void CG3DRenderer::sleep()
{
    CHBTrace trace(&traceSleep);
    int isKept = CGOpenGLConfiguration::instance().value(CHBString(textKeepGraphicMemory));
    if (!isKept)
        freeGraphicMemory();
    m_modelView.close();
    m_context.releaseNames();
}

void CG3DRenderer::wakeUp()
{
    CHBTrace trace(&traceWakeUp);
    int isKept = CGOpenGLConfiguration::instance().value(CHBString(textKeepGraphicMemory));
    if (!isKept)
        allocateGraphicMemory();
    if (m_context.m_nameView) {
        m_context.loadNames();
        m_bufferedRect = SGGlobePixelRect();
    }
}

void CG3DRenderer::prepareSurface()
{
    CHBTrace trace(&tracePrepareSurface);
    if (m_buffered.m_surface) {
        m_context.m_surface->prepare(m_target.m_size);
        setViewport(m_target.m_size);
        setProjection(m_target.m_size);
        glShadeModel(GL_FLAT);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
        glDepthMask(0);
        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        glDisable(GL_DEPTH_TEST);
        glEnableClientState(GL_VERTEX_ARRAY);
    } else {
        m_context.m_surface->prepare(m_device->m_size);
    }
}

void CG3DRenderer::createFog(int configuration)
{
    m_fog = new CG3DFog(configuration);
}

void CG3DRenderer::createBuffer()
{
    CHBTrace trace(&traceCreateBuffer);
    SGGlobeTarget &target = m_target;
    target.m_size.m_x = m_textureLength;
    target.m_size.m_y = m_textureLength;
    target.m_colorDepth = CGOpenGLConfiguration::instance().value(CHBString(textColorDepth));
    m_buffered.m_surface = m_context.m_surface->createBuffer(target.m_size, &m_device->m_size);
}

void CG3DRenderer::allocateGraphicMemory()
{
    CHBTrace trace(&traceAllocateGraphicMemory);
    int configuration = (*m_configurations)[2];
    m_context.m_surface->setConfiguration(configuration);
    if (m_context.m_surface->kind() == 3)
        createBuffer();
    m_device->m_mutex.lock();
    m_context.m_surface->prepare(m_device->m_size);
    m_hasBuffer = glBindBufferOES != 0;
    checkError(trace, 626);
    CGGMemScope scope(textMap);
    createTiles();
    checkError(trace, 632);
    if (m_hasBuffer) {
        glGenBuffersOES(1, &m_buffer);
        memTracker.setBuffer(m_buffer);
        glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
        memTracker.allocMglBufferDataOES(m_vertexCounts.count() * 4);
        glBufferDataOES(GL_ARRAY_BUFFER, m_vertexCounts.count() * 4, 0, GL_STATIC_DRAW);
        checkError(trace, 644);
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
    }
    m_context.m_surface->resetConfiguration();
    checkError(trace, 649);
    m_context.m_surface->deactivate();
    m_device->m_mutex.unlock();
    resetTiles();
}

void CG3DRenderer::initialize()
{
    CHBTrace trace(&traceInitialize);
    m_device->m_mutex.lock();
    prepareSurface();
    glViewport(0, m_device->m_bottom - m_device->m_size.m_y, m_device->m_size.m_x, m_device->m_size.m_y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    setOrthogonalProjection(0.0f, m_device->m_size.m_x, 0.0f, m_device->m_size.m_y, -1.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glDepthMask(0);
    glShadeModel(GL_FLAT);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glEnableClientState(GL_VERTEX_ARRAY);
    m_context.m_surface->deactivate();
    m_device->m_mutex.unlock();
    int isKept = CGOpenGLConfiguration::instance().value(CHBString(textKeepGraphicMemory));
    if (isKept)
        allocateGraphicMemory();
    m_context.m_device->m_mutex.lock();
    m_context.m_surface->prepare(m_context.m_device->m_size);
    checkError(trace, 518);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glEnableClientState(GL_VERTEX_ARRAY);
    m_context.m_device->m_mutex.unlock();
}
