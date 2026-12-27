/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CTmcCarPositionC1Ev=0x08267cc8 _ZN14CTmcLinkReaderC1Ev=0x08ecdb84 __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcTrackLocationTables.h"
#include "tmcSystem.h"

struct STmcLinkAttributes {
    int m_0[10];
    unsigned char m_state;
    short m_42;
    short m_area;
    int m_48[5];
};

class CTmcCarPosition {
public:
    CTmcCarPosition();

    int read(unsigned *link, int *heading, STmcPosition *position) __asm__("FUN_08267d30");
    void update() __asm__("FUN_08267eb4");

    short m_area;
    unsigned short m_segment;
    int m_state;
    int m_time;
    STmcPosition m_position;
    int m_heading;
};

int xacFirstAttribute(unsigned segment, unsigned direction, STmcLinkAttributes *attributes) __asm__("FUN_082731a4");
int tmcStateOfCountry(int country) __asm__("FUN_08261bbc");
int tmcNearestArea(const STmcPosition *position) __asm__("FUN_08264bb4");
int tmcCountryOfArea(int area) __asm__("FUN_0827e02c");
int tmcIsPositionKnown() __asm__("FUN_0826123c");
STmcPosition tmcStoredPosition(const CTmcCarPosition *car) __asm__("FUN_08268040");

CTmcCarPosition::CTmcCarPosition()
    : m_area(-1), m_segment(0xffff), m_state(0), m_time(-1), m_position(tmcNoPosition), m_heading(-1)
{
}

class CTmcLinkReader {
public:
    CTmcLinkReader();
    int isInvalid() __asm__("FUN_08ecce40");
    int current() __asm__("FUN_08ecd214");

private:
    int m_data[222];
};

struct STmcMatch {
    int m_twid;
    char m_direction;
    int m_8[7];
};

struct STmcMatchMessage {
    int m_0[3];
    short m_count;
    int m_heading;
    int m_20[6];
    STmcPosition m_position;
    int m_56[7];
    STmcMatch m_matches[10];
    int m_444[10];
};

struct STmcPositionMessage {
    int m_state;
    STmcPosition m_position;
    int m_16[19];
};

enum { SYSTEM_SHARED_POSITION = 8 };
enum { BASKET_MATCH = 3, BASKET_POSITION = 4 };

extern unsigned systemState __asm__("d_09d11b3c");
unsigned onceControl(unsigned *flags, unsigned mask) __asm__("FUN_0804b36c");
int simulatePosition(STmcMatchMessage *match, STmcPositionMessage *position) __asm__("FUN_0829a528");
int readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");

inline short isSystemState(int flag)
{
    return (onceControl(&systemState, 0) & flag) != 0;
}

inline int isUsable(const STmcPositionMessage *message)
{
    switch (message->m_state) {
    case 3:
    case 4:
        return 1;
    }
    return 0;
}

int CTmcCarPosition::read(unsigned *link, int *const heading, STmcPosition *position)
{
    int isRead = 0;
    *link = 0;
    CTmcLinkReader reader;
    STmcPositionMessage status;
    STmcMatchMessage match;
    if (!reader.isInvalid())
        *link = reader.current();
    int isMatched = 0;
    int isPositioned = 0;
    int isMatchRead = 0;
    if (isSystemState(SYSTEM_SHARED_POSITION) && !simulatePosition(&match, &status) && isUsable(&status)) {
        isMatched = 1;
        isPositioned = 1;
    } else {
        isMatchRead = (unsigned short)readBasket(BASKET_MATCH, &match, sizeof(match)) == sizeof(match);
        if ((unsigned short)readBasket(BASKET_POSITION, &status, sizeof(status)) == sizeof(status) && isUsable(&status)) {
            isMatched = isMatchRead;
            isPositioned = 1;
        }
    }
    if (isPositioned) {
        *position = status.m_position;
        isRead = 1;
    } else if (isMatchRead && !tmcIsNoPosition(&match.m_position)) {
        *position = match.m_position;
        isRead = 1;
    } else {
        *position = tmcNoPosition;
    }
    if (isMatched) {
        *heading = match.m_heading;
        isRead = 1;
        if (!*link && match.m_count > 0) {
            int direction = match.m_matches[0].m_direction == 1;
            *link = match.m_matches[0].m_twid | direction;
        }
    }
    if (*link)
        isRead = 1;
    return isRead;
}

void CTmcCarPosition::update()
{
    unsigned link = 0;
    STmcPosition position = tmcNoPosition;
    if (!read(&link, &m_heading, &position))
        return;
    int time = navTime();
    if (time == -1)
        time = 0;
    if (position.m_x || position.m_y)
        m_position = position;
    int isOld = 0;
    if (m_time == -1 || time - m_time > 1499)
        isOld = 1;
    if (link) {
        if (m_segment == link >> 16)
            return;
        STmcLinkAttributes attributes;
        if (!xacFirstAttribute(link & 0xffff7ffe, link & 1, &attributes)) {
            m_area = attributes.m_area;
            m_state = tmcStateOfCountry(attributes.m_state);
            m_segment = link >> 16;
            m_time = time;
            return;
        }
        m_segment = 0xffff;
    } else {
        m_segment = 0xffff;
    }
    if (isOld) {
        int area = tmcNearestArea(&position);
        m_area = area;
        m_state = tmcStateOfCountry(tmcCountryOfArea(area));
        m_time = time;
    }
}

STmcPosition tmcStoredPosition(const CTmcCarPosition *car)
{
    STmcPosition position = tmcNoPosition;
    if (tmcIsPositionKnown())
        position = car->m_position;
    return position;
}
