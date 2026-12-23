/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 */
#include "CG3DRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

struct SGStandardFile {
    int m_0;
};

extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glDeleteTextures(int amount, const unsigned *textures) __asm__("FUN_0804cbd0");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glDeleteBuffersOES)(int amount, const int *buffers) __asm__("d_09a5af6c");

enum { GL_ARRAY_BUFFER = 0x8892 };

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern const CHBTraceInfo traceFreeGraphicMemory __asm__("d_09d8a088");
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
    if (m_surface) {
        m_context.m_surface->release(m_target.m_size);
        m_surface = 0;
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
