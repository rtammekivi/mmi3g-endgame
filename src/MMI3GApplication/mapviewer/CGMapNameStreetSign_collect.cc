/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_099ffe4c"
#include "CGMapNameHit.h"
#include "CGMapNameStreetSign.h"

extern "C" float sqrtf(float value);

extern const char noText[] __asm__("d_099ffe78");

int CGMapNameStreetSign::collectNames(const SGMapNamePoint &point, int radius, CGMapObjectSelection *hits)
{
    int isHit = 0;
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        const SGMapNamePoint &position = sign->m_position;
        int left = position.x() - m_anchor.x();
        int top = position.y() - m_anchor.y();
        if (isNearRect(left, top, left + m_size.width() - 1, top + m_size.height() - 1, point, radius)) {
            CGMapNameHit hit(noText);
            hit.m_type = 1;
            hit.m_name = CHBString(m_shape->text());
            hit.m_element = sign->m_element;
            hit.m_tile = (unsigned)sign->m_tile;
            hit.m_id = m_scaleLevel;
            int dx = position.m_x - point.m_x;
            int dy = position.m_y - point.m_y;
            hit.m_distance = (unsigned)sqrtf(dx * dx + dy * dy);
            hits->add(hit);
            isHit = 1;
            break;
        }
    }
    return isHit;
}
