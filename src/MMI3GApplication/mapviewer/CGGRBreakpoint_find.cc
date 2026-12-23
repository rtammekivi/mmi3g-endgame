/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-guess-branch-probability -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct SGGRBreakpoint {
    float m_position;
    int m_4[6];
};

int upperBound(const SGGRBreakpoint *points, int count, const float &position) __asm__("FUN_092e7274");

inline int isBefore(const float &position, const SGGRBreakpoint &point)
{
    if (point.m_position > position)
        return 0;
    return position > point.m_position;
}

int upperBound(const SGGRBreakpoint *points, int count, const float &position)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int middle = first + half;
        int rest = half;
        if (isBefore(position, points[middle])) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}
