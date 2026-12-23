/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN22CGGRFramebufferBackendC2Ei=0x0933015c _ZN22CGGRFramebufferBackendD2Ev=0x093301bc _ZdlPv=0x0807e414 _ZTV29CGGR2DFramebufferBackendFloat=0x09a0f1bc _ZN29CGGR2DFramebufferBackendFloat13s_lineDrawersE=0x09a0f274 _ZN29CGGR2DFramebufferBackendFloatC1Ev=0x0932cfd8 _ZN29CGGR2DFramebufferBackendFloatD1Ev=0x0932cf9c _ZN29CGGR2DFramebufferBackendFloatD0Ev=0x0932cf58 _ZN15CGGRPointBufferI10CGGRPointFE7reserveEi=0x0932d310 __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f294");
#define POINTBUFFER_FILE backendFile
#include "CGGR2DFramebufferBackend.h"

template int CGGRPointBuffer<CGGRPointF>::reserve(int capacity);

CGGR2DFramebufferBackendFloat::CGGR2DFramebufferBackendFloat()
    : CGGRFramebufferBackend(16), m_points(backendFile), m_drawLine(s_lineDrawers[0])
{
}

CGGR2DFramebufferBackendFloat::~CGGR2DFramebufferBackendFloat()
{
}

void CGGR2DFramebufferBackendFloat::beginFrame()
{
    CGGRFramebufferBackend::beginFrame();
    m_matrix.setIdentity();
}

void CGGR2DFramebufferBackendFloat::loadIdentity()
{
    m_matrix.setIdentity();
}

void CGGR2DFramebufferBackendFloat::popMatrix()
{
    m_matrix.setIdentity();
}

void CGGR2DFramebufferBackendFloat::enable(int capability)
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

void CGGR2DFramebufferBackendFloat::disable(int capability)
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

void CGGR2DFramebufferBackendFloat::loadMatrix(const CGMatrix3 &matrix)
{
    m_matrix.set(matrix);
}

void CGGR2DFramebufferBackendFloat::multMatrix(const CGMatrix3 &matrix)
{
    m_matrix.set(matrix);
}
