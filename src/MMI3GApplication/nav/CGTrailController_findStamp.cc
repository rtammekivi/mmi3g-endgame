/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGTrailController.h"

extern const CGTraceInfo stampInfo __asm__("d_0981510c");
extern const char stampNotFoundText[] __asm__("s_098145f8");

inline int isAtOrAfter(unsigned first, unsigned second, unsigned limit)
{
    return first >= limit & second >= limit;
}

inline int isAtOrBefore(unsigned first, unsigned second, unsigned limit)
{
    return limit >= first & limit >= second;
}

int CGTrailController::findStamp(unsigned stamp, int &index, int &isBefore, int &isAfter)
{
    CGTraceScope scope(&stampInfo);
    index = -1;
    isBefore = 0;
    isAfter = 0;
    if (!m_tile.isValid())
        return 0;
    if (m_tile->lastIndex() < 0)
        return 0;
    if (m_204)
        return 0;
    bool isDone = false;
    int isFirst = 0;
    int isLast = 0;
    int found = -1;
    if (stamp >= m_tile->list()[m_tile->lastIndex()].m_stamp) {
        found = m_tile->lastIndex();
        isLast = stamp != m_tile->list()[found].m_stamp;
        isDone = true;
    } else if (stamp <= m_tile->list()[0].m_stamp) {
        found = 0;
        isDone = true;
        isFirst = stamp != m_tile->list()[0].m_stamp;
    }
    int high = m_tile->lastIndex();
    int low = 0;
    if (!isDone) {
        do {
            int middle = (low + high) >> 1;
            found = middle;
            if (stamp < m_tile->list()[middle].m_stamp) {
                if (high == middle)
                    isDone = true;
                else
                    high = middle;
            } else if (stamp > m_tile->list()[middle].m_stamp) {
                if (low == middle)
                    isDone = true;
                else
                    low = middle;
            } else
                isDone = true;
        } while (low < high && !isDone);
    }
    unsigned left = 0;
    unsigned current = m_tile->list()[found].m_stamp;
    unsigned right = 0;
    if (found > 0)
        left = m_tile->list()[found - 1].m_stamp;
    if (found < m_tile->lastIndex())
        right = m_tile->list()[found + 1].m_stamp;
    int isAfterLeft = 0;
    int isBeforeRight = 0;
    int hasLeft = left != 0;
    int hasRight = right != 0;
    int isExact = current == stamp;
    if (hasLeft) {
        isAfterLeft = 0;
        if (isAtOrAfter(current, stamp, left) && stamp < current)
            isAfterLeft = 1;
    }
    if (hasRight) {
        isBeforeRight = 0;
        if (isAtOrBefore(current, stamp, right) && stamp > current)
            isBeforeRight = 1;
    }
    if (isExact) {
        index = found;
        isBefore = 0;
        isAfter = 0;
    } else if (isAfterLeft) {
        index = found;
        isBefore = 1;
        isAfter = 0;
    } else if (isBeforeRight) {
        index = found;
        isBefore = 0;
        isAfter = 1;
    } else if (isFirst) {
        index = found;
        isBefore = 1;
        isAfter = 0;
    } else if (isLast) {
        index = found;
        isBefore = 0;
        isAfter = 1;
    } else {
        CGTRACE(CGTRACE_WARNING, &stampInfo, (stampNotFoundText, stamp, left, current, right));
        return 0;
    }
    return 1;
}
