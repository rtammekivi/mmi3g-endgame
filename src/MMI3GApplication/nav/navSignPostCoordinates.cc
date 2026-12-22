/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 abs=0x0804cdac */
#include "navSignPosts.h"

struct SMapArea {
    int m_0[3];
};

struct SMapAreas {
    SMapArea m_first;
    SMapArea m_second;
};

struct SMapPoint {
    int m_x;
    int m_y;
    unsigned char m_8;
    unsigned char m_9;
    short m_level;
};

void moveArea(SMapArea *area, int offset) __asm__("FUN_0827c3d8");

void setAreas(SMapAreas *self, const SMapArea *first, const SMapArea *second) __asm__("FUN_082c3034");
void initPoint(SMapPoint *const self, int x, int y, short level) __asm__("FUN_082c3108");
SMapArea movedArea(const SMapArea *self, int offset) __asm__("FUN_082c3184");
int isNearPoint(void *self, const SMapPoint *point, int x, int y) __asm__("FUN_082c331c");

void setAreas(SMapAreas *self, const SMapArea *first, const SMapArea *second)
{
    self->m_first = *first;
    self->m_second = *second;
}

void initPoint(SMapPoint *const self, int x, int y, short level)
{
    self->m_x = x;
    self->m_y = y;
    self->m_8 = self->m_9 = 0;
    self->m_level = level;
}

SMapArea movedArea(const SMapArea *self, int offset)
{
    SMapArea area = *self;
    moveArea(&area, offset);
    return area;
}

int isNearPoint(void *self, const SMapPoint *point, int x, int y)
{
    int isNear = 0;
    if (abs(point->m_x - x) <= 1 && abs(point->m_y - y) <= 1)
        isNear = 1;
    return isNear;
}
