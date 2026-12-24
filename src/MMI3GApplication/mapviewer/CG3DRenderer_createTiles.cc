/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CG3DRenderer.h"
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
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern SGStandardFile standardError __asm__("d_09a61720");
extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceCreateTiles __asm__("d_09d8a0d0");
extern const char textFileError[] __asm__("s_09a0a7ac");
extern const char textError[] __asm__("s_09a0a7c4");
extern const char textInternalFormat[] __asm__("s_09a0a804");
extern const char textStripes[] __asm__("s_09a0a81c");

enum {
    GL_TEXTURE_2D = 0xde1,
    GL_MAX_TEXTURE_SIZE = 0xd33,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801
};
enum { BufferedKind = 3 };

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCG3DRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

void CG3DRenderer::createTiles()
{
    CHBTrace trace(&traceCreateTiles);
    checkError(trace, 725);
    int i;
    int largestSize;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &largestSize);
    int format = CGOpenGLConfiguration::instance().value(CHBString(textInternalFormat));
    if (m_context.m_surface->kind() == BufferedKind) {
        m_fogKind = BufferedKind;
        m_hasLevels = 0;
    }
    if (m_buffered) {
        glGenTextures(1, &m_4420);
        m_context.m_surface->bind(m_target);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    } else {
        m_lastLevel = 0;
        trace.info(textStripes, m_stripeCount);
        int stripes = m_stripeCount;
        if (stripes == 8)
            stripes = 12;
        for (i = 0; i < stripes; i++) {
            int texture = (m_lastLevel + 1) * i;
            glGenTextures(1, &m_ids[texture]);
            checkError(trace, 766);
            memTracker.setTexture(m_ids[texture]);
            glBindTexture(GL_TEXTURE_2D, m_ids[texture]);
            checkError(trace, 770);
            memTracker.allocMglTexImage2D(0, format, m_textureLength / 16, m_textureLength, 0, GL_UNSIGNED_BYTE);
            if (m_stripeCount != 1)
                glCopyTexImage2D(GL_TEXTURE_2D, 0, format, 0, 0, m_textureLength / 8, m_textureLength, 0);
            else
                glCopyTexImage2D(GL_TEXTURE_2D, 0, format, 0, 0, m_textureLength, m_textureLength, 0);
            checkError(trace, 786);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            if (m_hasLevels) {
                int width = m_textureLength / 2;
                if (m_stripeCount != 1)
                    width = 64;
                int height = m_textureLength / 2;
                for (int level = 1; level <= m_lastLevel; level++) {
                    int id = texture + level;
                    glGenTextures(1, &m_ids[id]);
                    memTracker.setTexture(m_ids[id]);
                    glBindTexture(GL_TEXTURE_2D, m_ids[id]);
                    checkError(trace, 805);
                    memTracker.allocMglTexImage2D(0, format, width, height, 0, GL_UNSIGNED_BYTE);
                    glCopyTexImage2D(GL_TEXTURE_2D, 0, format, 0, 0, width, height, 0);
                    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    width /= 2;
                    height /= 2;
                }
            }
        }
    }
    int count = 187;
    if (m_stripeCount != 1)
        count = 176;
    int borderOffset = m_cornerCount * count * 8;
    for (i = 0; i < count; i++) {
        SG3DTile &tile = m_tiles[i];
        reset(tile);
        tile.m_36 = (int)&m_vertexCounts[m_cornerCount * i * 8];
        tile.m_40 = (int)&m_vertexCounts[borderOffset + m_borderCount * i * 8];
        tile.m_44 = m_cornerCount * i * 8;
    }
    checkError(trace, 873);
}
