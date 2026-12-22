/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -fno-omit-frame-pointer */
#include "scoutTree.h"

extern ScoutLabel *s_rootLabel __asm__("d_09c43e4c");
extern const char s_treeError[] __asm__("s_09427c28");

void scoutUnlinkBranch(ScoutLabel *parent, const ScoutLabel *branch)
{
    ScoutLabel **slot = &parent->m_children;
    while (*slot) {
        if (*slot == branch) {
            *slot = (*slot)->m_sibling;
            return;
        }
        slot = &(*slot)->m_sibling;
    }
}

int scoutHasLiveBranch(const ScoutLabel *label)
{
    if (label) {
        const ScoutLabel *branch = label->m_children;
        if (branch) {
            const ScoutLabel *next;
            do {
                if (branch->m_kind != SCOUT_LABEL_TRAFFIC)
                    return 1;
                next = branch->m_sibling;
                branch = next;
            } while (next);
        }
    }
    return 0;
}

ScoutLabel *scoutDetachBranch(ScoutLabel *parent, ScoutLabel *branch)
{
    ScoutLabel *unused = 0;
    if (!parent || !branch || parent->m_kind != SCOUT_LABEL_OPEN)
        longjmp(s_errorContext, SCOUT_ERROR_DETACH);
    scoutUnlinkBranch(parent, branch);
    branch->m_kind = SCOUT_LABEL_DETACHED;
    if (!hasOption(parent->m_options, 0x40000000) && !scoutHasLiveBranch(parent) && parent != s_rootLabel &&
        !hasOption(parent->m_options, 0x800000) && !hasOption(parent->m_flags, SCOUT_LABEL_QUEUED))
        unused = parent;
    return unused;
}

ScoutLabel *scoutReplaceBranch(ScoutLabel *label, ScoutLabel *traffic)
{
    ScoutLabel *unused = 0;
    ScoutLabel *parent;
    ScoutLabel *first;
    ScoutLabel *previous;
    if (!label || label->m_kind != SCOUT_LABEL_OPEN)
        longjmp(s_errorContext, SCOUT_ERROR_REPLACE);
    parent = label->m_parent;
    first = parent->m_children;
    if (first == label) {
        if (traffic) {
            *(ScoutLabel *volatile *)&traffic->m_sibling = label->m_sibling;
            parent->m_children = traffic;
        } else {
            parent->m_children = label->m_sibling;
        }
    } else {
        previous = first;
        while (previous) {
            if (previous->m_sibling == label) {
                if (traffic) {
                    traffic->m_sibling = previous->m_sibling->m_sibling;
                    previous->m_sibling = traffic;
                } else {
                    previous->m_sibling = previous->m_sibling->m_sibling;
                }
                break;
            }
            previous = previous->m_sibling;
        }
        if (!previous)
            tmcTrace(&scoutTraceError, s_treeError, SCOUT_ERROR_TREE, 746, errorText(SCOUT_ERROR_TREE));
    }
    if (parent != s_rootLabel) {
        if (hasOption(parent->m_options, 0x800000))
            return unused;
        if (hasOption(parent->m_options, 0x40000000))
            return unused;
        if (scoutHasLiveBranch(parent))
            return unused;
        if (!hasOption(parent->m_flags, SCOUT_LABEL_QUEUED))
            unused = parent;
    }
    return unused;
}

void scoutFreeBranches(ScoutLabel *label)
{
    ScoutLabel *branch;
    if (!label)
        return;
    branch = label->m_children;
    if (branch) {
        ScoutLabel *next;
        do {
            scoutFreeTraffic((ScoutTraffic *)branch, (label->m_options >> 21) & 1);
            next = branch->m_sibling;
            branch = next;
        } while (next);
    }
    label->m_children = 0;
}
