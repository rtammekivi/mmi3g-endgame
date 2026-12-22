/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CScoutWayListC1Ev=0x0823a90c */
#pragma interface
#include "scoutError.h"

extern const char s_wayListError[] __asm__("s_094270d4");

class CRoadPoint;
class CRoadState;

class IScoutRule {
public:
    virtual ~IScoutRule();
    virtual int isActive(const CRoadPoint *point, const CRoadState *state, int isReverse);
    virtual void mark(int *flags);
    virtual const char *getName();
};

struct ScoutLimit {
    int m_minimum;
    int m_maximum;
};

extern const ScoutLimit defaultScoutLimit __asm__("d_09427084");

class CScoutWayList {
public:
    CScoutWayList();
    void limitLengths() __asm__("FUN_0823b340");
    void setMode(int mode) __asm__("FUN_0823b378");
    int checkRules(const CRoadPoint *point, const CRoadState *state, int isReverse, const short *expected, short *result)
        __asm__("FUN_0823b44c");
    bool isActive(int mode) __asm__("FUN_0823b41a");

private:
    struct Entry {
        Entry() : m_kind(0), m_rule(0), m_limit(defaultScoutLimit) {}

        int m_kind;
        IScoutRule *m_rule;
        ScoutLimit m_limit;
    };

    int m_mode;
    int m_state;
    Entry m_entries[16];
    int m_count;
    int m_minimum;
    int m_maximum;
    short m_flags;
};

CScoutWayList::CScoutWayList() : m_mode(0), m_state(0), m_count(0), m_minimum(0), m_maximum(0), m_flags(0)
{
}

void CScoutWayList::limitLengths()
{
    int longest = 212;
    for (int i = 0; i < m_count; i++) {
        Entry &entry = m_entries[i];
        if (entry.m_limit.m_minimum > longest)
            entry.m_limit.m_minimum = longest;
    }
}

void CScoutWayList::setMode(int mode)
{
    m_mode = mode;
    if (mode == 1)
        limitLengths();
    switch (m_mode) {
    case 1:
        if (m_state == 1)
            m_state = 2;
        break;
    case 2:
        m_state = 0;
        break;
    }
}

bool CScoutWayList::isActive(int mode)
{
    switch (mode) {
    case 1:
        return m_state == 1;
    case 2:
        return m_state == 1 || m_state == 2;
    }
    return false;
}

int CScoutWayList::checkRules(const CRoadPoint *point, const CRoadState *state, int isReverse, const short *expected,
                              short *result)
{
    short bit = 1;
    if (!expected) {
        SCOUT_ERROR(s_wayListError, 25, 767);
        return 0;
    }
    int isChanged = 0;
    short flags = 0;
    m_minimum = 0;
    m_maximum = 0;
    if (m_mode == 2)
        return 0;
    if (m_count > 0) {
        if (!point) {
            SCOUT_ERROR(s_wayListError, 25, 780);
            return 0;
        }
        if (!state) {
            SCOUT_ERROR(s_wayListError, 25, 781);
            return 0;
        }
        for (int i = 0; i < m_count; i++) {
            if (m_entries[i].m_rule->isActive(point, state, isReverse)) {
                flags |= bit;
                m_minimum += m_entries[i].m_limit.m_minimum;
            }
            bool isExpected = (*expected & bit) != 0;
            bool isSet = (flags & bit) != 0;
            if (m_entries[i].m_kind == 1) {
                if (!isExpected && isSet)
                    isChanged = 1;
                if (isExpected != isSet)
                    m_maximum += m_entries[i].m_limit.m_maximum;
            } else {
                if (isReverse ? isExpected && !isSet : !isExpected && isSet)
                    m_maximum += m_entries[i].m_limit.m_maximum;
            }
            bit <<= 1;
        }
    }
    m_flags |= flags;
    if (!result) {
        SCOUT_ERROR(s_wayListError, 25, 821);
        return 0;
    }
    *result = flags;
    int isAccepted = 0;
    if (m_mode == 0)
        if (isChanged)
            isAccepted = 1;
    return isAccepted;
}

