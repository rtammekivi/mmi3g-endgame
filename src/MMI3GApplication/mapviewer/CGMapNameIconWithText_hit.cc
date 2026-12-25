/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN13CGMapNameRectC1Ev=0x080bbd60 */
#define MAPNAME_FILE "s_09a008a8"
#include "CGMapNameHit.h"
#include "CGMapNameIconWithText.h"

extern const char noIconText[] __asm__("d_09a00914");

int CGMapNameIconWithText::addResult(CGMapNameContext *view, void *result, const SGMapNamePoint &point)
{
    CGMapNameHit hit(noIconText);
    CGMapNameRect rect;
    boundingRect(rect, view);
    hit.m_type = 2;
    hit.m_name = CHBString(m_text->name());
    hit.m_id = shownPriority();
    hit.m_element = m_element;
    hit.m_tile = (unsigned)m_tile;
    hit.m_longitude = m_geoPosition.m_x;
    hit.m_latitude = m_geoPosition.m_y;
    hit.m_distance = distanceToRect(point, rect.m_origin, rect.m_size.width(), rect.m_size.height());
    static_cast<CGMapObjectSelection *>(result)->add(hit);
    return 1;
}
