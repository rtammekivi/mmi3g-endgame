/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

typedef struct {
    unsigned m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[224];
} SXacNameInfo;

int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacIsNameInArea(unsigned name, unsigned area) __asm__("FUN_08278f28");
int xacGetNextNameInArea(unsigned name, unsigned area, unsigned *next) __asm__("FUN_0827b1b8");
int xacGetNameInfo(unsigned name, SXacNameInfo *info) __asm__("FUN_082799ec");
int xacSearchTownName(int town, const char *name, int mode, SXacNameInfo *found) __asm__("FUN_082831e0");
int xacSearchTownAreaName(int town, const char *name, int mode, SXacNameInfo *found,
                          unsigned area) __asm__("FUN_08283350");

int xacSearchTownAreaName(int town, const char *name, int mode, SXacNameInfo *found, unsigned area)
{
    unsigned next;
    if (!found)
        return 0;
    if (xacSearchTownName(town, name, mode, found))
        return -1;
    if (area == 0x3ffff)
        return 0;
    if (xacIsNameInArea(found->m_name, area))
        return 0;
    if (!xacGetNextNameInArea(found->m_name, area, &next) && xacIsNameId(next))
        return xacGetNameInfo(next, found);
    return -1;
}
