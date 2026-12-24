/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __divdi3_i4=0x0804ab70 */
#include "CGGRSmoothLine.h"

void CGGRFramebufferBackend::drawSmoothStippledLine(const CGGRPointF &from, const CGGRPointF &to)
{
    drawRasterLine<CGGRStipplePaint>(m_raster, m_clip, from, to);
}
