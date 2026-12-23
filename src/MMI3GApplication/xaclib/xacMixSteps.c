/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacMix.h"

int xacNamePlace(unsigned name) __asm__("FUN_0828288c");
int xacGetNameRange(unsigned name, int *range) __asm__("FUN_0827b638");
int xacGetFirstNameInArea(unsigned area, unsigned *name) __asm__("FUN_0827ad00");
int xacGetLastNameInArea(unsigned area, unsigned *name) __asm__("FUN_0827ae78");
int xacGetNextNameInArea(unsigned name, unsigned area, unsigned *next) __asm__("FUN_0827b1b8");
int xacGetPreviousNameInArea(unsigned name, unsigned area, unsigned *previous) __asm__("FUN_0827afec");
unsigned xacGetRangeStart(const int *range) __asm__("FUN_0827b754");
unsigned xacGetRangeEnd(const int *range) __asm__("FUN_0827b770");
unsigned xacGetNextInRange(const int *range, unsigned name) __asm__("FUN_0827b78c");
unsigned xacGetPreviousInRange(const int *range, unsigned name) __asm__("FUN_0827b7ec");

int xacNextMixName(SXacMix *mix, unsigned *name)
{
    short i;

    XAC_ASSERT(mix, 672);
    XAC_ASSERT(name, 673);
    if (!mix)
        return -1;
    if (!name)
        return -1;
    *name = XAC_NO_NAME;
    if (mix->m_current == -1) {
        if (mix->m_isFirst != 1) {
            for (i = 0; i < mix->m_count; i++) {
                if (xacIsNameId(mix->m_entries[i].m_area)) {
                    if (xacGetFirstNameInArea(mix->m_entries[i].m_area, &mix->m_entries[i].m_name))
                        return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), mix->m_entries[i].m_range))
                        return -1;
                    mix->m_entries[i].m_name = xacGetRangeStart(mix->m_entries[i].m_range);
                }
                if (xacIsNameId(mix->m_entries[i].m_name))
                    if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                        return -1;
            }
        }
    } else if (mix->m_isFirst == 1) {
        if (xacIsNameId(mix->m_entries[mix->m_current].m_name)) {
            if (xacIsNameId(mix->m_entries[mix->m_current].m_area)) {
                if (xacGetNextNameInArea(mix->m_entries[mix->m_current].m_name, mix->m_entries[mix->m_current].m_area, &mix->m_entries[mix->m_current].m_name))
                    return -1;
            } else {
                if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[mix->m_current].m_number, 0)), mix->m_entries[mix->m_current].m_range))
                    return -1;
                mix->m_entries[mix->m_current].m_name = xacGetNextInRange(mix->m_entries[mix->m_current].m_range, mix->m_entries[mix->m_current].m_name);
            }
            if (xacIsNameId(mix->m_entries[mix->m_current].m_name))
                if (xacNameText(mix->m_entries[mix->m_current].m_name, mix->m_entries[mix->m_current].m_text))
                    return -1;
        }
    } else {
        for (i = 0; i < mix->m_count; i++) {
            SXacMixEntry *entry = (SXacMixEntry *)(i * sizeof(SXacMixEntry) + (int)mix);
            if (xacIsNameId(entry->m_name)) {
                if (xacIsNameId(entry->m_area)) {
                    if (xacGetNextNameInArea(mix->m_entries[i].m_name, entry->m_area, &entry->m_name))
                        return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), mix->m_entries[i].m_range))
                        return -1;
                    entry->m_name = xacGetNextInRange(entry->m_range, entry->m_name);
                }
            } else {
                if (xacIsNameId(entry->m_area)) {
                    if (xacGetFirstNameInArea(entry->m_area, &entry->m_name))
                        return -1;
                    if (xacIsNameId(entry->m_name))
                        if (xacNameText(entry->m_name, entry->m_text))
                            return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), mix->m_entries[i].m_range))
                        return -1;
                    mix->m_entries[i].m_name = xacGetRangeStart(mix->m_entries[i].m_range);
                }
            }
            if (xacIsNameId(mix->m_entries[i].m_name))
                if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                    return -1;
        }
    }
    mix->m_isFirst = 1;
    if (xacSelectMixEntry(mix, 1))
        return -1;
    if (mix->m_current >= 0 && mix->m_current < mix->m_count && mix->m_current < XAC_MIX_ENTRIES)
        *name = mix->m_entries[mix->m_current].m_name;
    return 0;
}

int xacPreviousMixName(SXacMix *mix, unsigned *name)
{
    short i;

    XAC_ASSERT(mix, 827);
    XAC_ASSERT(name, 828);
    if (!mix)
        return -1;
    if (!name)
        return -1;
    *name = XAC_NO_NAME;
    if (mix->m_current == -1) {
        if (mix->m_isFirst != -1) {
            for (i = 0; i < mix->m_count; i++) {
                if (xacIsNameId(mix->m_entries[i].m_area)) {
                    if (xacGetLastNameInArea(mix->m_entries[i].m_area, &mix->m_entries[i].m_name))
                        return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), mix->m_entries[i].m_range))
                        return -1;
                    mix->m_entries[i].m_name = xacGetRangeEnd(mix->m_entries[i].m_range);
                }
                if (xacIsNameId(mix->m_entries[i].m_name))
                    if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                        return -1;
            }
        }
    } else if (mix->m_isFirst == -1) {
        if (xacIsNameId(mix->m_entries[mix->m_current].m_name)) {
            if (xacIsNameId(mix->m_entries[mix->m_current].m_area)) {
                if (xacGetPreviousNameInArea(mix->m_entries[mix->m_current].m_name, mix->m_entries[mix->m_current].m_area, &mix->m_entries[mix->m_current].m_name))
                    return -1;
            } else {
                if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[mix->m_current].m_number, 0)), mix->m_entries[mix->m_current].m_range))
                    return -1;
                mix->m_entries[mix->m_current].m_name = xacGetPreviousInRange(mix->m_entries[mix->m_current].m_range, mix->m_entries[mix->m_current].m_name);
            }
            if (xacIsNameId(mix->m_entries[mix->m_current].m_name))
                if (xacNameText(mix->m_entries[mix->m_current].m_name, mix->m_entries[mix->m_current].m_text))
                    return -1;
        }
    } else {
        for (i = 0; i < mix->m_count; i++) {
            SXacMixEntry *entry = (SXacMixEntry *)(i * sizeof(SXacMixEntry) + (int)mix);
            if (xacIsNameId(entry->m_name)) {
                if (xacIsNameId(entry->m_area)) {
                    if (xacGetPreviousNameInArea(mix->m_entries[i].m_name, entry->m_area, &entry->m_name))
                        return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), entry->m_range))
                        return -1;
                    entry->m_name = xacGetPreviousInRange(entry->m_range, entry->m_name);
                }
            } else {
                if (xacIsNameId(entry->m_area)) {
                    if (xacGetLastNameInArea(entry->m_area, &entry->m_name))
                        return -1;
                } else {
                    if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, mix->m_entries[i].m_number, 0)), mix->m_entries[i].m_range))
                        return -1;
                    mix->m_entries[i].m_name = xacGetRangeEnd(mix->m_entries[i].m_range);
                }
            }
            if (xacIsNameId(mix->m_entries[i].m_name))
                if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                    return -1;
        }
    }
    mix->m_isFirst = -1;
    if (xacSelectMixEntry(mix, 0))
        return -1;
    if (mix->m_current >= 0 && mix->m_current < mix->m_count && mix->m_current < XAC_MIX_ENTRIES)
        *name = mix->m_entries[mix->m_current].m_name;
    return 0;
}
