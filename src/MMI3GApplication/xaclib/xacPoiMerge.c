/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */

#include "xacTrace.h"
#include "xacPoiMerge.h"

extern const char s_poiSource[] __asm__("s_09438250");
extern const char s_anyText[] __asm__("s_094387d8");
#define XAC_SOURCE_FILE s_poiSource
#define XAC_NO_NAME 0x3ffff

char *strncpy(char *, const char *, unsigned);
char *strncat(char *, const char *, unsigned) __asm__("FUN_0804b52c");
unsigned strlen(const char *);

int xacReadPoiChunk(unsigned poi, int parts, SXacPoiChunk *chunk) __asm__("FUN_08278cac");
int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacNameText(unsigned name, char *text) __asm__("FUN_08279de8");
int xacCompareNames(const char *first, const char *second) __asm__("FUN_08277cd4");
int xacGetPoiType(unsigned poi, short *type) __asm__("FUN_08283e68");
unsigned xacSearchPoiName(unsigned kind, int group, const char *name, int mode) __asm__("FUN_08283c08");
unsigned xacSearchPoiNameAndType(int type, unsigned kind, int group, const char *name, int mode) __asm__("FUN_08283f9c");
unsigned xacNextFilteredPoi(int step, unsigned poi, SXacPoiSearch *search, void *record) __asm__("FUN_08284fe4");
unsigned xacNextPoi(unsigned poi, SXacPoiSearch *search, void *record) __asm__("FUN_0828549c");

unsigned xacNextMergedPoi(SXacPoiMerge *merge, SXacPoiSearch *search) __asm__("FUN_0828571c");
unsigned xacFirstMergedPoi(SXacPoiMerge *merge, SXacPoiSearch *search, const char *name, int mode) __asm__("FUN_08285a50");

static inline void xacSelectGroup(SXacPoiSearch *search, SXacPoiMergeGroup *group)
{
    search->m_group = group->m_group;
    if (search->m_kind == 1 || search->m_kind == 3)
        search->m_name = XAC_NO_NAME;
    else
        search->m_name = group->m_name;
}

unsigned xacFirstMergedPoi(SXacPoiMerge *merge, SXacPoiSearch *search, const char *name, int mode)
{
    char text[224];
    SXacPoiChunk chunk;
    unsigned poi;
    short i;

    XAC_ASSERT(merge, 3063);
    XAC_ASSERT(search, 3064);
    XAC_ASSERT(name, 3065);
    if (!merge)
        return XAC_NO_NAME;
    if (!search)
        return XAC_NO_NAME;
    if (!name)
        return XAC_NO_NAME;
    if (search->m_kind == 0)
        poi = (merge->m_groups[0].m_group & 0xfff) << 16 | 0xc000ffff;
    else if (search->m_kind == 1)
        poi = (merge->m_groups[0].m_group & 0xfff) << 16 | 0xd000ffff;
    else if (search->m_kind == 2)
        poi = (merge->m_groups[0].m_group & 0x3ff) << 18 | 0xe003ffff;
    else
        poi = XAC_NO_NAME;
    if (xacReadPoiChunk(poi, 1, &chunk))
        return XAC_NO_NAME;
    strncpy(text, name, sizeof(text));
    if (!text[0] || text[strlen(text) - 1] != '*')
        strncat(text, s_anyText, sizeof(text) - strlen(text));
    merge->m_best = -1;
    merge->m_started = 1;
    for (i = 0; i < merge->m_count; i++) {
        if (chunk.m_version > 7)
            merge->m_groups[i].m_poi = xacSearchPoiNameAndType(search->m_count, search->m_kind, merge->m_groups[i].m_group, text, mode);
        else
            merge->m_groups[i].m_poi = xacSearchPoiName(search->m_kind, merge->m_groups[i].m_group, text, mode);
        if (xacIsNameId(merge->m_groups[i].m_poi)) {
            xacSelectGroup(search, &merge->m_groups[i]);
            merge->m_groups[i].m_poi = xacNextFilteredPoi(0, merge->m_groups[i].m_poi, search, 0);
            if (xacIsNameId(merge->m_groups[i].m_poi)) {
                if (xacNameText(merge->m_groups[i].m_poi, merge->m_groups[i].m_text))
                    return XAC_NO_NAME;
            }
        }
    }
    return xacNextMergedPoi(merge, search);
}

unsigned xacNextMergedPoi(SXacPoiMerge *merge, SXacPoiSearch *search)
{
    short type;
    short bestType;
    short i;

    XAC_ASSERT(merge, 2731);
    XAC_ASSERT(search, 2732);
    if (!merge)
        return XAC_NO_NAME;
    if (!search)
        return XAC_NO_NAME;
    if (merge->m_best == -1) {
        if (merge->m_started != 1) {
            for (i = 0; i < merge->m_count; i++) {
                search->m_group = merge->m_groups[i].m_group;
                if (search->m_kind == 1 || search->m_kind == 3)
                    search->m_name = XAC_NO_NAME;
                else
                    search->m_name = merge->m_groups[i].m_name;
                merge->m_groups[i].m_poi = xacNextPoi(XAC_NO_NAME, search, 0);
                if (xacIsNameId(merge->m_groups[i].m_poi))
                    if (xacNameText(merge->m_groups[i].m_poi, merge->m_groups[i].m_text))
                        return XAC_NO_NAME;
            }
        }
    } else if (merge->m_started == 1) {
        if (xacIsNameId(merge->m_groups[merge->m_best].m_poi)) {
            search->m_group = merge->m_groups[merge->m_best].m_group;
            if (search->m_kind == 1 || search->m_kind == 3)
                search->m_name = XAC_NO_NAME;
            else
                search->m_name = merge->m_groups[merge->m_best].m_name;
            merge->m_groups[merge->m_best].m_poi = xacNextPoi(merge->m_groups[merge->m_best].m_poi, search, 0);
            if (xacIsNameId(merge->m_groups[merge->m_best].m_poi))
                if (xacNameText(merge->m_groups[merge->m_best].m_poi, merge->m_groups[merge->m_best].m_text))
                    return XAC_NO_NAME;
        }
    } else {
        for (i = 0; i < merge->m_count; i++) {
            search->m_group = merge->m_groups[i].m_group;
            if (search->m_kind == 1 || search->m_kind == 3)
                search->m_name = XAC_NO_NAME;
            else
                search->m_name = merge->m_groups[i].m_name;
            merge->m_groups[i].m_poi = xacNextPoi(merge->m_groups[i].m_poi, search, 0);
            if (xacIsNameId(merge->m_groups[i].m_poi))
                if (xacNameText(merge->m_groups[i].m_poi, merge->m_groups[i].m_text))
                    return XAC_NO_NAME;
        }
    }
    merge->m_started = 1;
    merge->m_best = -1;
    for (i = 0; i < merge->m_count; i++) {
        if (!xacIsNameId(merge->m_groups[i].m_poi))
            continue;
        if (merge->m_best == -1) {
            merge->m_best = i;
        } else if (search->m_version > 7 && search->m_count == -1) {
            if (xacGetPoiType(merge->m_groups[i].m_poi, &type))
                return XAC_NO_NAME;
            if (xacGetPoiType(merge->m_groups[merge->m_best].m_poi, &bestType))
                return XAC_NO_NAME;
            if (type < bestType)
                merge->m_best = i;
            else if (type == bestType)
                if (xacCompareNames(merge->m_groups[merge->m_best].m_text, merge->m_groups[i].m_text) > 0)
                    merge->m_best = i;
        } else if (xacCompareNames(merge->m_groups[merge->m_best].m_text, merge->m_groups[i].m_text) > 0) {
            merge->m_best = i;
        }
    }
    if (merge->m_best >= 0 && merge->m_best < merge->m_count && merge->m_best < 16)
        return merge->m_groups[merge->m_best].m_poi;
    return XAC_NO_NAME;
}
