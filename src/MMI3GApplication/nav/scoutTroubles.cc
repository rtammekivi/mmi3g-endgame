/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_troubleReset[] __asm__("s_09426ec0");
extern const char s_troubleItem[] __asm__("s_09426ed4");

extern int troubleVersion __asm__("d_09c41ccc");
extern int currentVersion __asm__("d_09c43f58");
extern short troubleCount __asm__("d_09a32a92");
extern int troubles[20] __asm__("d_09c41c7c");

struct CScoutTreeNode {
    int m_values[3];
    CScoutTreeNode *m_next;
    char m_isUsed;
    CScoutTreeNode *m_parent;
    int m_value;
    CScoutTreeNode *m_children;
    int m_values2[13];
    int m_flags;
    int m_values3[2];
    int m_way;
    int m_values4[8];
    short m_type;
    short m_count;
};

void applyTrouble(int way) __asm__("FUN_08239474");
void applyTroubles() __asm__("FUN_08239698");
bool isSingle(CScoutTreeNode *node) __asm__("FUN_0823d590");

void applyTroubles()
{
    if (troubleVersion != currentVersion) {
        troubleCount = 0;
        navTrace(scoutOptionTrace, s_troubleReset);
    }
    troubleVersion = currentVersion;
    for (short i = 0; i < troubleCount; i++) {
        int way = troubles[i];
        applyTrouble(way);
        navTrace(scoutOptionTrace, s_troubleItem, way & 0xffff7ffe, way & 1);
    }
}

bool isSingle(CScoutTreeNode *node)
{
    if (!node)
        return false;
    if (node->m_type == 1 && node->m_parent) {
        int way = node->m_parent->m_way & 0xffff7ffe;
        int count = 0;
        CScoutTreeNode *next;
        for (CScoutTreeNode *child = node->m_parent->m_children; child; child = next) {
            if (count > 2 || child->m_isUsed)
                return false;
            if (child != node && (child->m_way & 0xffff7ffe) != way)
                return false;
            next = child->m_next;
            count++;
        }
        return true;
    }
    return node->m_type == 0;
}

struct CScoutScale {
    int m_values[67];
    int m_factor;
    int m_limit;
};

struct CScoutLinkInfo {
    int m_values[11];
    int m_length;
};

extern CScoutScale *scoutScale __asm__("d_09a32a94");

int findLink(CScoutScale *scale, int way, const CScoutLinkInfo *link, short type, int from, int to) __asm__("FUN_0823b44c");
int getLinkCost(int *cost, int *limit, int way, const CScoutLinkInfo *link, int length, short type, int from, int to)
    __asm__("FUN_0823bce4");

int getLinkCost(int *cost, int *limit, int way, const CScoutLinkInfo *link, int length, short type, int from, int to)
{
    int result = findLink(scoutScale, way, link, type, from, to);
    int usedLength = length;
    if (!usedLength) {
        if (link)
            usedLength = link->m_length;
    }
    if (cost)
        *cost = usedLength * scoutScale->m_factor;
    if (limit)
        *limit = scoutScale->m_limit;
    return result;
}
