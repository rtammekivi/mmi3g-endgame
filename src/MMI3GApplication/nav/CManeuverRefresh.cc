/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

class CManeuverFlags {
public:
    void set(int flag) __asm__("FUN_0820236c");
};

class CRouteSegment {
public:
    int getType() __asm__("FUN_082207a4");
    int getStartLength() __asm__("FUN_082207e0");
    int getEndLength() __asm__("FUN_082207f0");
    int getStartWay() __asm__("FUN_08220800");
    int getEndWay() __asm__("FUN_08220810");
    int isLast() __asm__("FUN_0822088c");
    int isFirst() __asm__("FUN_0822089e");
    const CWayPosition *getStart() __asm__("FUN_082208ea");
    const CWayPosition *getEnd() __asm__("FUN_082208fe");
};

class CWay {
public:
    void getEnds(CWayPosition *start, CWayPosition *end) __asm__("FUN_0822925c");
    int getLengthLimit() __asm__("FUN_08229328");
    int getPositions(CWayPosition *start, CWayPosition *end, int *length, int &direction) __asm__("FUN_08228fb8");
    int getOptions() __asm__("FUN_08228a38");
    int isAlternative() __asm__("FUN_08220958");
};

struct CTripDefinition;

class CRouteSegmentInfo {
public:
    int isRequested(int flag) __asm__("FUN_08202600");
    int getSegmentEnd(int way, int isEnd, CWayPosition *position) __asm__("FUN_08220db8");
    int updateStart(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220e34");
    void update(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220f7c");

private:
    int m_values[1021];
    int m_startWay;
    int m_endWay;
    CWayPosition m_start;
    CWayPosition m_end;
    CWayPosition m_target;
    CWayPosition m_current;
    CWayPosition m_first;
    CWayPosition m_next;
    CWayPosition m_last;
    short m_isActive;
    int m_length;
    int m_startLength;
    int m_endLength;
    unsigned char m_options;
    char m_values2[1695];
    CManeuverFlags m_flags;
};

inline int hasOption(int options, int option)
{
    return options & option;
}

void CRouteSegmentInfo::update(CRouteSegment *segment, const CTripDefinition *trip, CWay *way)
{
    if (isRequested(128) && m_isActive)
        m_flags.set(128);
    if (isRequested(129))
        m_flags.set(129);
    if (isRequested(130)) {
        m_startWay = segment->getStartWay();
        if (m_startWay)
            m_flags.set(130);
    }
    if (isRequested(131)) {
        m_endWay = segment->getEndWay();
        if (m_endWay)
            m_flags.set(131);
    }
    if (isRequested(132)) {
        m_startLength = segment->getStartLength();
        if (m_startLength != -1)
            m_flags.set(132);
    }
    if (isRequested(133)) {
        m_endLength = segment->getEndLength();
        if (m_endLength != -1)
            m_flags.set(133);
    }
    if (isRequested(134)) {
        if (segment->getType() == 1)
            m_length = way->getLengthLimit();
        else
            m_length = segment->getEndLength() - segment->getStartLength();
        if (m_length)
            m_flags.set(134);
    }
    if (isRequested(135)) {
        if (segment->getStart()->isValid()) {
            m_start = *segment->getStart();
            m_flags.set(135);
        } else if (getSegmentEnd(segment->getStartWay(), 0, &m_start)) {
            m_flags.set(135);
        }
    }
    if (isRequested(136)) {
        if (segment->getEnd()->isValid()) {
            m_end = *segment->getEnd();
            m_flags.set(136);
        } else if (getSegmentEnd(segment->getEndWay(), 1, &m_end)) {
            m_flags.set(136);
        }
    }
    if (segment->isFirst() || segment->getType() == 1) {
        way->getEnds(&m_first, &m_last);
        if (isRequested(141) && m_first.isValid())
            m_flags.set(141);
        if (isRequested(138) && m_last.isValid())
            m_flags.set(138);
    }
    if (segment->isLast() || segment->getType() == 1) {
        if (isRequested(137)) {
            if (segment->getEnd()->isValid()) {
                m_target = *segment->getEnd();
                m_flags.set(137);
            } else if (getSegmentEnd(segment->getEndWay(), 1, &m_target)) {
                m_flags.set(137);
            }
        }
        if (isRequested(142)) {
            int length = -1;
            int direction = 0;
            if (!way->getPositions(&m_current, &m_next, &length, direction))
                updateStart(segment, trip, way);
            if (isRequested(139) && m_next.isValid())
                m_flags.set(139);
            if (m_current.isValid())
                m_flags.set(142);
        }
    }
    if (isRequested(140)) {
        if (hasOption(way->getOptions(), 2))
            m_options |= 128;
        if (way->isAlternative())
            m_options |= 64;
        if (m_options)
            m_flags.set(140);
    }
}
