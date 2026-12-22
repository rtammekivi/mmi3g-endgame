/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
#include "scoutTraffic.h"

enum { SCOUT_ERROR_WORST = 18, SCOUT_CHECKS = 1000, SCOUT_LEVELS = 12, SCOUT_OPTIONS_KEPT = 0x40800000 };

extern short s_checks __asm__("d_09c42654");
extern short s_freeBlockCount __asm__("d_09c4265c");
extern short s_steps[2] __asm__("d_09c43e32");
extern ScoutLabel *s_currentLabel __asm__("d_09c43e4c");
extern short s_driveWeight __asm__("d_09c43e5e");
extern short s_hasDropped __asm__("d_09c43e68");
extern char s_isBackward __asm__("d_09c43f38");
extern char s_dropsMotorways __asm__("d_09c43f45");
extern const char s_appendError[] __asm__("s_09427874");

int scoutQueueLevel(int level, int isLocal, int isSlow) __asm__("FUN_0824587c");
int scoutIsAncestor(ScoutLabel *label) __asm__("FUN_082494e2");
int requestHasMode(int mode) __asm__("FUN_0823bdd8");
int scoutFindWorst(ScoutQueue *queue, ScoutLabel **label, ScoutLabel ***link, ScoutLabel ***slot) __asm__("FUN_08246128");

static inline int isAbove(const ScoutLabel *label, const int rank)
{
    const int roadClass = label->m_options & 7;
    return (roadClass != 1 || s_dropsMotorways != 1) && roadClass > rank;
}

static inline int isLevel(const ScoutLabel *label, const int rank)
{
    const int roadClass = label->m_options & 7;
    if (roadClass == 1 && s_dropsMotorways == 1)
        return !rank;
    if (roadClass == rank)
        return 1;
    return 0;
}

int scoutFindWorst(ScoutQueue *queue, ScoutLabel **label, ScoutLabel ***link, ScoutLabel ***slot)
{
    ScoutLabel *worst;
    ScoutLabel **worstLink;
    ScoutLabel **worstSlot;
    int worstRank;
    int worstLevel;
    int worstPriority;
    int count;
    ScoutLabel **first;
    ScoutLabel **previous;
    ScoutLabel *entry;
    short level;
    short isSlow;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_appendError, SCOUT_ERROR_ARGUMENT, 916, errorText(SCOUT_ERROR_ARGUMENT));
        return 0;
    }
    count = 0;
    s_checks = 0;
    worst = 0;
    worstLink = 0;
    worstSlot = 0;
    worstRank = 0;
    worstLevel = 0;
    worstPriority = 0;
    s_steps[s_isBackward ? 1 : 0]++;
    if (!s_hasDropped)
        s_hasDropped = 1;
    for (level = 0; level < SCOUT_LEVELS; level++) {
        int rank;
        int step;
        int index;
        rank = 0;
        switch (level) {
        case 0:
        case 6:
        case 7:
        case 11:
            rank = 1;
            break;
        case 3:
        case 4:
        case 8:
        case 9:
        case 10:
            continue;
        }
        switch (level) {
        case 1:
        case 2:
        case 6:
        case 7:
            step = 1;
            break;
        default:
            step = 0;
            break;
        }
        for (isSlow = 0; isSlow < 2; isSlow++) {
            if (level == 11)
                index = scoutQueueLevel(7, 1, isSlow);
            else
                index = scoutQueueLevel(level, 0, isSlow);
            previous = &queue->m_labels[index];
            first = previous;
            for (entry = *first; entry; previous = &entry->m_next, entry = entry->m_next) {
                s_checks++;
                if (s_checks > SCOUT_CHECKS)
                    longjmp(s_errorContext, SCOUT_ERROR_WORST);
                count += step;
                if (!worst
                    || isAbove(entry, worstRank)
                    || (isLevel(entry, worstRank)
                        && (rank > worstLevel
                            || (rank == worstLevel
                                && entry->m_priority + s_driveWeight * entry->m_driven > worstPriority)))) {
                    if (entry != s_currentLabel && entry->m_parent != s_currentLabel
                        && !hasOption(entry->m_options, SCOUT_OPTIONS_KEPT) && !scoutIsAncestor(entry)) {
                        worst = entry;
                        worstSlot = first;
                        worstLink = previous;
                        const int roadClass = entry->m_options & 7;
                        if (roadClass == 1 && s_dropsMotorways == 1)
                            worstRank = 0;
                        else
                            worstRank = (unsigned char)roadClass;
                        worstLevel = rank;
                        worstPriority = entry->m_priority + s_driveWeight * entry->m_driven;
                    }
                }
            }
        }
    }
    if (requestHasMode(2)) {
        if (count < 15)
            return 0;
    } else if ((count <= 3 && s_freeBlockCount) || (count <= 9 && s_freeBlockCount > 5)) {
        return 0;
    }
    *label = worst;
    *link = worstLink;
    *slot = worstSlot;
    return (short)count;
}
