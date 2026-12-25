/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_queueError[] __asm__("s_09426e5c");
extern short hasRootChanged __asm__("d_09c454f0");
extern const short turnDistances[6] __asm__("d_09426e34");

class CScoutTree;
struct CScoutLink;

extern CScoutTree *scoutTree __asm__("d_09c43e50");
extern CScoutLink *scoutRoot __asm__("d_09c43e4c");

struct CScoutBranch {
    int m_way;
    int m_values[12];
    short m_angle;
    char m_isReverse;
};

struct CScoutBranches {
    int m_values[8];
    int m_flags;
    int m_values2[8];
    short m_count;
    CScoutBranch m_branches[12];
};

struct CScoutLinkState {
    int m_values[4];
    unsigned int m_level : 3;
    unsigned int m_unused : 6;
    unsigned int m_kind : 4;
    unsigned int m_unused2 : 8;
    unsigned int m_isForward : 1;
    unsigned int m_unused3 : 10;
    unsigned int m_unused4 : 8;
    unsigned int m_isActive : 1;
    unsigned int m_unused5 : 1;
    unsigned int m_isReached : 1;
    unsigned int m_isJoined : 1;
    unsigned int m_isQueued : 1;
    unsigned int m_isListed : 1;
    unsigned int m_unused6 : 2;
    unsigned int m_isTarget : 1;
    unsigned int m_isSharp : 1;
    unsigned int m_unused7 : 14;
    CScoutLink *m_previous;
    int m_ways[10];
};

struct CScoutLink {
    int m_values[3];
    CScoutLink *m_sibling;
    char m_isClosed;
    unsigned char m_wayIndex;
    CScoutLink *m_parent;
    int m_values2[1];
    CScoutLink *m_child;
    int m_values3[8];
    CScoutLinkState m_state;
    short m_unused;
    short m_distance;
    short m_unused2;
    short m_remaining;
    unsigned short m_length;
    unsigned short m_totalLength;
};

void removeQueued(CScoutTree *tree, CScoutLink *link) __asm__("FUN_08245a98");
void removeListed(CScoutTree *tree, CScoutLink *link) __asm__("FUN_08245d44");
void insertScoutLink(CScoutTree *tree, CScoutLink *link) __asm__("FUN_08245bcc");
void improveLink(CScoutLink *link, int remaining, int count) __asm__("FUN_08239730");
void closeChildren(CScoutLink *link) __asm__("FUN_08239958");
int readScoutBranches(int way, char isReverse, CScoutBranches *branches) __asm__("FUN_082700f0");
int readScoutWay(int way, char isReverse, CScoutBranches *branches) __asm__("FUN_082731a4");
CScoutLink *updateScoutLink(CScoutLink *previous, CScoutLink *link, int cost, short direction, unsigned short type)
    __asm__("FUN_082399f4");

inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

inline int readLink(const CScoutLink *link, CScoutBranches *branches)
{
    int id = link->m_state.m_ways[link->m_wayIndex];
    return readScoutBranches(id & 0xffff7ffe, link->m_state.m_isForward ? (id & 1) ^ 1 : id & 1, branches);
}

inline int readLinkWay(const CScoutLink *link, CScoutBranches *branches)
{
    int id = link->m_state.m_ways[link->m_wayIndex];
    return readScoutWay(id & 0xffff7ffe, link->m_state.m_isForward ? (id & 1) ^ 1 : id & 1, branches);
}

inline void advance(CScoutLink *&link)
{
    link = link->m_sibling;
}

inline int isEither(bool first, bool second)
{
    return first | second;
}

CScoutLink *updateScoutLink(CScoutLink *previous, CScoutLink *link, int cost, short direction, unsigned short type)
{
    short levels[2];
    CScoutBranches branches;
    CScoutBranches *record;
    CScoutLink *result = 0;
    if (!link) {
        SCOUT_ERROR(s_queueError, 25, 772);
        return 0;
    }
    bool isEnd = link->m_state.m_kind == 7;
    if (isEither(isEnd, direction > 0)) {
        if (link->m_state.m_isActive) {
            if (isEnd || (type ? direction > 100 : direction > 150))
                improveLink(link, cost, 0);
            else
                improveLink(link, 0, 5);
            if (isEnd) {
                link->m_distance = 0;
                link->m_remaining = 0;
            } else {
                int turnCount = 0;
                int length = link->m_length;
                if (previous)
                    length += previous->m_totalLength;
                levels[0] = levels[1] = 5;
                if (isEither(link->m_state.m_isForward, direction <= 199) && !link->m_state.m_isSharp) {
                    record = &branches;
                    if (!readLink(link, record)) {
                        turnCount = hasFlag(branches.m_flags, 128) ? 2 : 1;
                        for (CScoutLink *child = link->m_child; child; advance(child)) {
                            if (child->m_isClosed || !child->m_state.m_isActive)
                                continue;
                            for (int i = 0; i < branches.m_count; i++) {
                                CScoutBranch &branch = branches.m_branches[i];
                                int way = child->m_state.m_ways[1];
                                if (link->m_state.m_isForward ? (branch.m_isReverse == 0 ? (branch.m_way | 1) == way : branch.m_way == way)
                                                              : (branch.m_isReverse == 1 ? (branch.m_way | 1) == way : branch.m_way == way)) {
                                    int level = child->m_state.m_level;
                                    if (levels[0] > level) {
                                        levels[1] = levels[0];
                                        levels[0] = level;
                                    } else if (levels[1] > level) {
                                        levels[1] = level;
                                    }
                                    branch.m_way = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (link->m_state.m_isSharp || levels[1] <= 4) {
                    if (!turnCount ? !readLinkWay(link, record = &branches) && !hasFlag(branches.m_flags, 128) : turnCount == 1)
                        link->m_state.m_isSharp = 0;
                    else if (levels[1] <= 4)
                        link->m_state.m_isSharp = 1;
                }
                link->m_distance = direction - turnDistances[levels[1]];
                link->m_remaining = type - length >= 0 ? type - length : 0;
            }
            result = link;
        } else {
            CScoutLink *parent = link->m_parent;
            if (parent && !parent->m_isClosed) {
                link->m_state.m_previous = previous;
                if (previous)
                    previous->m_state.m_isTarget = 1;
                link->m_state.m_isJoined = 1;
                link->m_state.m_isReached = 1;
                if (parent->m_state.m_isQueued)
                    removeQueued(scoutTree, parent);
                else if (parent->m_state.m_isListed)
                    removeListed(scoutTree, parent);
                parent->m_state.m_kind = 9;
                if (parent != scoutRoot)
                    insertScoutLink(scoutTree, parent);
                else
                    hasRootChanged = 1;
            } else {
                closeChildren(link);
            }
        }
    } else {
        closeChildren(link);
    }
    return result;
}
