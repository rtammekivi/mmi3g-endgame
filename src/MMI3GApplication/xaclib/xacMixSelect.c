/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacMix.h"

int xacSelectMixEntry(SXacMix *mix, int isForward)
{
    int i, first, end, step, order;
    int current, candidate;

    mix->m_current = -1;
    if (isForward) {
        first = 0;
        end = mix->m_count;
        step = 1;
    } else {
        first = mix->m_count - 1;
        end = -1;
        step = -1;
    }
    for (i = first; i != end; i += step) {
        if (!xacIsNameId(mix->m_entries[i].m_name))
            continue;
        if (mix->m_current == -1) {
            mix->m_current = i;
        } else {
            order = xacCompareNames(mix->m_entries[mix->m_current].m_text, mix->m_entries[i].m_text);
            if (isForward ? order > 0 : order < 0) {
                mix->m_current = i;
            } else if (order == 0) {
                if (xacGetNameType(mix->m_entries[mix->m_current].m_name, &current) ||
                    xacGetNameType(mix->m_entries[i].m_name, &candidate))
                    return -1;
                if (isForward ? current < candidate : current > candidate)
                    mix->m_current = i;
            }
        }
    }
    return 0;
}

int xacFindMixName(SXacMix *mix, unsigned name)
{
    char text[224];
    unsigned found;
    char *current;
    int result;

    XAC_ASSERT(mix, 430);
    if (name == xacGetMixName(mix))
        return 0;
    if (xacNameText(name, text))
        return -1;
    result = xacSearchMix(mix, text, 0, &found);
    while (!result) {
        if (name == found)
            return result;
        current = xacGetMixText(mix);
        if (!current)
            return -1;
        if (xacCompareNames(text, current) < 0)
            return -1;
        result = xacNextMixName(mix, &found);
    }
    return result;
}
