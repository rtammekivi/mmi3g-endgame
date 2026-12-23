/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavWayTableC1EP12CNavWayStorePKi=0x08ed713a _ZN12CNavWayTableD1Ev=0x08ed7150 _ZN15CNavWayPositionD1Ev=0x08ed6994 */
#include "CNavTelegram.h"

class CNavWayStore;

class CNavWayPosition {
public:
    ~CNavWayPosition() __asm__("FUN_08ed6994");

private:
    int m_values[5];
};

class CNavWayCursor {
public:
    CNavWayCursor &advance(int count) __asm__("FUN_08ecc068");
    int value() __asm__("FUN_08ecc0b0");
    CNavWayCursor &next() __asm__("FUN_08ecc048");

private:
    int m_0;
    int m_4;
    CNavWayPosition m_position;
};

class CNavWayTable {
public:
    CNavWayTable(CNavWayStore *store, const int *list) __asm__("FUN_08ed713a");
    ~CNavWayTable() __asm__("FUN_08ed7150");
    CNavWayCursor first() __asm__("FUN_08ecc0dc");

private:
    CNavWayStore *m_store;
    const int *m_list;
    int m_isOpen;
};

CNavWayStore *wayStore() __asm__("FUN_08ed6758");
int routeState(const SNavRouteInfo *route) __asm__("FUN_08ecc760");

static inline int flagOf(int flags, int mask)
{
    return flags & mask;
}

int CNavRouteTelegram::criteriaOf(int flags)
{
    int criteria = 0;
    if (!flagOf(flags, 1))
        return 0;
    if (flagOf(flags, 2))
        criteria = 1;
    if (flagOf(flags, 4))
        criteria |= 2;
    if (flagOf(flags, 8))
        criteria |= 4;
    if (flagOf(flags, 16))
        criteria |= 8;
    if (flagOf(flags, 32))
        criteria |= 16;
    return criteria;
}

int CNavRouteTelegram::encodeDetails()
{
    int value;
    if (!m_route)
        return 0;
    begin();
    put(0, 5);
    put(1, 2);
    value = m_route->m_length;
    if (value) {
        put(0, 5);
        put(value, 32);
    }
    value = m_route->m_time;
    if (value) {
        put(1, 5);
        put(value, 32);
    }
    value = m_route->m_delay;
    if (value) {
        put(2, 5);
        put(value, 32);
    }
    value = m_route->m_84;
    if (value) {
        put(3, 5);
        put(value, 32);
    }
    value = m_route->m_140;
    if (value) {
        put(4, 5);
        put(value, 32);
    }
    value = m_route->m_kinds & 7;
    if (value) {
        put(5, 5);
        put(value, 16);
    }
    value = m_route->m_ways;
    if (value) {
        put(6, 5);
        put(value, 16);
    }
    value = m_route->m_146;
    if (value) {
        put(7, 5);
        put(value, 16);
    }
    value = m_route->m_148;
    if (value) {
        put(8, 5);
        put(value, 16);
    }
    value = m_route->m_150;
    if (value) {
        put(9, 5);
        put(value, 16);
    }
    value = m_route->m_152;
    if (value) {
        put(10, 5);
        put(value, 16);
    }
    value = m_route->m_154;
    if (value) {
        put(11, 5);
        put(value, 16);
    }
    value = m_route->m_156;
    if (value) {
        put(12, 5);
        put(value, 16);
    }
    value = m_route->m_158;
    if (value) {
        put(13, 5);
        put(value, 16);
    }
    value = m_route->m_162;
    if (value) {
        put(14, 5);
        put(value, 16);
    }
    value = m_route->m_164;
    if (value) {
        put(15, 5);
        put(value, 16);
    }
    value = m_route->m_166;
    if (value) {
        put(16, 5);
        put(value, 16);
    }
    value = m_route->m_168;
    if (value) {
        put(16, 5);
        put(value, 16);
    }
    value = m_route->m_170;
    if (value) {
        put(18, 5);
        put(value, 16);
    }
    m_state = Ways;
    return finish();
}

int CNavRouteTelegram::encodeHead()
{
    int value;
    if (!m_route)
        return 0;
    begin();
    put(0, 5);
    put(0, 2);
    value = routeState(m_route);
    if (value) {
        put(0, 5);
        put(value, 4);
    }
    value = m_route->m_source;
    if (value) {
        put(3, 5);
        put(value, 32);
    }
    value = m_route->m_destination;
    if (value) {
        put(2, 5);
        put(value, 32);
    }
    value = criteriaOf(m_route->m_flags);
    if (value) {
        put(1, 5);
        put(value, 32);
    }
    m_wayCount = m_route->m_ways;
    put(4, 5);
    put(m_wayCount, 16);
    value = m_reference->m_id;
    put(5, 5);
    put(value, 16);
    if (m_reference->m_kind) {
        value = m_reference->m_kind;
        if (value) {
            put(6, 5);
            put(value, 16);
        }
        if (m_reference->m_kind == 2) {
            value = m_reference->m_index;
            put(7, 5);
            put(value, 16);
            value = m_reference->m_count;
            put(8, 5);
            put(value, 16);
        }
    }
    m_state = Details;
    return finish();
}

int CNavRouteTelegram::encodeWays()
{
    if (!m_route)
        return 0;
    begin();
    put(0, 5);
    put(2, 2);
    int count;
    if (m_wayIndex + MaxWays > m_wayCount) {
        count = m_wayCount - m_wayIndex;
        m_state = Done;
    } else {
        m_state = Ways;
        count = MaxWays;
    }
    put(0, 5);
    put(count, 8);
    put(1, 5);
    put(m_wayIndex, 16);
    if (count > MaxWays)
        return 0;
    int words[MaxWays];
    CNavWayTable table(wayStore(), &m_route->m_wayList);
    CNavWayCursor cursor = table.first();
    cursor.advance(m_wayIndex);
    for (int i = 0; i < count; i++) {
        words[i] = cursor.value();
        cursor.next();
    }
    putWords(words, count);
    m_wayIndex += count;
    if (m_wayIndex == m_wayCount)
        m_state = Done;
    return finish();
}

int CNavRouteTelegram::encode()
{
    switch (m_state) {
    case Head:
        return encodeHead();
    case Details:
        return encodeDetails();
    case Ways:
        return encodeWays();
    default:
        return 0;
    }
}
