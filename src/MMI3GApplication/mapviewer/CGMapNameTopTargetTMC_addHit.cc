/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a005e0"
#include "CGMapNameHit.h"
#include "CHBTrace.h"
#include "CGMapNameTopTargetTMC.h"

extern "C" float sqrtf(float value);

extern const CHBTraceInfo traceAddHit __asm__("d_09d85d48");
extern const char noText[] __asm__("d_09a006cc");
extern const char displayRectFormat[] __asm__("s_09a006d0");
extern const char displayPositionFormat[] __asm__("s_09a006ec");
extern const char geoFormat[] __asm__("s_09a00700");

int CGMapNameTopTargetTMC::addHit(CGMapObjectSelection *hits, const SGMapNamePoint &point, const CGMapNameRect *rect)
{
    CHBTrace trace(&traceAddHit);
    CGMapNameHit hit(noText);
    hit.m_name = CHBString(noText);
    if (m_type == 9) {
        hit.m_tile = (unsigned)m_id;
        hit.m_44 = m_id;
        hit.m_type = 4;
    } else {
        hit.m_type = 3;
    }
    hit.m_element = m_index;
    hit.m_id = m_id;
    const SGMapNamePoint &geoPosition = m_geoPosition;
    hit.m_longitude = geoPosition.m_x;
    hit.m_latitude = geoPosition.m_y;
    hit.m_56 = 0;
    hit.m_60 = m_80;
    if (rect) {
        hit.m_area = *rect;
        trace.info(displayRectFormat, rect->x(), rect->y(), rect->right(), rect->bottom());
        trace.info(displayPositionFormat, m_position.m_x, m_position.m_y);
    }
    trace.info(geoFormat, geoPosition.m_x, geoPosition.m_y);
    int dx = m_position.m_x - point.m_x;
    int dy = m_position.m_y - point.m_y;
    hit.m_distance = (unsigned)sqrtf(dx * dx + dy * dy);
    hits->add(hit);
    return 1;
}
