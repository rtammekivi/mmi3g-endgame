/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListIiEixEi=0x080d3950 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#include "CGGlobeRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

struct SGStandardFile {
    int m_0;
};

extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");

enum { GL_ARRAY_BUFFER = 0x8892, GL_STATIC_DRAW = 0x88e4 };

extern const CHBTraceInfo traceWakeup __asm__("d_09d89c88");
extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const char textGlobeTextures[] __asm__("s_09a09650");
extern const char textFileError[] __asm__("s_09a09660");
extern const char textError[] __asm__("s_09a09678");
extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glBufferDataOES)(unsigned target, int size, const void *data, unsigned usage) __asm__("d_09a5af74");
extern void (*glGenBuffersOES)(int amount, unsigned *buffers) __asm__("d_09a5af68");

template <> const int &CHBList<int>::operator[](int index) const;

class CGGMemScope {
public:
    CGGMemScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGGMemScope() { memTracker.popConsumer(); }
};

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCGGlobeRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

void CGGlobeRenderer::wakeup()
{
    CHBTrace trace(&traceWakeup);
    m_target.m_mutex.lock();
    m_context.m_surface->prepare(m_target.m_size);
    m_hasBufferObjects = glBindBufferOES != 0;
    checkError(trace, 548);
    CGGMemScope scope(textGlobeTextures);
    int configuration = (*m_configurations)[2];
    m_context.m_surface->setConfiguration(configuration);
    createTiles();
    checkError(trace, 555);
    if (m_hasBuffer && m_hasBufferObjects) {
        glGenBuffersOES(1, &m_buffer);
        memTracker.setBuffer(m_buffer);
        glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
        memTracker.allocMglBufferDataOES(m_vertexData.count() * 4);
        glBufferDataOES(GL_ARRAY_BUFFER, m_vertexData.count() * 4, 0, GL_STATIC_DRAW);
        checkError(trace, 566);
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
    }
    checkError(trace, 570);
    m_context.m_surface->resetConfiguration();
    m_context.m_surface->deactivate();
    m_target.m_mutex.unlock();
    if (m_context.m_nameView) {
        m_context.m_nameView->setContext(1);
        m_context.m_nameView->setDevice(m_context.m_device);
        m_rectState.m_rect = SGGlobePixelRect();
    }
}
