/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c .rodata=0x09a0c5a4 */
#include "CG25DRenderer.h"
#include "CHBTrace.h"

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glPixelStorei(unsigned name, int value) __asm__("FUN_08048e58");
extern "C" void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glTexImage2D(unsigned target, int level, int internalFormat, int width, int height, int border, unsigned format, unsigned type, const void *pixels) __asm__("FUN_080490f8");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glAlphaFunc(unsigned function, float reference) __asm__("FUN_080494e8");
extern "C" void glColorMask(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) __asm__("FUN_0804a1b4");
extern "C" void glStencilFunc(unsigned function, int reference, unsigned mask) __asm__("FUN_080495e4");
extern "C" void glStencilOp(unsigned fail, unsigned depthFail, unsigned pass) __asm__("FUN_0804c604");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern "C" int glGetError() __asm__("FUN_0804b28c");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_GREATER = 0x204,
    GL_ALWAYS = 0x207,
    GL_ALPHA_TEST = 0xbc0,
    GL_BLEND = 0xbe2,
    GL_UNPACK_ALIGNMENT = 0xcf5,
    GL_TEXTURE_2D = 0xde1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_RGBA = 0x1908,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_NEAREST = 0x2600,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern const CHBTraceInfo traceSetupStencil __asm__("d_09d8a310");
extern const char textStencilError[] __asm__("s_09a0c5c4");

void CG25DRenderer::createStencil()
{
    CHBTrace trace(&traceSetupStencil);
    if (!m_stencilTexture) {
        const unsigned char pixels[] = { 0, 0, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255 };
        glPixelStorei(GL_UNPACK_ALIGNMENT, 2);
        glGenTextures(1, &m_stencilTexture);
        glBindTexture(GL_TEXTURE_2D, m_stencilTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    } else {
        glBindTexture(GL_TEXTURE_2D, m_stencilTexture);
    }
    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    float width = m_context.surface()->size().width();
    float height = m_context.surface()->size().height();
    const float vertices[] = { -1, -1, 1, -1, -1, 1, 1, 1 };
    const float coordinates[] = { 0, 0, width * 0.5f, 0, 0, height * 0.5f, width * 0.5f, height * 0.5f };
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glAlphaFunc(GL_GREATER, 0.5f);
    glColorMask(0, 0, 0, 0);
    glStencilFunc(GL_ALWAYS, 1, ~0u);
    glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glTexCoordPointer(2, GL_FLOAT, 0, coordinates);
    glVertexPointer(2, GL_FLOAT, 0, vertices);
    glDepthMask(0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glColorMask(1, 1, 1, 1);
    glDisable(GL_ALPHA_TEST);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDepthMask(1);
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    int error = glGetError();
    if (error)
        trace.error(textStencilError, glErrorName(error));
}
