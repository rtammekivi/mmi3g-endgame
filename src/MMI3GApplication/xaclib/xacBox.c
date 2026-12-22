/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

typedef struct {
    SXacPos m_low;
    SXacPos m_high;
} SXacBox;

int xacCrossesLine(const SXacPos *from, const SXacPos *to, int x1, int y1, int x2, int y2) __asm__("FUN_082711f0");
int xacCrossesBox(const SXacBox *box, const SXacPos *from, const SXacPos *to) __asm__("FUN_08271290");
extern const char g_boxCases[] __asm__("d_09432568");

int xacCrossesLine(const SXacPos *from, const SXacPos *to, int x1, int y1, int x2, int y2)
{
    int dx = to->m_x - from->m_x;
    int dy = to->m_y - from->m_y;
    int fy = y1 - from->m_y;
    int fx = x1 - from->m_x;
    long long whole = (long long)dy * (x2 - x1) - (long long)dx * (y2 - y1);
    long long part = (long long)dx * fy - (long long)dy * fx;

    if (whole < 0) {
        whole = -whole;
        part = -part;
    }
    if (part < 0 || part > whole)
        return 0;
    return 1;
}

int xacCrossesBox(const SXacBox *box, const SXacPos *from, const SXacPos *to)
{
    int index = 0;

    if (from->m_x > box->m_high.m_x)
        index = 54;
    else if (from->m_x >= box->m_low.m_x)
        index = 27;
    if (from->m_y > box->m_high.m_y)
        index += 18;
    else if (from->m_y >= box->m_low.m_y)
        index += 9;
    if (to->m_x > box->m_high.m_x)
        index += 6;
    else if (to->m_x >= box->m_low.m_x)
        index += 3;
    if (to->m_y > box->m_high.m_y)
        index += 2;
    else if (to->m_y >= box->m_low.m_y)
        index += 1;
    switch (g_boxCases[index]) {
    case 2:
        return xacCrossesLine(from, to, box->m_low.m_x, box->m_high.m_y, box->m_high.m_x, box->m_low.m_y);
    case 3:
        return xacCrossesLine(from, to, box->m_low.m_x, box->m_low.m_y, box->m_high.m_x, box->m_high.m_y);
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}
