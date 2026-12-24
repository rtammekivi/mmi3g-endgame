/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGGRTile.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePainter __asm__("d_09da9ce8");
extern const char textRectangle[] __asm__("s_09a27530");

void CGGRPainter::traceRectangle(SGGRPosition from, SGGRPosition to, SGGRColor color, int width) const
{
    CHBTrace trace(&tracePainter);
    trace.info(textRectangle, from.x(), from.y(), to.x(), to.y(), color.components().m_red, color.components().m_green, color.components().m_blue, width, m_frame);
}

struct SGGRCorner {
    int m_x;
    int m_y;
};

static inline SGGRPosition position(SGGRCorner corner)
{
    return SGGRPosition(corner.m_x, corner.m_y);
}

static inline SGGRPosition position(const SGGRPoint &point)
{
    return SGGRPosition((int)point.x(), (int)point.y());
}

template <class T> inline void CGGRPainter::traceCorners(const T &from, const T &to, SGGRColor color, int width) const
{
    traceRectangle(position(from), position(to), color, width);
}

void CGGRPainter::drawRectangle(const SGGRPosition &from, const SGGRPosition &to, SGGRColor color, int width)
{
    traceCorners(reinterpret_cast<const SGGRCorner &>(from), reinterpret_cast<const SGGRCorner &>(to), color, width);
}

void CGGRPainter::drawRectangle(const SGGRPoint &from, const SGGRPoint &to, SGGRColor color, int width)
{
    traceCorners(from, to, color, width);
}
