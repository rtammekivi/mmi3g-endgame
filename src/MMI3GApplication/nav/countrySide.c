/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */

typedef struct SXacAreaInfo {
    int m_country;
    short m_area;
    int m_index;
    int m_12;
    short m_side;
} SXacAreaInfo;

enum { AREAS = 211 };

int xacGetAreaInfo(int index, SXacAreaInfo *info) __asm__("FUN_0827ddcc");

int isLeftHandCountry(int country) __asm__("FUN_0939a298");

int isLeftHandCountry(int country)
{
    SXacAreaInfo info;
    int error;
    int i;
    for (i = 0; i < AREAS; i++) {
        error = xacGetAreaInfo((short)i, &info);
        if (error || info.m_country == country)
            break;
    }
    if (i >= AREAS || error)
        return 0;
    return info.m_side == 2 || info.m_side == 3;
}
