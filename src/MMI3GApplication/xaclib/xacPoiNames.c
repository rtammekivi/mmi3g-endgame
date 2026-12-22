/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x08049910 */

#include "xacTrace.h"

#define XAC_NO_NAME 0x3ffff

typedef struct {
    int m_reserved0;
    unsigned short m_version;
    char m_reserved6[56];
    int m_count;
    char m_reserved68[200 - 68];
} SXacPoiChunk;

typedef struct {
    int m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

extern char g_nameLock[] __asm__("d_094388dc");
extern char g_nameTypeLock[] __asm__("d_09438920");
extern const char s_nameLocked[] __asm__("s_094382d0");
extern const char s_nameChanged[] __asm__("s_094382f8");
extern const char s_nameTypeLocked[] __asm__("s_09438378");
extern const char s_nameTypeChanged[] __asm__("s_094383c0");

void *memcpy(void *to, const void *from, unsigned size);
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacPoiChunk *chunk) __asm__("FUN_08278740");
int xacSearchName(SXacGlobals *state, unsigned name, const char *text, int mode,
                  SXacNameInfo *found) __asm__("FUN_08282cfc");
int xacSearchTypedName(SXacGlobals *state, unsigned name, const char *text, int mode, int type,
                       SXacNameInfo *found) __asm__("FUN_082837ac");
int xacCompareBegin(const char *a, const char *b) __asm__("FUN_08277cd4");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacGetPoiType(unsigned poi, short *type) __asm__("FUN_08283e68");
int xacGetPoiText(unsigned poi, char *text) __asm__("FUN_08283f84");
unsigned xacSearchPoiName(int kind, int group, const char *name, int mode) __asm__("FUN_08283c08");
unsigned xacSearchPoiNameAndType(int type, int kind, int group, const char *name, short mode) __asm__("FUN_08283f9c");

#define XAC_POI(kind, group, rest, last)                                                                               \
    ((kind) == 0   ? ((group) & 0xfff) << 16 | (0xc0000000 | (rest))                                                   \
     : (kind) == 1 ? ((group) & 0xfff) << 16 | (0xd0000000 | (rest))                                                   \
     : (kind) == 2 ? ((group) & 0x3ff) << 18 | (0xe0000000 | (last))                                                   \
                   : XAC_NO_NAME)
#define xacLastPoi(kind, group) XAC_POI(kind, group, 0xffff, 0x3ffff)
#define xacFirstPoi(kind, group) XAC_POI(kind, group, 0, 0)

unsigned xacSearchPoiName(int kind, int group, const char *name, int mode)
{
    SXacNameInfo best;
    SXacPoiChunk chunk;
    SXacNameInfo found;
    int mark;
    SXacGlobals *state = xacState();

    if (!state)
        return XAC_NO_NAME;
    xacLock(g_nameLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_nameLocked, name);
        goto failed;
    }
    if (xacReadNameChunk(state, xacLastPoi(kind, group), 1, &chunk))
        goto failed;
    if (chunk.m_version > 7) {
        int isFound = 0;
        int type;
        best.m_name = XAC_NO_NAME;
        for (type = 0; type <= 256; type++) {
            if (!xacSearchTypedName(state, xacFirstPoi(kind, group), name, mode, type, &found)) {
                if (!isFound || xacCompareBegin(found.m_text, best.m_text) < 0)
                    memcpy(&best, &found, sizeof(best));
                isFound = 1;
            }
        }
        switch (isFound) {
        case 0:
            goto failed;
        default:
            break;
        }
    } else {
        if (xacSearchName(state, xacFirstPoi(kind, group), name, mode, &best))
            goto failed;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_nameChanged, group, kind, name);
        goto failed;
    }
    xacUnlock(g_nameLock, 1158);
    return best.m_name;
failed:
    xacUnlock(g_nameLock, 1163);
    return XAC_NO_NAME;
}

unsigned xacSearchPoiNameAndType(int type, int kind, int group, const char *name, short mode)
{
    SXacNameInfo best;
    SXacPoiChunk chunk;
    short found;
    char text[224];
    int length = mode;
    int mark;
    SXacGlobals *state;

    if (type < 0)
        return xacSearchPoiName(kind, group, name, length);
    state = xacState();
    if (!state)
        return XAC_NO_NAME;
    xacLock(g_nameTypeLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_nameTypeLocked, type, group, kind, name);
        goto failed;
    }
    if (xacReadNameChunk(state, xacLastPoi(kind, group), 17, &chunk))
        goto failed;
    if (chunk.m_version > 7) {
        if (!xacSearchTypedName(state, xacFirstPoi(kind, group), name, length, type, &best))
            goto check;
        goto failed;
    } else {
        if (xacSearchName(state, xacFirstPoi(kind, group), name, length, &best))
            goto failed;
    }
check:
    if (mark != xacCheckMark()) {
        xacTrace(s_nameTypeChanged, type, group, kind, name);
        goto failed;
    }
    xacUnlock(g_nameTypeLock, 1232);
    if (chunk.m_version <= 7) {
        unsigned poi = best.m_name;
        for (;;) {
            if (xacGetPoiType(poi, &found))
                goto failed;
            if (found > type)
                goto failed;
            if (found == type) {
                if (xacGetPoiText(poi, text))
                    goto failed;
                if (xacCompareBegin(text, name) >= 0) {
                    best.m_name = poi;
                    break;
                }
            }
            poi++;
            if (xacNameIndex(poi) >= chunk.m_count)
                goto failed;
        }
    }
    return best.m_name;
failed:
    xacUnlock(g_nameTypeLock, 1269);
    return XAC_NO_NAME;
}
