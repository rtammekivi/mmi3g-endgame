/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x09a0c554 memcpy=0x08049910 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 */
#include "CG25DRenderer.h"

extern "C" void glViewport(int x, int y, int width, int height) __asm__("FUN_0804a3ac");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glLoadMatrixf(const float *matrix) __asm__("FUN_0804ada0");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");

enum {
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_DIFFUSE = 0x1201,
    GL_POSITION = 0x1203,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702,
    GL_FLAT = 0x1d00,
    GL_LIGHT0 = 0x4000,
    GL_VERTEX_ARRAY = 0x8074
};

void CG25DRenderer::beginDrawing()
{
    m_context.graphics()->makeCurrent((CGSurfaceQnx *)m_context.m_device);
    CGSurfaceQnx *surface = (CGSurfaceQnx *)m_context.m_device;
    glViewport(0, surface->m_visibleSize.m_height - surface->m_size.m_height, surface->m_size.m_width, surface->m_size.m_height);
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glLoadMatrixf(m_projectionMatrix);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    const float diffuse[] = {0.8f, 0.8f, 0.8f, 1};
    const float position[] = {-1, -2, 2, 0};
    glLightfv(GL_LIGHT0, GL_POSITION, position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLoadMatrixf(m_viewMatrix);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glEnableClientState(GL_VERTEX_ARRAY);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(0);
    glShadeModel(GL_FLAT);
}
