/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_scoutError[] __asm__("s_09426e5c");
extern short hasRootChanged __asm__("d_09c454f0");

class CScoutTree;
struct CScoutNode;

extern CScoutTree *scoutTree __asm__("d_09c43e50");
extern CScoutNode *scoutRoot __asm__("d_09c43e4c");

void removeQueued(CScoutTree *tree, CScoutNode *node) __asm__("FUN_08245a98");
void removeListed(CScoutTree *tree, CScoutNode *node) __asm__("FUN_08245d44");
void insertScoutNode(CScoutTree *tree, CScoutNode *node) __asm__("FUN_08245bcc");
void updateNodeCost(CScoutNode *node) __asm__("FUN_082408fc");
void improveNode(CScoutNode *node, int remaining, int count) __asm__("FUN_08239730");

inline int isEither(bool first, bool second)
{
    return first | second;
}

struct CScoutLinkState {
    int m_values[4];
    unsigned int m_unused : 9;
    unsigned int m_state : 4;
    unsigned int m_unused2 : 19;
    unsigned int m_unused3 : 12;
    unsigned int m_isQueued : 1;
    unsigned int m_isListed : 1;
    unsigned int m_unused4 : 18;
    int m_remaining;
};

struct CScoutNode {
    int m_values[5];
    CScoutNode *m_parent;
    int m_values2[3];
    int m_length;
    int m_values3[6];
    CScoutLinkState m_link;
    int m_values4[10];
    short m_value;
    short m_kind;
    short m_count;

    int unlink()
    {
        int isLinked;
        if (m_link.m_isQueued) {
            removeQueued(scoutTree, this);
            isLinked = 1;
        } else if (m_link.m_isListed) {
            removeListed(scoutTree, this);
            isLinked = 1;
        } else {
            isLinked = 0;
        }
        return isLinked;
    }

    void link(int isLinked)
    {
        updateNodeCost(this);
        if (isLinked) {
            if (this != scoutRoot)
                insertScoutNode(scoutTree, this);
            else
                hasRootChanged = 1;
        }
    }
};

void improveNode(CScoutNode *node, int remaining, int count)
{
    int length = 0;
    if (!node) {
        SCOUT_ERROR(s_scoutError, 25, 616);
        return;
    }
    if (count <= 0) {
        length = remaining;
        if (remaining <= 0)
            length = node->m_parent->m_length < (((node->m_parent->m_link.m_state == 7 | node->m_parent->m_link.m_state == 8) != 0)
                       ? node->m_parent->m_link.m_remaining : 0) ? (((node->m_parent->m_link.m_state == 7 | node->m_parent->m_link.m_state == 8) != 0)
                       ? node->m_parent->m_link.m_remaining : 0) : 0;
        if (remaining <= 0)
            count = node->m_parent->m_count > 0 ? (short)(node->m_parent->m_count - 1) : 0;
    }
    int hasLength = length > 0;
    if (isEither(hasLength, count > 0)) {
        if (node->m_link.m_state != 7) {
            if (hasLength <= 0) {
                if (node->m_link.m_state != 5) {
                    int isLinked = node->unlink();
                    node->m_link.m_state = 5;
                    node->link(isLinked);
                }
            } else {
                int isLinked = node->unlink();
                node->m_link.m_state = 7;
                node->m_link.m_remaining = 0;
                node->link(isLinked);
            }
        }
    } else {
        length = 0;
        count = 0;
    }
    if (node->m_kind <= 0)
        node->m_kind = 0;
    if (node->m_link.m_state == 7 && length > node->m_link.m_remaining) {
        node->m_link.m_remaining = length;
        node->m_count = 0;
    } else if (node->m_count < count) {
        node->m_count = count;
    }
}


