/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel segmentTrace __asm__("d_09b9e824");
extern const char s_firstAndLast[] __asm__("s_09422a08");

class CRouteSegment {
public:
    int getState() __asm__("FUN_082208b0");
    int isFirst() __asm__("FUN_0822089e");
    int isLast() __asm__("FUN_0822088c");
    int getLength() __asm__("FUN_08220800");
    int getTime() __asm__("FUN_08220810");
};

class CRouteWay {
public:
    int getType() __asm__("FUN_08219e62");
};

class CRouteSegmentSender {
public:
    void setSegment(CRouteSegment *segment, CRouteWay *way) __asm__("FUN_08220a08");

private:
    int m_values[978];
    int m_state;
    int m_isFirst;
    int m_isLast;
    int m_values2[63];
    short m_type;
    int m_values3[440];
    int m_length;
    int m_time;
};

void CRouteSegmentSender::setSegment(CRouteSegment *segment, CRouteWay *way)
{
    m_state = segment->getState();
    m_isFirst = segment->isFirst();
    m_isLast = segment->isLast();
    if (m_isFirst && m_isLast)
        navTrace(segmentTrace, s_firstAndLast);
    m_length = segment->getLength();
    m_time = segment->getTime();
    m_type = way->getType();
}
