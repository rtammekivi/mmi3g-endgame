/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN22CGGRFramebufferBackendC2Ei=0x0933015c _ZN22CGGRFramebufferBackendD2Ev=0x093301bc _ZdlPv=0x0807e414 _ZTV29CGGR2DFramebufferBackendFixed=0x09a0f2b8 _ZN29CGGR2DFramebufferBackendFixed13s_lineDrawersE=0x09a0f370 _ZN29CGGR2DFramebufferBackendFixedC1Ev=0x0932e36c _ZN29CGGR2DFramebufferBackendFixedD1Ev=0x0932e330 _ZN29CGGR2DFramebufferBackendFixedD0Ev=0x0932e2ec __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f390");
#define POINTBUFFER_FILE backendFile
#include "CGGR2DFramebufferBackend.h"

CGGR2DFramebufferBackendFixed::CGGR2DFramebufferBackendFixed()
    : CGGRFramebufferBackend(16), m_points(backendFile), m_drawLine(s_lineDrawers[0])
{
}

CGGR2DFramebufferBackendFixed::~CGGR2DFramebufferBackendFixed()
{
}

void CGGR2DFramebufferBackendFixed::beginFrame()
{
    CGGRFramebufferBackend::beginFrame();
    m_matrix.setIdentity();
}

void CGGR2DFramebufferBackendFixed::enable(int capability)
{
    switch (capability) {
    case GL_LINE_SMOOTH:
        m_flags.set(8);
        break;
    case GL_LINE_STIPPLE:
        m_flags.set(16);
        break;
    default:
        return;
    }
    selectLineDrawer();
}

void CGGR2DFramebufferBackendFixed::disable(int capability)
{
    switch (capability) {
    case GL_LINE_SMOOTH:
        m_flags.clear(8);
        break;
    case GL_LINE_STIPPLE:
        m_flags.clear(16);
        break;
    default:
        return;
    }
    selectLineDrawer();
}

void CGGR2DFramebufferBackendFixed::loadMatrix(const CGMatrix3 &matrix)
{
    m_matrix.set(matrix);
}

void CGGR2DFramebufferBackendFixed::multMatrix(const CGMatrix3 &matrix)
{
    m_matrix.set(matrix);
}
