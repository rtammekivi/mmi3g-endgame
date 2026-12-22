/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CTmcCarPositionC1Ev=0x08267cc8 __movstrSI12_i4=0x0804d180 */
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
