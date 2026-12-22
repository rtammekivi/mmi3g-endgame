#ifndef SCOUTLINKMARKS_H
#define SCOUTLINKMARKS_H

typedef struct ScoutMarkOptions {
    unsigned m_kind : 2;
    unsigned m_isStart : 1;
    unsigned m_isEnd : 1;
    unsigned m_limit : 4;
    unsigned m_reserved8 : 1;
    unsigned m_isBlocked : 1;
    unsigned m_isAvoided : 1;
    unsigned m_urgency : 2;
    unsigned m_priority : 2;
    unsigned m_reserved15 : 17;
} ScoutMarkOptions;

typedef struct ScoutLinkMark {
    unsigned m_link;
    struct ScoutLinkMark *m_next;
    union {
        unsigned m_bits;
        ScoutMarkOptions m_options;
    };
    int m_length;
} ScoutLinkMark;

typedef struct ScoutMarkCache {
    unsigned m_link;
    ScoutLinkMark **m_slot;
    ScoutLinkMark *m_mark;
} ScoutMarkCache;

enum {
    SCOUT_MARK_SLOTS = 2048,
    SCOUT_MARKS = 1024,
    SCOUT_MARK_CACHES = 2,
    SCOUT_MARK_STEPS = 13074,
    SCOUT_ERROR_MARKS = 22,
    SCOUT_NO_LINK = 0,
    SCOUT_MARK_START = 4,
    SCOUT_MARK_END = 8
};

ScoutMarkCache *scoutFindMark(unsigned link) __asm__("FUN_08246e60");
ScoutLinkMark **scoutMarkSlot(unsigned link) __asm__("FUN_08246f2c");
ScoutLinkMark *scoutMarkOf(unsigned link) __asm__("FUN_08246f6c");
void scoutResetMarks(void) __asm__("FUN_08246fac");
void scoutInitialiseMarks(void) __asm__("FUN_08246fec");
void scoutClearMarks(void) __asm__("FUN_08247034");
ScoutLinkMark *scoutAddMark(unsigned link, int isVisible) __asm__("FUN_082471d0");
int scoutLimitMark(unsigned link, int limit) __asm__("FUN_082472bc");
unsigned scoutWalkSection(int *length, unsigned link, int isCounted, unsigned end) __asm__("FUN_08247104");
int scoutMarkSection(unsigned link, unsigned **first, unsigned **second, unsigned end) __asm__("FUN_08247334");
int scoutSetUrgency(unsigned link, unsigned urgency, unsigned end) __asm__("FUN_08247434");
int scoutSetPriority(unsigned link, unsigned priority, unsigned end) __asm__("FUN_082474a8");
int scoutBlockSection(unsigned link, unsigned end) __asm__("FUN_0824753c");
int scoutAvoidSection(unsigned link, unsigned end) __asm__("FUN_0824757c");
int scoutBlockedLength(unsigned link) __asm__("FUN_082481d0");
void scoutInsertMark(ScoutLinkMark *mark) __asm__("FUN_082481f8");
void scoutRemoveMark(ScoutLinkMark *mark) __asm__("FUN_08248234");
ScoutLinkMark *scoutSearchMark(ScoutLinkMark **slot, int kind, unsigned link, int isEnd) __asm__("FUN_082482c0");
ScoutLinkMark *scoutFirstMark(int direction, unsigned link) __asm__("FUN_08248364");
ScoutLinkMark *scoutNextMark(ScoutLinkMark *mark) __asm__("FUN_0824839c");
ScoutLinkMark *scoutFirstTraffic(int direction, unsigned link) __asm__("FUN_082483c0");
ScoutLinkMark *scoutFirstRestriction(int direction, unsigned link) __asm__("FUN_08248420");
ScoutLinkMark *scoutNextRestriction(ScoutLinkMark *mark) __asm__("FUN_08248458");

#endif
