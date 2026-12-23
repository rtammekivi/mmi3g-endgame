/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc memcpy=0x08049910 _ZN10CGDrawAreaC1ERKS_=0x08121ba0 _ZN10CGDrawBaseC1ERK12CGDrawOriginj=0x09336a88 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCalcBaseShift __asm__("d_09d8a91c");
extern const char s_boundingBox[] __asm__("s_09a0ffe8");
extern const char s_baseShift[] __asm__("s_09a1001c");

static inline void swap(int &first, int &second)
{
    int other = first;
    first = second;
    second = other;
}

int CGDrawJob::calcBaseShift(const CGDrawTilePointer &tile, const CGDrawPoint &point, unsigned shift,
                             CGDrawBase *base) const
{
    CHBTrace trace(&traceCalcBaseShift);
    CGDrawArea area(tile->m_area);
    if (area.m_width == 0 && area.m_height == 0) {
        trace.error(s_boundingBox, area.m_width, area.m_height);
        return 0;
    }
    int left = area.m_x;
    int top = area.m_y;
    int right = left + area.m_width;
    int bottom = top + area.m_height;
    if (left > right)
        swap(right, left);
    if (top > bottom)
        swap(bottom, top);
    if (point.m_x || point.m_y) {
        if (point.m_x < left)
            left = point.m_x;
        else if (point.m_x > right)
            right = point.m_x;
        if (point.m_y < top)
            top = point.m_y;
        else if (point.m_y > bottom)
            bottom = point.m_y;
    }
    int size = bottom - top;
    int width = right - left;
    if (size < width)
        size = width;
    unsigned bits = 32;
    do {
        bits--;
    } while (!(((unsigned)size >> bits) & 1));
    shift = bits > shift ? bits - shift : 0;
    CGDrawOrigin origin(left, top);
    *base = CGDrawBase(origin, shift);
    do {
        trace.info(s_baseShift, origin.m_x, origin.m_y, shift);
    } while (0);
    return 1;
}
