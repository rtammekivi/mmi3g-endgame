/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_scoutError[] __asm__("s_09426e5c");

class CScoutTree;
struct CScoutNode;

extern CScoutTree *scoutTree __asm__("d_09c43e50");

void improveNode(CScoutNode *node, int remaining, int count) __asm__("FUN_08239730");
void updateChildren(CScoutNode *node) __asm__("FUN_08242074");
void sortScoutTree(CScoutTree *tree) __asm__("FUN_08245dec");
void improveTree(CScoutNode *node) __asm__("FUN_08239958");

struct CScoutNode {
    int m_values0[3];
    CScoutNode *m_next;
    char m_kind;
    int m_values1[2];
    CScoutNode *m_children;
    int m_values2[13];
    unsigned m_flags;
    int m_values3[11];
    short m_value;
    short m_type;
};

static inline unsigned hasOption(const unsigned options, const unsigned mask)
{
    return options & mask;
}

static inline CScoutNode *nextChild(CScoutNode *&node)
{
    CScoutNode *next = node->m_next;
    node = next;
    return next;
}

void improveTree(CScoutNode *node)
{
    if (!node) {
        SCOUT_ERROR(s_scoutError, 25, 712);
        return;
    }
    CScoutNode *child = node->m_children;
    if (child) {
        do {
            if (!child->m_kind && hasOption(child->m_flags, 0x100) && child->m_type <= 0) {
                improveNode(child, 0, 0);
                updateChildren(child);
                sortScoutTree(scoutTree);
            }
        } while (nextChild(child));
    }
}
