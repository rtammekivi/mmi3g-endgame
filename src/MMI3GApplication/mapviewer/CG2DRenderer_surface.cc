/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 */
#include "CG2DRenderer.h"

class CGGRTextureName {
public:
    void release() __asm__("FUN_092cf0cc");
    ~CGGRTextureName() { release(); }

private:
    unsigned m_name;
};

extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void resetGraphics(CGAGLQnx *graphics) __asm__("FUN_08d0a9fc");

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_NICEST = 0x1102,
    GL_FLAT = 0x1d00,
    GL_VERTEX_ARRAY = 0x8074
};

extern const char textOpenGL[] __asm__("s_09a0cd08");

void CG2DRenderer::releaseTexture(CGGRTextureName *texture)
{
    CGMemTrackerScope scope(textOpenGL);
    EGLContext context = m_surface.m_eglContext;
    memTracker.addContext(context, m_context.graphics()->colorDepth(&m_surface));
    delete texture;
}

void CG2DRenderer::beginDrawing(int isReset)
{
    if (isReset)
        resetGraphics(m_context.graphics());
    m_buffer.beginDrawing(&m_surface);
    m_context.graphics()->makeCurrent(&m_surface);
    glDisable(GL_CULL_FACE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glEnableClientState(GL_VERTEX_ARRAY);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(0);
    glShadeModel(GL_FLAT);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    m_buffer.endDrawing(&m_surface);
}
