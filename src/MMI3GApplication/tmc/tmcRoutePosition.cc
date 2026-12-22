/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CTmcPathC1Ev=0x08ecdb84 __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcTrackLocationTables.h"

struct STmcSegmentAttributes {
    STmcPosition m_position;
    int m_12[8];
    unsigned short m_area;
    int m_48[5];
};

class CTmcPath {
public:
    CTmcPath();

    int open() __asm__("FUN_08ecce40");
    int length() __asm__("FUN_08ecf9e8");
    int move(int distance) __asm__("FUN_08ecfb84");
    unsigned link() __asm__("FUN_08ecd214");

private:
    int m_0[222];
};

int xacFirstAttribute(unsigned segment, unsigned direction, STmcSegmentAttributes *attributes) __asm__("FUN_082731a4");
int tmcIsRouteGuided() __asm__("FUN_082616f8");
int tmcRoutePositionAhead(int distance, unsigned short *area, STmcPosition *position) __asm__("FUN_08263bd0");

int tmcRoutePositionAhead(int distance, unsigned short *area, STmcPosition *position)
{
    STmcSegmentAttributes attributes;
    int result;
    int move = distance;
    if (!tmcIsRouteGuided()) {
        result = -1;
    } else {
        CTmcPath path;
        if (path.open()) {
            result = -2;
        } else {
            int length = path.length();
            if (distance > length)
                move = length;
            if (path.move(move) < 0) {
                result = -3;
            } else {
                unsigned link = path.link();
                if (!link)
                    result = -4;
                else if (xacFirstAttribute(link & 0xffff7ffe, link & 1, &attributes))
                    result = -5;
                else
                    result = 0;
            }
        }
    }
    if (result == 0) {
        if (area)
            *area = attributes.m_area;
        if (position)
            *position = attributes.m_position;
    } else {
        if (area)
            *area = 0xffff;
        if (position)
            *position = tmcNoPosition;
    }
    return result;
}
