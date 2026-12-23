/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 */
#define MAPNAME_FILE "s_099ffe4c"
#define CHBSTRING_IMPL
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CHBString.h"
struct CGMapPoiInfo {
    int m_type;
    CHBString m_name;
    CHBString m_8;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    int m_id;
    unsigned short m_element;
    unsigned long long m_tile;
    int m_44[5];
    unsigned m_distance;
    int m_68[5];
};
#include "CGMapNameStreetSign.h"

extern "C" float sqrtf(float value);

int CGMapNameStreetSign::describe(CGMapPoiInfo *info, const SGMapNamePoint &point, int index)
{
    if (!m_signs)
        return 0;
    info->m_type = 1;
    info->m_name = CHBString(m_shape->text());
    info->m_element = m_signs->m_element;
    info->m_tile = (unsigned)m_signs->m_tile;
    info->m_id = m_scaleLevel;
    if (index >= 0) {
        SGMapStreetSign *sign = m_signs;
        while (((index > 0) & (sign != 0)) != 0) {
            sign = sign->m_next;
            index--;
        }
        if (sign) {
            int dx = sign->m_position.m_x - point.m_x;
            int dy = sign->m_position.m_y - point.m_y;
            info->m_distance = sqrtf(dx * dx + dy * dy);
        }
    }
    return 1;
}
