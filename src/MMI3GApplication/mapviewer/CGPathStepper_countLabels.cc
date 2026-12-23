/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SGPathSection {
    char m_name[28];
    short m_from;
    short m_to;
    char m_points[12];
    unsigned m_angle;
    char m_rest[12];
};

int countSectionLabels(const SGPathSection *sections, int count, int *reversedCount, int isByAngle)
    __asm__("FUN_08d04384");

int countSectionLabels(const SGPathSection *sections, int count, int *reversedCount, int isByAngle)
{
    int labels = 0;
    if (reversedCount)
        *reversedCount = 0;
    if (int isValid = sections && count > 0) {
        do {
            if (isByAngle) {
                if (sections->m_angle >= 91 && sections->m_angle <= 269) {
                    labels++;
                    if (reversedCount)
                        ++*reversedCount;
                }
            } else if (sections->m_from < 0) {
                if ((sections->m_to < 0 && sections->m_from < sections->m_to)
                    || (sections->m_to >= 0 && -sections->m_from > sections->m_to))
                    labels += 3;
                labels++;
                if (reversedCount)
                    ++*reversedCount;
            }
            sections++;
        } while (--count > 0);
    }
    return labels;
}
