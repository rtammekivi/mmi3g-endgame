/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiMostLocin.h"

typedef struct SMostLinkAttributes {
    STmcPosition m_position;
    int m_12[14];
} SMostLinkAttributes;

typedef struct SMostWays {
    void *m_vectors;
    int m_amount;
} SMostWays;

typedef struct SMostStart {
    int m_0[3];
    int m_segment;
    STmcPosition m_position;
} SMostStart;

extern const char s_file[] __asm__("s_09918dc0");
extern const char s_addFailed[] __asm__("s_09918f04");
extern const char s_expandFailed[] __asm__("s_09918f24");

int readStart(SMostStart **start) __asm__("FUN_08ef7120");
int xacFirstAttribute(unsigned segment, unsigned direction, SMostLinkAttributes *attributes) __asm__("FUN_082731a4");
int addWay(SMostWays *ways, unsigned segment) __asm__("FUN_08ece6dc");
int addExpandedWay(SMostWays *ways, unsigned segment) __asm__("FUN_08eceab8");

int mostSelectName(SMostLocin *locin, const char *name, const char *expanded, int *id) __asm__("FUN_08ef3154");
int mostFindName(SMostOwner *owner, const char *name, const char *expanded, int *id, int mode) __asm__("FUN_08ef32d4");
int mostAddVia(int x, int y, int radius, SMostAreas *areas) __asm__("FUN_08ef33d4");
int mostAddWay(int page, unsigned link, int isSimple, SMostWays *ways) __asm__("FUN_08ef3440");

int mostFindName(SMostOwner *owner, const char *name, const char *expanded, int *id, int mode)
{
    SMostLocin locin;
    int result = 0;
    if (mostInitLocin(&owner->m_context->m_location, owner->m_context->m_2988, &locin, mode)) {
        navTrace(&mostError, s_file, 923, -100);
        return -100;
    }
    if (mostSelectName(&locin, name, expanded, id) <= 0) {
        navTrace(&mostWarning, s_file, 925, -1);
        result = -1;
    }
    mostCloseLocin(&locin);
    return result;
}

int mostAddVia(int x, int y, int radius, SMostAreas *areas)
{
    int index = areas->m_amount;
    if (index > 8)
        return -1;
    areas->m_amount++;
    SMostArea *area = &areas->m_areas[index];
    int *id = &area->m_id;
    *id = -1;
    area->m_first = tmcNoPosition;
    area->m_second = tmcNoPosition;
    area->m_name[0] = 0;
    area->m_first.m_x = x;
    area->m_first.m_y = y;
    area->m_radius = radius;
    area->m_kind = 4;
    return 0;
}

int mostAddWay(int page, unsigned link, int isSimple, SMostWays *ways)
{
    SMostLinkAttributes attributes;
    SMostStart *start;
    unsigned segment = page << 16 | (link & 0x7ffe);
    if (link & 1)
        segment |= 1;
    if (!ways->m_amount) {
        readStart(&start);
        if (start) {
            start->m_segment = segment;
            if (xacFirstAttribute(segment & 0xffff7ffe, segment & 1, &attributes) != -1)
                start->m_position = attributes.m_position;
        }
    }
    if (isSimple) {
        if (addWay(ways, segment)) {
            navTrace(&mostNotice, s_addFailed);
            return -1;
        }
    } else {
        if (addExpandedWay(ways, segment)) {
            navTrace(&mostNotice, s_expandFailed);
            return -1;
        }
    }
    ways->m_amount++;
    return 0;
}
