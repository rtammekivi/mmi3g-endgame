/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGGlobeRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

struct SGStandardFile {
    int m_0;
};

extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glGetIntegerv(unsigned name, int *values) __asm__("FUN_0804b2c4");
extern "C" void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glCopyTexImage2D(unsigned target, int level, unsigned internalFormat, int x, int y, int width, int height, int border) __asm__("FUN_08049d00");
extern "C" void glTexImage2D(unsigned target, int level, int internalFormat, int width, int height, int border, unsigned format, unsigned type, const void *pixels)
    __asm__("FUN_080490f8");

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceCreateTiles __asm__("d_09d89c58");
extern const char fileCGGlobeRenderer[] __asm__("s_09a094c0");
extern const char textFileError[] __asm__("s_09a09660");
extern const char textError[] __asm__("s_09a09678");
extern const char textInternalFormat[] __asm__("s_09a09690");

enum { GL_TEXTURE_2D = 0xde1, GL_MAX_TEXTURE_SIZE = 0xd33, GL_UNSIGNED_BYTE = 0x1401, GL_RGBA = 0x1908 };
enum { ShadowWidth = 128, ShadowPeriod = 31 };

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCGGlobeRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

void CGGlobeRenderer::createTiles()
{
    CHBTrace trace(&traceCreateTiles);
    checkError(trace, 648);
    int i;
    int largestSize;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &largestSize);
    m_7236 = 0;
    int format = CGOpenGLConfiguration::instance().value(CHBString(textInternalFormat));
    if (m_isCaptured)
        glGenTextures(1, &m_captureTexture);
    glGenTextures(1, &m_ids[0]);
    checkError(trace, 668);
    memTracker.setTexture(m_ids[0]);
    glBindTexture(GL_TEXTURE_2D, m_ids[0]);
    checkError(trace, 672);
    memTracker.allocMglTexImage2D(0, format, m_viewHeight, m_viewHeight, 0, GL_UNSIGNED_BYTE);
    glCopyTexImage2D(GL_TEXTURE_2D, 0, format, 0, 0, m_viewHeight, m_viewHeight, 0);
    checkError(trace, 676);
    if (m_hasLevels) {
        m_lastLevel = 6;
        int size = m_viewHeight / 2;
        for (i = 1; i <= m_lastLevel; i++) {
            glGenTextures(1, &m_ids[i]);
            memTracker.setTexture(m_ids[i]);
            glBindTexture(GL_TEXTURE_2D, m_ids[i]);
            checkError(trace, 689);
            memTracker.allocMglTexImage2D(0, format, size, size, 0, GL_UNSIGNED_BYTE);
            glCopyTexImage2D(GL_TEXTURE_2D, 0, format, 0, 0, size, size, 0);
            size /= 2;
        }
    }
    for (i = 0; i < TileCount; i++) {
        SGGlobeTile &tile = m_tiles[i];
        resetTile(tile);
        if (m_hasBuffer) {
            tile.m_vertices = &m_vertexData[m_verticesPerTile * i * 8];
            tile.m_vertexOffset = m_verticesPerTile * i * 8;
        }
    }
    glGenTextures(1, &m_shadowTexture);
    memTracker.setTexture(m_shadowTexture);
    glBindTexture(GL_TEXTURE_2D, m_shadowTexture);
    unsigned char pixels[ShadowWidth][4];
    for (i = 0; i < ShadowWidth; i++) {
        int value = i * 2;
        unsigned char alpha = value;
        if (value > 255)
            alpha = 255;
        pixels[i][0] = 255;
        pixels[i][1] = 255;
        pixels[i][2] = 255;
        pixels[i][3] = alpha;
        if ((i - 1) % ShadowPeriod == 0) {
            pixels[i][0] = 0;
            pixels[i][1] = 0;
            pixels[i][2] = 255;
            pixels[i][3] = 128;
        }
    }
    memTracker.allocMglTexImage2D(0, GL_RGBA, ShadowWidth, 1, 0, GL_UNSIGNED_BYTE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ShadowWidth, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    checkError(trace, 738);
}
