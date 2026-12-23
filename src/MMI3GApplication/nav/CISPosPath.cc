/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CISPosXYC1Ev=0x08ee22bc _ZN8CISPosXYC1Eff=0x08ee939e _ZN8CISPosXYC1ERKS_=0x08ee9834 _FSin=0x0804a10c _FSqrt=0x08049788 _FTan=0x0804c5b0 memcpy=0x08049910 __fpscr_values=0x09a61230 */
#include "CISPosPath.h"

extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float _FSqrt(float value);
extern "C" float _FTan(float value);

extern int pathAmount __asm__("d_09a5c024");
extern int maximumPathAmount __asm__("d_09a5c028");
extern int createdPathAmount __asm__("d_09a5c02c");
extern const char s_path[] __asm__("s_09917eb0");

int format(char *buffer, int size, const char *text, ...) __asm__("FUN_08e85840");

static const float Radius = 6378137.0f;
static const float Radian = 0.017453292f;

int CISPosPathAttributes::getClass()
{
    switch (m_link->m_road.m_class & 7) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
    default:
        return 4;
    case 5:
        return 5;
    case 6:
        return 9;
    case 7:
        return 10;
    }
}

int CISPosPathAttributes::getState()
{
    switch ((m_link->m_road.m_class >> 10) & 7) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
    default:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    }
}

int CISPosPathAttributes::isClosed(int isReverse)
{
    if (isReverse)
        return (m_link->m_road.m_class & 24) == 24 || ((m_link->m_road.m_class >> 3) & 3) - m_link->m_road.m_isForward == 1;
    return (m_link->m_road.m_class & 24) == 24 || m_link->m_road.m_isForward + ((m_link->m_road.m_class >> 3) & 3) == 2;
}

int CISPosPathAttributes::get8()
{
    switch ((m_link->m_road.m_class >> 5) & 7) {
    case 0:
        return 300;
    case 1:
        return 130;
    case 2:
        return 100;
    case 3:
        return 90;
    case 4:
        return 70;
    case 5:
    default:
        return 50;
    case 6:
        return 30;
    case 7:
        return 10;
    }
}

int CISPosPathAttributes::get24()
{
    return (m_link->m_road.m_guidance & 12) != 0;
}

int CISPosPathAttributes::get40()
{
    return (m_link->m_road.m_flags & 24) != 0;
}

int CISPosPathAttributes::get44()
{
    return (m_link->m_road.m_flags & 96) != 0;
}

void *CISPosPath::operator new(unsigned, void *memory) throw()
{
    pathAmount++;
    createdPathAmount++;
    if (pathAmount > maximumPathAmount)
        maximumPathAmount = pathAmount;
    return memory;
}

CISPosXY CISPosPath::getStart()
{
    return toMap(m_link.m_start);
}

CISPosXY CISPosPath::getEnd()
{
    return toMap(m_link.m_road.m_end);
}

float CISPosPath::getNearestOffset(const CISPosXY &position)
{
    CISPosXY foot;
    float distance;
    return getOffset(position, foot, -1.0f, distance);
}

float CISPosPath::getHeadingOffset(const CISPosXY &position, float heading)
{
    CISPosXY foot;
    float distance;
    return getOffset(position, foot, heading, distance);
}

CISPosXY CISPosPath::getPoint(float offset)
{
    CISPosXY point = getStart();
    point.moveAlong(getStartAngle(), offset);
    return point;
}

float CISPosPath::getOffset(CISPosXY position, CISPosXY &foot, float heading, float &distance)
{
    CISPosXY start = getStart();
    CISPosXY end = getEnd();
    float offset;
    float startX = start.getX();
    float endX = end.getX();
    float x = position.getX();
    float scale = _FSin((startX + endX) * Radian * 0.5f, 1);
    float startY = start.getY() * scale;
    float endY = end.getY() * scale;
    float y = position.getY() * scale;
    float deltaY = startY - endY;
    float deltaX = startX - endX;
    float square = deltaY * deltaY + deltaX * deltaX;
    if (!(square > 0.0f) || scale == 0.0f) {
        foot = position;
        distance = 0.0f;
        return 0.0f;
    }
    offset = _FSqrt(square);
    float part = ((startY - y) * deltaY + (startX - x) * deltaX) / square;
    foot = CISPosXY((startY - part * deltaY) / scale, startX - part * deltaX);
    distance = getDistance(position, foot);
    offset = part * offset * Radian * Radius;
    if (heading >= 0.0f) {
        float angle = getAngle(offset);
        float side = _FTan((heading - angle) * Radian) * distance;
        float difference = ::getAngle(getStart(), position) - angle;
        if (difference < -180.0f)
            difference += 360.0f;
        else if (difference > 180.0f)
            difference -= 360.0f;
        if (difference >= 0.0f)
            offset += side;
        else
            offset -= side;
        foot = getPoint(offset);
    }
    return offset;
}

char *CISPosPath::trace(char *buffer, int size)
{
    format(buffer, size, s_path, getTwid().getVid(), getTwid().isReverse(), getStartAngle(), getEndAngle(), getStart().getY(), getStart().getX(), getEnd().getY(), getEnd().getX(), getLength());
    return buffer;
}
