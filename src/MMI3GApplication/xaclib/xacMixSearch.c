/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac strncat=0x0804b52c strlen=0x0804cc08 */
#include "xacMix.h"

typedef struct {
    unsigned m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

int xacNamePlace(unsigned name) __asm__("FUN_0828288c");
int xacGetNameRange(unsigned name, int *range) __asm__("FUN_0827b638");
int xacGetFirstNameInArea(unsigned area, unsigned *name) __asm__("FUN_0827ad00");
unsigned xacGetRangeStart(const int *range) __asm__("FUN_0827b754");
int xacSearchCenterName(int center, const char *name, int mode, SXacNameInfo *found) __asm__("FUN_082830f4");
int xacSearchAreaName(int center, const char *name, int mode, SXacNameInfo *found,
                      unsigned area) __asm__("FUN_082832c8");
char *strncpy(char *to, const char *from, unsigned size);
char *strncat(char *to, const char *from, unsigned size);
unsigned strlen(const char *text);
extern const char s_wildcard[] __asm__("s_099299ec");

int xacFirstMixName(SXacMix *mix, unsigned *name)
{
    short i;
    int number;

    XAC_ASSERT(mix, 476);
    XAC_ASSERT(name, 477);
    if (!mix)
        return -1;
    if (!name)
        return -1;
    *name = XAC_NO_NAME;
    mix->m_current = -1;
    mix->m_isFirst = 1;
    for (i = 0; i < mix->m_count; i++) {
        number = mix->m_entries[i].m_number;
        if (xacIsNameId(mix->m_entries[i].m_area)) {
            if (xacGetNumber(mix->m_entries[i].m_area) != number)
                return -1;
            if (xacGetFirstNameInArea(mix->m_entries[i].m_area, &mix->m_entries[i].m_name))
                return -1;
        } else {
            if (number < 0)
                return -1;
            if (xacGetNameRange(xacNamePlace(xacNameId(0x80000000, number, 0)), mix->m_entries[i].m_range))
                return -1;
            mix->m_entries[i].m_name = xacGetRangeStart(mix->m_entries[i].m_range);
        }
        if (xacIsNameId(mix->m_entries[i].m_name))
            if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                return -1;
    }
    return xacNextMixName(mix, name);
}

int xacSearchMix(SXacMix *mix, const char *text, int limit, unsigned *name)
{
    SXacNameInfo found;
    char pattern[224];
    short i;
    int number;

    XAC_ASSERT(mix, 350);
    XAC_ASSERT(text, 351);
    XAC_ASSERT(name, 352);
    if (!mix)
        return -1;
    if (!text)
        return -1;
    if (!name)
        return -1;
    strncpy(pattern, text, sizeof(pattern));
    if (!pattern[0] || pattern[strlen(pattern) - 1] != '*')
        strncat(pattern, s_wildcard, sizeof(pattern) - strlen(pattern));
    *name = XAC_NO_NAME;
    mix->m_current = -1;
    mix->m_isFirst = 1;
    for (i = 0; i < mix->m_count; i++) {
        number = mix->m_entries[i].m_number;
        if (xacIsNameId(mix->m_entries[i].m_area)) {
            if (xacGetNumber(mix->m_entries[i].m_area) != number)
                return -1;
            if (xacSearchAreaName(number, pattern, limit, &found, mix->m_entries[i].m_area))
                found.m_name = XAC_NO_NAME;
        } else {
            if (number < 0)
                return -1;
            if (xacSearchCenterName(number, pattern, limit, &found))
                found.m_name = XAC_NO_NAME;
        }
        if (xacIsNameId(found.m_name)) {
            mix->m_entries[i].m_name = found.m_name;
            if (xacNameText(mix->m_entries[i].m_name, mix->m_entries[i].m_text))
                return -1;
        } else {
            mix->m_entries[i].m_name = XAC_NO_NAME;
            mix->m_entries[i].m_text[0] = 0;
        }
    }
    return xacNextMixName(mix, name);
}
