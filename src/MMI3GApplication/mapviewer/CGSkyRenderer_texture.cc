/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#include "CGGMemTracker.h"
#include "CHBTrace.h"

enum {
    GL_TEXTURE_2D = 0xde1,
    GL_RGB = 0x1907,
    GL_UNSIGNED_SHORT_5_6_5 = 0x8363
};

class CGSkySurface {
public:
    void setConfiguration(int configuration) __asm__("FUN_08d075c4");
    void resetConfiguration() __asm__("FUN_08d075d2");
};

class CGSkyImage {
public:
    int width() const __asm__("FUN_08d0f238");
    int height() const __asm__("FUN_08d0f248");
    void pixels(unsigned short *&pixels, void *&palette, int kind, int &isOwned) const __asm__("FUN_08d0f258");

    int m_0[4];
    int m_id;
};

class CGSkyRenderer {
public:
    void loadTexture(const CGSkyImage *image) __asm__("FUN_092ecfe0");

private:
    unsigned m_texture;
    int m_4;
    int m_configuration;
    CGSkySurface *m_surface;
};

void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
void glBindTexture(int target, unsigned texture) __asm__("FUN_0804c1a4");
void glTexImage2D(int target, int level, int internalFormat, int width, int height, int border, int format, int type, const void *pixels) __asm__("FUN_080490f8");
unsigned glGetError() __asm__("FUN_0804b28c");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceLoadTexture __asm__("d_09d89d10");
extern const char textImage[] __asm__("s_09a09e98");
extern const char fileCGSkyRenderer[] __asm__("s_09a09eb0");
extern const char textErrorBefore[] __asm__("s_09a09ec4");
extern const char textErrorAfter[] __asm__("s_09a09eec");

void CGSkyRenderer::loadTexture(const CGSkyImage *image)
{
    CHBTrace trace(&traceLoadTexture);
    glGenTextures(1, &m_texture);
    memTracker.setTexture(m_texture);
    glBindTexture(GL_TEXTURE_2D, m_texture);
    int width = image->width();
    int height = image->height();
    trace.info(textImage, image->m_id, width, height);
    int isOwned;
    unsigned short *pixels = 0;
    void *palette = 0;
    image->pixels(pixels, palette, 0, isOwned);
    if (palette)
        hbAssertFailed(524, fileCGSkyRenderer);
    if (!pixels) {
        hbAssertFailed(526, fileCGSkyRenderer);
    } else {
        unsigned error = glGetError();
        if (error)
            trace.error(textErrorBefore, error);
        memTracker.allocMglTexImage2D(0, GL_RGB, width, height, 0, GL_UNSIGNED_SHORT_5_6_5);
        if (m_surface)
            m_surface->setConfiguration(m_configuration);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, pixels);
        if (m_surface)
            m_surface->resetConfiguration();
        if (isOwned && pixels)
            delete[] pixels;
        error = glGetError();
        if (error)
            trace.error(textErrorAfter, error);
    }
}
