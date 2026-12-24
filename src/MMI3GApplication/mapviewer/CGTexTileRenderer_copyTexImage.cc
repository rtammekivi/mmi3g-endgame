/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 glBindTexture=0x0804c1a4 glCopyTexImage2D=0x08049d00 glCopyTexSubImage2D=0x0804aa90 glEnableClientState=0x080499d4 glDisableClientState=0x0804c658 glEnable=0x0804c1f8 glDisable=0x08049ff4 glTexCoordPointer=0x08048c44 glVertexPointer=0x0804b5b8 glDrawArrays=0x08049e50 _ZZNK17CGTexTileRenderer12copyTexImageEjiiiiE6format=0x09d8a6d0 _ZGVZNK17CGTexTileRenderer12copyTexImageEjiiiiE6format=0x09d8a6c0 */
#include "CGTexTileRenderer.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
void glBindTexture(unsigned target, unsigned texture);
void glCopyTexImage2D(unsigned target, int level, unsigned format, int x, int y, int width, int height, int border);
void glCopyTexSubImage2D(unsigned target, int level, int toX, int toY, int x, int y, int width, int height);
void glEnableClientState(unsigned array);
void glDisableClientState(unsigned array);
void glEnable(unsigned capability);
void glDisable(unsigned capability);
void glTexCoordPointer(int size, unsigned type, int stride, const void *data);
void glVertexPointer(int size, unsigned type, int stride, const void *data);
void glDrawArrays(unsigned mode, int first, int count);
}

class CGOpenGLConfiguration {
public:
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

const CGOpenGLConfiguration *openGLConfiguration() __asm__("FUN_08d0d4dc");
void setTextureParameter(unsigned target, unsigned name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(unsigned target, unsigned name, int value) __asm__("FUN_08cf92a4");

extern const CHBTraceInfo traceCopyTexImage __asm__("d_09d8a654");
extern const char s_textureInternalFormat[] __asm__("s_09a0e31c");

enum {
    TEXTURE_2D = 0x0de1,
    TEXTURE_MIN_FILTER = 0x2801,
    TEXTURE_LINEAR = 0x2601,
    TEXTURE_ENVIRONMENT = 0x2300,
    TEXTURE_ENVIRONMENT_MODE = 0x2200,
    TEXTURE_REPLACE = 0x1e01,
    TEXTURE_COORDINATES = 0x8078,
    UNSIGNED_BYTES = 0x1401,
    SHORTS = 0x1402,
    FLOATS = 0x1406,
    TRIANGLE_STRIP = 5
};

static inline int hasPixels(int width, int height)
{
    return width > 0 || height > 0;
}

void CGTexTileRenderer::copyTexImage(unsigned texture, int x, int y, int width, int height) const
{
    CHBTrace trace(&traceCopyTexImage);
    static const int format = openGLConfiguration()->value(s_textureInternalFormat);
    openGLState.addTexture(texture);
    glBindTexture(TEXTURE_2D, texture);
    openGLState.addTextureImage(0, format, width, height, 0, UNSIGNED_BYTES);
    glCopyTexImage2D(TEXTURE_2D, 0, format, x, y, width, height, 0);
    if (m_borderBits > 0) {
        setTextureParameter(TEXTURE_2D, TEXTURE_MIN_FILTER, TEXTURE_LINEAR);
        setTextureEnvironment(TEXTURE_ENVIRONMENT, TEXTURE_ENVIRONMENT_MODE, TEXTURE_REPLACE);
        glEnableClientState(TEXTURE_COORDINATES);
        glEnable(TEXTURE_2D);
        short top = y;
        float right = 1.0f;
        float bottom = 1.0f;
        int level = 1;
        short levelWidth = width >> 1;
        short levelHeight = height >> 1;
        for (; level <= m_borderBits; level++) {
            short vertices[8] = {x, top, x + levelWidth, top, x, top + levelHeight, x + levelWidth, top + levelHeight};
            float coordinates[8] = {0.0f, 0.0f, right, 0.0f, 0.0f, bottom, right, bottom};
            glTexCoordPointer(2, FLOATS, 0, coordinates);
            glVertexPointer(2, SHORTS, 0, vertices);
            glDrawArrays(TRIANGLE_STRIP, 0, 4);
            if (level == 1) {
                glBindTexture(TEXTURE_2D, m_borderTexture);
                openGLState.addTexture(m_borderTexture);
                openGLState.addTextureImage(0, format, levelWidth, levelHeight, 0, UNSIGNED_BYTES);
                glCopyTexImage2D(TEXTURE_2D, 0, format, x, top, levelWidth, levelHeight, 0);
                setTextureParameter(TEXTURE_2D, TEXTURE_MIN_FILTER, TEXTURE_LINEAR);
            } else {
                glCopyTexSubImage2D(TEXTURE_2D, 0, 0, 0, x, top, levelWidth, levelHeight);
                right *= 0.5f;
                bottom *= 0.5f;
            }
            top = top + levelHeight;
            levelWidth >>= 1;
            levelHeight >>= 1;
        }
        openGLState.addTexture(texture);
        glBindTexture(TEXTURE_2D, texture);
        top = y;
        width >>= 1;
        height >>= 1;
        levelWidth = width;
        levelHeight = height;
        for (level = 1; level <= m_borderBits; level++) {
            openGLState.addTextureImage(level, format, levelWidth, levelHeight, 0, UNSIGNED_BYTES);
            glCopyTexImage2D(TEXTURE_2D, level, format, x, top, levelWidth, levelHeight, 0);
            top += levelHeight;
            levelWidth >>= 1;
            levelHeight >>= 1;
        }
        for (; hasPixels(levelWidth, levelHeight); level++) {
            openGLState.addTextureImage(level, format, levelWidth > 0 ? levelWidth : 1, levelHeight > 0 ? levelHeight : 1, 0,
                                        UNSIGNED_BYTES);
            glCopyTexImage2D(TEXTURE_2D, level, format, x, top, levelWidth > 0 ? levelWidth : 1,
                             levelHeight > 0 ? levelHeight : 1, 0);
            levelWidth >>= 1;
            levelHeight >>= 1;
        }
        glDisable(TEXTURE_2D);
        glDisableClientState(TEXTURE_COORDINATES);
    }
}
