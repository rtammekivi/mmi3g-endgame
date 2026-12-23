/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 _ZN10CGDrawBaseC1Ev=0x09336a64 _ZN9CGDrawBoxC1Eiiii=0x08d0b664 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceGenerateTempTile __asm__("d_09d8a8ec");
extern const char s_baseFailed[] __asm__("s_09a10040");
extern const char s_tempTile[] __asm__("s_09a10060");

void CGDrawJob::generateTempTile(const CGDrawTilePointer &tile, CGDrawObject *object)
{
    CHBTrace trace(&traceGenerateTempTile);
    CGDrawOrigin car;
    const CGDrawVector &position = m_owner->m_carPosition;
    car.m_x = (int)position.m_x;
    car.m_y = (int)position.m_y;
    CGDrawBase base;
    if (!calcBaseShift(tile, car, 14, &base)) {
        trace.warning(s_baseFailed);
        return;
    }
    trace.info(s_tempTile, tile->isPending(), tile->id(), tile->segment());
    m_owner->m_pool->resume(object, 1 << base.m_shift, 0.0f, CGDrawVector(base.m_x, base.m_y),
                            CGDrawBox(tile->left(), tile->top(), tile->right(), tile->bottom()), 3);
    int first = tile->m_data->firstElement(2);
    int last = tile->m_data->lastElement(2);
    CGDrawTrailStyle *style = m_owner->m_styles->m_streets.trail(0);
    if (style) {
        for (int element = first; element <= last; element++) {
            CGDrawOrigin end;
            if (element == last)
                end = car;
            style->draw(element, end, m_owner, tile, base);
        }
    }
    m_owner->m_pool->finish();
}
