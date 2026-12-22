/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CWay.h"

struct CCountryPosition {
    int m_id;
    CWayPoint m_position;
    int m_values[2];
};

int getCountryLevel(int country) __asm__("FUN_08ed05d0");
int getCountryPosition(int country, int level, CCountryPosition *position) __asm__("FUN_08ed0208");
int getWayLength(const CWayData *way) __asm__("FUN_08ecd500");
int getWayDirection(const CWayData *way) __asm__("FUN_08ecd468");
int getAreaLength(const CWayData *way) __asm__("FUN_08ecd524");
const char *getWayName(int wayId) __asm__("FUN_08ecfe04");
int selectAlternative(CWayData *way, int alternative) __asm__("FUN_08ecfcc8");

void CWay::loadInfo()
{
    CWayData way;
    if (!m_info.getData()->isLoaded()) {
        if (getWay(&way))
            setInfo(&way);
    }
}

bool CWay::getStart(CWayPosition *start)
{
    bool found = false;
    start->clear();
    loadInfo();
    if (m_info.getData()->isLoaded()) {
        found = true;
        *start = m_info.getData()->getStart();
    } else if (m_kind == 5) {
        if (m_info.getData()->getStart().isValid() == 1) {
            found = true;
            *start = m_info.getData()->getStart();
        }
    }
    return found;
}

bool CWay::getPositions(CWayPosition *start, CWayPosition *end, int *length, int &direction)
{
    bool found = false;
    start->clear();
    end->clear();
    *length = -1;
    direction = 0;
    if (isTripSegment()) {
        int country = getCountry();
        CCountryPosition position;
        if (getCountryLevel(country) > 1 && getCountryPosition(country, 1, &position) == 0) {
            *start = CWayPosition(position.m_position);
            *end = *start;
            found = true;
        }
    } else {
        loadInfo();
        if (m_info.getData()->isLoaded()) {
            *start = m_info.getData()->getStart();
            *end = m_info.getData()->getEnd();
            *length = m_info.getData()->getLength();
            direction = m_info.getData()->getDirection();
            found = true;
        }
    }
    return found;
}

void CWay::getEnds(CWayPosition *start, CWayPosition *end)
{
    start->clear();
    end->clear();
    if (isTripSegment()) {
        int country = getCountry();
        int level = getCountryLevel(country);
        CCountryPosition position;
        if (level > 0) {
            int precision = 0;
            if (level > 2)
                precision = 2;
            if (getCountryPosition(country, precision, &position) == 0) {
                *start = CWayPosition(position.m_position);
                *end = *start;
            }
        }
    } else {
        *start = m_info.getEnds().m_start;
        *end = m_info.getEnds().m_end;
    }
}

int CWay::getLengthLimit()
{
    int limit = 0;
    loadInfo();
    if (m_info.getData()->isLoaded() && m_info.getData()->getLength() >= 0)
        limit = m_info.getData()->getLength() + 1;
    return limit;
}

bool CWay::updateLength(int *directionChanged)
{
    int direction = 0;
    int length;
    CWayData way;
    getWay(&way);
    if (m_kind == 1) {
        length = getWayLength(&way);
        direction = getWayDirection(&way);
    } else {
        length = getAreaLength(&way);
    }
    *directionChanged = m_direction != direction && direction != -1;
    if (*directionChanged) {
        setLength(length, direction);
        return true;
    }
    if (m_length != length) {
        setLength(length, m_direction);
        return true;
    }
    return false;
}

bool CWay::getWay(CWayData *way)
{
    CWayData alternative;
    int error;
    way->clear();
    if (m_kind == 1) {
        way->setCurrent();
        error = way->load();
    } else {
        const char *name = getWayName(m_wayId);
        if (!name)
            return false;
        way->setName(name);
        error = way->search();
        if (error == 0) {
            alternative.setName(name);
            setInfo(&alternative);
            if (m_info.getData()->getAlternative() > 0)
                selectAlternative(way, m_info.getData()->getAlternative());
        }
    }
    return error == 0;
}
