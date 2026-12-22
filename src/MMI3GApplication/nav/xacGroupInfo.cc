/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "xacDatabase.h"

int xacGetFirstBlock(int group) __asm__("FUN_08ea48a8");
int xacGetBlockCount(int group) __asm__("FUN_08ea4918");
int xacGetGroupId(int group) __asm__("FUN_08ea4988");
int xacGetCorridorKind(int group) __asm__("FUN_08ea49f8");
int xacGetGroupFlags(int group) __asm__("FUN_08ea4bc0");
int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");

extern const char illegalFenumText[] __asm__("s_09880108");
extern const char illegelKorridorTypeInFeText[] __asm__("s_09880178");

int xacGetFirstBlock(int group)
{
    if (!isXacLoaded)
        return -1;
    if (group < 0 || xacHeader->m_chunkCount < group) {
        XAC_TRACE(illegalFenumText, -1, 1685, group);
        return -1;
    }
    return xacChunks[group].m_ranges[0].m_first;
}

int xacGetBlockCount(int group)
{
    if (!isXacLoaded)
        return -1;
    if (group < 0 || xacHeader->m_chunkCount < group) {
        XAC_TRACE(illegalFenumText, -1, 1704, group);
        return -1;
    }
    return xacChunks[group].m_ranges[0].m_count;
}

int xacGetGroupId(int group)
{
    if (!isXacLoaded)
        return 0;
    if (group < 0 || xacHeader->m_chunkCount < group) {
        XAC_TRACE(illegalFenumText, -1, 1723, group);
        return 0;
    }
    return xacChunks[group].m_ranges[0].m_4;
}

int xacGetCorridorKind(int group)
{
    if (group < 0 || xacHeader->m_chunkCount <= group)
        return 0;
    if (findStreetPart(group, 1))
        return 5;
    if (findStreetPart(group, 2))
        return 6;
    if (findStreetPart(group, 3))
        return 7;
    if (findStreetPart(group, 4))
        return 8;
    if (!findStreet(group, 1))
        return 0;
    int part = xacChunks[group].m_records[XAC_STREET].m_part;
    switch (part) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    }
    XAC_TRACE(illegelKorridorTypeInFeText, -1, 1784, part, group);
    return 0;
}

int xacGetGroupFlags(int group)
{
    if (!isXacLoaded)
        return -1;
    if (group < 0 || xacHeader->m_chunkCount <= group)
        return -1;
    return xacChunks[group].m_flags & 3;
}
