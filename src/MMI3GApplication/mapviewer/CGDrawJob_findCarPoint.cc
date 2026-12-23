/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc memcpy=0x08049910 abs=0x0804cdac */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFindCarPoint __asm__("d_09d8a8f8");
extern const char s_noCarPosition[] __asm__("s_09a0fc58");
extern const char s_rawRoute[] __asm__("s_09a0fc68");
extern const char s_oldRoute[] __asm__("s_09a0fca4");


int CGDrawJob::findCarPoint(const CGDrawTilePointer &tile, unsigned short &element, unsigned short &first,
                            unsigned short &second, CGDrawShapePoint &position) const
{
    CGDrawRouteId id;
    CHBTrace trace(&traceFindCarPoint);
    int updates;
    int index;
    if (!m_owner->m_route->carPosition(id, updates, index, position)) {
        trace.warning(s_noCarPosition);
        return -1;
    }
    if (trace.isEnabled(8)) {
        char text[36];
        trace.info(s_rawRoute, position.m_position.m_x, position.m_position.m_y, id.toString(text), index, updates);
    }
    CGDrawRouteId tileId(tile->routeId());
    if (!(tileId == id) || updates != tile->m_source->info().m_routeUpdates) {
        trace.warning(s_oldRoute);
        return -1;
    }
    int current = index;
    int relation = tile->locate(current, position, element, first, second);
    return relation;
}
