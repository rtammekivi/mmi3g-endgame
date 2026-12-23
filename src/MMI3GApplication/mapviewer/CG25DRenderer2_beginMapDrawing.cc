/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 */
#include "CG25DRenderer2.h"
#include "CHBTrace.h"

extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");

enum {
    GL_CULL_FACE = 0xb44,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_FLAT = 0x1d00,
    GL_VERTEX_ARRAY = 0x8074
};

extern const CHBTraceInfo traceSwitchRenderToMap __asm__("d_09d8a210");
extern const char textRenderingTo[] __asm__("s_09a0c048");

void CG25DRenderer2::beginMapDrawing()
{
    CHBTrace trace(&traceSwitchRenderToMap);
    trace.info(textRenderingTo, m_surfaceArea.x(), m_surfaceArea.y(), m_surfaceArea.right(), m_surfaceArea.bottom());
    m_context.graphics()->makeCurrent(m_target.m_buffer);
    m_painter->begin(m_target.m_buffer);
    if (isEmpty(m_surfaceArea.size()))
        hbAssertFailed(552, fileCG25DRenderer2);
    else
        m_painter->setViewport(m_surfaceArea.x(), m_target.m_buffer->visibleSize().height() - m_surfaceArea.bottom(), m_surfaceArea.size().width(), m_surfaceArea.size().height());
    m_painter->setMatrixMode(GL_PROJECTION);
    m_painter->loadIdentity();
    m_painter->loadMatrix(m_projectionMatrix);
    m_painter->setMatrixMode(GL_MODELVIEW);
    m_painter->loadIdentity();
    float width = m_surfaceArea.size().width();
    float height = m_surfaceArea.size().height();
    float x = m_camera.offset().x() - width * 0.5f;
    float y = m_camera.offset().y() - height * 0.5f;
    m_painter->translate(width * -0.5f - x, height * -0.5f - y, 0);
    m_painter->disable(GL_CULL_FACE);
    m_painter->disable(GL_BLEND);
    glEnableClientState(GL_VERTEX_ARRAY);
    m_painter->disable(GL_DEPTH_TEST);
    glDepthMask(0);
    glShadeModel(GL_FLAT);
}
