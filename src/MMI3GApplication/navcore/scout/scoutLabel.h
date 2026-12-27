#ifndef SCOUTLABEL_H
#define SCOUTLABEL_H

#include "../tmc/tmcJobs.h"
#include "scoutLinkMarks.h"

typedef struct ScoutLabel {
    union {
        ScoutLinkMark m_mark;
        struct {
            int m_reserved0[3];
            struct ScoutLabel *m_sibling;
        };
    };
    char m_kind;
    unsigned char m_targets;
    unsigned char m_segment;
    char m_reserved19;
    union {
        int m_position;
        struct ScoutLabel *m_parent;
    };
    unsigned m_previousLink;
    struct ScoutLabel *m_children;
    struct ScoutLabel *m_next;
    int m_priority;
    int m_reserved40;
    int m_reserved44;
    int m_driven;
    int m_remaining;
    int m_penalty;
    int m_cost;
    int m_costOffset;
    int m_turnCost;
    int m_startCost;
    int m_turnTime;
    union {
        unsigned m_options;
        struct {
            unsigned m_roadClass : 3;
            unsigned m_reservedOption3 : 6;
            unsigned m_state : 4;
            unsigned m_reservedOption13 : 8;
            unsigned m_isBackward : 1;
            unsigned m_isMeeting : 1;
            unsigned m_isJoined : 1;
            unsigned m_isInherited : 1;
            unsigned m_reservedOption25 : 7;
        };
    };
    union {
        unsigned m_flags;
        struct {
            unsigned short m_isStart : 1;
            unsigned m_isTurn : 1;
            unsigned m_isPenalised : 1;
            unsigned m_restrictionState : 2;
            unsigned m_reservedFlag5 : 3;
            unsigned m_isMinor : 1;
            unsigned m_reservedFlag9 : 9;
            unsigned short m_isAvoided : 1;
            unsigned short m_isMarkBlocked : 1;
            unsigned m_reservedFlag20 : 2;
            unsigned m_lowerCount : 2;
            unsigned m_reservedFlag24 : 8;
        };
    };
    int m_limit;
    int m_reserved92;
    union {
        int m_target;
        int m_links[8];
    };
    short m_angle;
    short m_block;
    short m_depth;
    short m_firstRegion;
    short m_reserved136;
    unsigned short m_lastRegion;
    short m_reserved140;
    short m_leadLength;
    short m_context;
} ScoutLabel;

typedef struct ScoutQueue {
    ScoutLabel *m_labels[25];
    ScoutLabel *m_waiting;
    short m_index;
    short m_reserved106;
    ScoutLabel **m_first;
    int m_count;
} ScoutQueue;

enum {
    SCOUT_ERROR_ARGUMENT = 25,
    SCOUT_ERROR_VISIT = 36,
    SCOUT_QUEUE_LEVELS = 24,
    SCOUT_LABEL_STATE = 0x1e00,
    SCOUT_LABEL_NEW = 0x200,
    SCOUT_LABEL_QUEUED = 0x1000,
    SCOUT_LABEL_WAITING = 0x2000,
    SCOUT_LABEL_LIMITED = 0xe00,
    SCOUT_LABEL_PASSED = 0x1000,
    SCOUT_LABEL_DROPPED = 0x1200,
    SCOUT_LABEL_CLOSED = 0x1400
};

extern TmcTraceChannel scoutTraceError __asm__("d_09c41624");
extern int s_errorContext[] __asm__("d_09c42608");
extern short s_roadLevel __asm__("d_09c43e62");

static __inline__ unsigned hasOption(const unsigned options, const unsigned mask)
{
    return options & mask;
}

void longjmp(int *context, int error) __asm__("FUN_08049cac");
const char *errorText(int error) __asm__("FUN_0823908c");
void assertionFailed(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
void scoutFreeLabel(ScoutLabel *label, int isKept) __asm__("FUN_082498bc");

void scoutRemoveLabel(ScoutQueue *queue, ScoutLabel *label) __asm__("FUN_08245a98");
void scoutInsertLabel(ScoutQueue *queue, ScoutLabel *label) __asm__("FUN_08245bcc");
void scoutRemoveWaiting(ScoutQueue *queue, ScoutLabel *label) __asm__("FUN_08245d44");

#endif
