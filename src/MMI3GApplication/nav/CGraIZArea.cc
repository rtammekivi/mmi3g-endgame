/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: abs=0x0804cdac __movstrSI12_i4=0x0804d180 */
#include "CGraIZRouteExpander.h"
#include "rgTrace.h"

extern "C" int abs(int value);

int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
void navAssertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

extern STraceChannel graizAreaTrace __asm__("d_09d669f8");
extern const char graizAreaFormat[] __asm__("s_099241e8");
extern const char graizAreaFile[] __asm__("s_09924218");

struct SGraIZLocalCorner {
    int m_x;
    int m_y;
    int m_z;
};

static inline const int &cornerX(const SGraIZPosition &position)
{
    return position.m_x;
}

static inline const int &cornerY(const SGraIZPosition &position)
{
    return position.m_y;
}

int CGraIZArea::create(const SGraIZPosition *corners)
{
    SGraIZLocalCorner local[4];
    unsigned short i;
    unsigned short next = 1;
    m_isValid = 0;
    m_count = 0;
    for (i = 0; i < 4; i++)
        convertCoordinates(5, cornerX(corners[i]), cornerY(corners[i]), 3, &local[i].m_x, &local[i].m_y);
    rgTrace(&graizAreaTrace, graizAreaFormat,
            local[0].m_x, local[0].m_y,
            local[1].m_x, local[1].m_y,
            local[2].m_x, local[2].m_y,
            local[3].m_x, local[3].m_y);
    for (i = 0; i < 4; i++) {
        int dx = local[next].m_x - local[i].m_x;
        int dy = local[next].m_y - local[i].m_y;
        int normalX = dy;
        int normalY = -dx;
        if (abs(normalX) >= 0xffff && abs(normalY) >= 0xffff)
            navAssertFailed(0, graizAreaFile, 65);
        m_corners[i].m_x = local[i].m_x;
        m_corners[i].m_y = local[i].m_y;
        m_corners[i].m_normalX = normalX;
        m_corners[i].m_normalY = normalY;
        next = (++next == 4) ? 0 : next;
    }
    m_count = 4;
    m_isValid = 1;
    return 1;
}

int CGraIZArea::contains(int x, int y) const
{
    unsigned short i = 0;
    while (m_isValid && m_count > i) {
        int dx = x - m_corners[i].m_x;
        int dy = y - m_corners[i].m_y;
        if (m_corners[i].m_normalX * dx + m_corners[i].m_normalY * dy < 0)
            break;
        i++;
    }
    return m_count == i;
}

int CGraIZArea::contains(const SGraIZPosition *position) const
{
    int isInside = 0;
    if (m_isValid)
        isInside = contains(position->m_x, position->m_y);
    return isInside;
}

void CGraIZArea::intersect() const
{
    SGraIZAreaCorner a;
    SGraIZAreaCorner b;
    a.m_x = m_corners[0].m_x;
    a.m_y = m_corners[0].m_y;
    unsigned short next = 1;
    for (unsigned short i = 0; m_isValid && m_count > i; i++) {
        b.m_x = m_corners[next].m_x;
        while (0)
            ;
        b.m_y = m_corners[next].m_y;
        a = b;
        next = (++next == 4) ? 0 : next;
    }
}
