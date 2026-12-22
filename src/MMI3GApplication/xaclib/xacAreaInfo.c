/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/xaclib */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    int m_id;
    short m_kind;
    unsigned m_area;
    short m_count;
    short m_isMain;
    short m_group;
} SXacAreaInfo;

typedef struct {
    int m_0[3];
    int m_area;
    int m_16[2];
} SXacAreaParent;

extern const char s_beginCheck[] __asm__("s_09435eb8");
extern const char s_endCheck[] __asm__("s_09435ef0");
extern const char s_noArea[] __asm__("d_09435f78");
extern char g_areaMutex[] __asm__("d_0943603c");

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
char *xacGetAreaGroupChunk(void) __asm__("FUN_08eb3b24");
short xacGetAreaInfo(int index, SXacAreaInfo *info) __asm__("FUN_0827ddcc");
int xacGetAreaGroup(int number) __asm__("FUN_0827e02c");
int xacGetAreaId(int area) __asm__("FUN_0827e1ec");
int xacGetParentArea(int area, int *parent) __asm__("FUN_0827a864");
int xacGetAreaParent(int area, SXacAreaParent *parent) __asm__("FUN_082854bc");
int xacIsArea(int area) __asm__("FUN_08282790");
int xacGetAreaVector(int area, unsigned *vector, int count) __asm__("FUN_08284240");
int xacGetVectorGroup(int vector) __asm__("FUN_08ea44f4");
int xacGetGroupId(int group) __asm__("FUN_08ea4988");
int xacGetNumber(int area) __asm__("FUN_082827ec");

short xacGetAreaInfo(int index, SXacAreaInfo *info)
{
    short i;
    int mark, version, count;
    unsigned area;
    char *data = 0;
    int result;
    if (!info) {
        result = -1;
        goto done;
    }
    info->m_id = 0;
    info->m_kind = -1;
    info->m_area = 0x3ffff;
    info->m_count = 0;
    info->m_isMain = 0;
    info->m_group = 0;
    xacLock(g_areaMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_beginCheck);
        goto failed;
    }
    data = xacGetAreaGroupChunk();
    if (!data)
        goto failed;
    version = XAC_SHORT(data + 20);
    if ((unsigned short)(version - 1) > 3)
        goto failed;
    count = XAC_SHORT(data + 32);
    if (index < 0 || index >= count)
        goto failed;
    data += xacReadLong(data + 28);
    if (version == 1) {
        data += index * 8;
        info->m_id = XAC_SIZE(data);
        info->m_area = xacReadLong(data + 4);
        info->m_count = count;
        info->m_kind = XAC_SHORT(data + 2);
        if ((unsigned)(info->m_id - 18) < 2)
            info->m_isMain = 0;
        else
            info->m_isMain = version;
    } else if (version == 2) {
        data += index * 8;
        info->m_id = XAC_SIZE(data);
        info->m_area = xacReadLong(data + 4);
        info->m_count = count;
        info->m_kind = (unsigned char)data[2];
        info->m_isMain = data[3] & 1;
    } else if ((unsigned short)(version - 3) <= 2) {
        for (i = 0; i < index; i++) {
            if (data[0] != 'L' || data[1] != 'D')
                goto failed;
            data += XAC_SIZE(data + 2);
        }
        if (data[0] != 'L' || data[1] != 'D')
            goto failed;
        info->m_id = XAC_SIZE(data + 4);
        info->m_area = xacReadLong(data + 8);
        info->m_count = count;
        info->m_kind = (unsigned char)data[6];
        info->m_isMain = data[7] & 1;
        info->m_group = ((unsigned char)data[7] >> 1) & 3;
    } else {
        goto failed;
    }
    area = info->m_area & 0x3ffff;
    info->m_area = (info->m_kind & 0x3ff) << 18 | area;
    if (mark != xacCheckMark()) {
        xacTrace(s_endCheck);
        goto failed;
    }
    xacUnlock(g_areaMutex, 667);
    result = 0;
    goto done;
failed:
    xacUnlock(g_areaMutex, 672);
    result = -1;
done:
    return result;
}

int xacGetAreaId(int area)
{
    SXacAreaInfo info;
    SXacAreaParent parent;
    unsigned vector;
    unsigned type = area & 0xf0000000;
    if (type == 0) {
        do {
            short i;
            for (i = 0; !xacGetAreaInfo(i, &info); i++) {
                if (info.m_area == area)
                    return info.m_id;
            }
        } while (!xacGetParentArea(area, &area));
    } else if (type == 0xe0000000) {
        if (!xacGetAreaParent(area, &parent)) {
            if (xacIsArea(parent.m_area))
                return xacGetAreaId(parent.m_area);
            if (!xacGetAreaVector(area, &vector, 1))
                return xacGetGroupId(xacGetVectorGroup(vector >> 16));
        }
    } else if (type == 0xc0000000 || type == 0xd0000000 || type == 0x90000000 || type == 0x50000000 ||
               type == 0x60000000 || type == 0x70000000 || type == 0x40000000) {
        return xacGetAreaGroup(xacGetNumber(area));
    } else if (type == 0x80000000) {
        return xacGetAreaGroup(xacGetNumber(area));
    }
    xacTrace(s_noArea, area);
    return 0;
}
