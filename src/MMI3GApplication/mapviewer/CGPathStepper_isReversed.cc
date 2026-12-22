/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SGPathSection {
    char m_section[28];
    short m_from;
    short m_to;
    char m_points[28];
};

class CGPathStepper {
public:
    int isReversed(const SGPathSection *sections, int count) __asm__("FUN_08d0431a");
};

int CGPathStepper::isReversed(const SGPathSection *sections, int count)
{
    if (int valid = sections && count > 0) {
        int reversed = 0;
        int left = count;
        do {
            if (sections->m_from < 0) {
                if ((sections->m_to < 0 && sections->m_from < sections->m_to)
                    || (sections->m_to >= 0 && -sections->m_from > sections->m_to))
                    return 1;
                reversed++;
            }
            sections++;
        } while (--left > 0);
        return reversed >= (count + 1) / 2;
    }
    return 0;
}
