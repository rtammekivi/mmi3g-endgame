/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTree.h"

enum { SCOUT_CLOSE_KEPT = 1, SCOUT_CLOSE_ALWAYS = 2, SCOUT_ERROR_CLOSE = 35, SCOUT_ERROR_BRANCHES = 37 };

extern short s_freeBlockCount __asm__("d_09c4265c");
extern short s_freeBlocks[] __asm__("d_09c42c9e");
extern ScoutQueue *s_openQueue __asm__("d_09c43e50");
extern short s_highestClass __asm__("d_09c43e66");
extern int s_regionMode __asm__("d_09c454fc");

ScoutLabel *scoutCloseNode(ScoutLabel *label, int mode) __asm__("FUN_082496e8");

static __inline__ void dequeue(ScoutLabel *const label)
{
    if (hasOption(label->m_flags, SCOUT_LABEL_QUEUED))
        scoutRemoveLabel(s_openQueue, label);
    else if (hasOption(label->m_flags, SCOUT_LABEL_WAITING))
        scoutRemoveWaiting(s_openQueue, label);
}

ScoutLabel *scoutCloseNode(ScoutLabel *label, int mode)
{
    ScoutLabel *unused = 0;
    ScoutLabel *traffic;
    if (!label || label->m_kind != SCOUT_LABEL_OPEN)
        longjmp(s_errorContext, SCOUT_ERROR_CLOSE);
    if (label->m_children)
        scoutFreeBranches(label);
    if (mode != SCOUT_CLOSE_ALWAYS) {
        if (s_regionMode != 8 && hasOption(label->m_flags, 0x18400)) {
            label->m_flags &= ~0x100;
            dequeue(label);
            label->m_options = (label->m_options & ~SCOUT_LABEL_STATE) | SCOUT_LABEL_PASSED;
            scoutInsertLabel(s_openQueue, label);
            return unused;
        }
        if (hasOption(label->m_options, 0x40000000))
            return unused;
        if (hasOption(label->m_options, 0x800000))
            return unused;
        if (!label->m_parent)
            return unused;
    }
    if (mode == SCOUT_CLOSE_KEPT && label->m_parent) {
        const unsigned roadClass = label->m_parent->m_options & 7;
        if ((label->m_options & 7) < roadClass && (int)roadClass > s_highestClass) {
            dequeue(label);
            label->m_options &= ~SCOUT_LABEL_STATE;
            scoutInsertLabel(s_openQueue, label);
            return unused;
        }
    }
    label->m_flags &= ~SCOUT_LABEL_QUEUED;
    if (label->m_children)
        longjmp(s_errorContext, SCOUT_ERROR_BRANCHES);
    traffic = (ScoutLabel *)scoutCloseLabel(label, 0);
    if (traffic)
        unused = scoutReplaceBranch(label, traffic);
    else if (label->m_parent)
        unused = scoutDetachBranch(label->m_parent, label);
    s_freeBlocks[s_freeBlockCount++] = label->m_block;
    return unused;
}
