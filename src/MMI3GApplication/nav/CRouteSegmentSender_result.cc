/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "CNavTrace.h"

enum {
    NAME_SIZE = 224,
    ROAD_NUMBER_SIZE = 20,
    ROAD_COUNT = 8,
    NAME_COUNT = 32,
    NAME_EXIT_NUMBER = 6,
    NO_NAME = 0x3ffff
};

enum {
    SEGMENT_START = 1,
    SEGMENT_TURN = 5,
    SEGMENT_FERRY = 6,
    SEGMENT_AREA = 16
};

extern const CNavTraceChannel segmentTrace __asm__("d_09b9e824");
extern const char s_exitNumberFailed[] __asm__("s_09422a6c");
extern const char s_previousDisabled[] __asm__("s_09422ac0");

class CSegmentName {
private:
    int m_values[12];
};

class CSegmentNames {
public:
    const CSegmentName *at(unsigned int index) const __asm__("FUN_0820f244");

private:
    int m_values[97];
};

class CSegmentId {
public:
    int level() const __asm__("FUN_081fcf8c");
    int isEmpty() const __asm__("FUN_081fcf18");
    int nodeType() const __asm__("FUN_08214308");

private:
    int m_values[7];
};

class CWayPosition {
private:
    int m_values[3];
};

class CSegmentArea {
public:
    int isEmpty() const __asm__("FUN_08209a38");

private:
    int m_values[6];
};

class CSegmentPosition {
public:
    void getFirstPosition(CWayPosition *position) __asm__("FUN_08220678");

private:
    int m_values[40];
};

class CRouteSegment {
public:
    virtual void init();
    const CSegmentName *getRoad() __asm__("FUN_0821e95c");
    int getType() __asm__("FUN_082207a4");
    CSegmentName getNextRoad() __asm__("FUN_082207b8");
    int getStartLength() __asm__("FUN_082207e0");
    int getEndLength() __asm__("FUN_082207f0");
    int getStartWay() __asm__("FUN_08220800");
    int getEndWay() __asm__("FUN_08220810");
    int getTotalLength() __asm__("FUN_08220820");
    int getRemainingLength() __asm__("FUN_08220830");
    int getNameId() __asm__("FUN_08220840");
    unsigned short getAttributes() __asm__("FUN_08220852");
    int getSpeedClass() __asm__("FUN_08220868");
    int getRoadClass() __asm__("FUN_0822087a");
    int isLast() __asm__("FUN_0822088c");
    int isFirst() __asm__("FUN_0822089e");
    const CSegmentArea &getArea() __asm__("FUN_082208c2");
    int getTime() __asm__("FUN_08220912");

    CSegmentId m_id;
    int m_32[53];
    CSegmentNames m_names;
    CSegmentPosition m_position;
};

struct CTripDefinition {
    struct CSegment {
        int m_way;
        int m_values[3];
    };

    int m_segmentCount;
    int m_currentSegment;
    CSegment m_segments[60];
};

struct CWayElement;

class CWay {
public:
    int isTripWay() __asm__("FUN_08228d0c");
    int isRoute() __asm__("FUN_08228d22");
    int isDestination() __asm__("FUN_08228d4c");
    int isWayPoint() __asm__("FUN_08228d60");
    int isPending() __asm__("FUN_08228d78");
    int isMainRoad() __asm__("FUN_08228e30");
    int isExpanded() __asm__("FUN_08228e64");
    int isAlternative() __asm__("FUN_08228a5c");
    int getTripSegment() __asm__("FUN_081fd06a");
    int getState() __asm__("FUN_08212c1c");
    int getAlternative() __asm__("FUN_08220938");
    const CWayElement *getElement() __asm__("FUN_082289e4");
    const CSegmentId &getPreviousId() __asm__("FUN_0822096a");
};

struct SWayInfo {
    int m_length;
    int m_4[38];
    int m_delay;
    int m_160[2];
    int m_distance;
    int m_172[10];
};

class CSegmentFlags {
public:
    void set(int flag) __asm__("FUN_0820236c");
    void setOption(int option) __asm__("FUN_082024c0");

private:
    int m_values[8];
};

int isEndOfTrip(int start, int end) __asm__("FUN_08201924");
int readRoadNumber(int way, char *text, int size) __asm__("FUN_08223ff0");
int readWayName(int way, char *text, int size) __asm__("FUN_08223c58");
int readName(int name, char *text, int size) __asm__("FUN_08279acc");
int readNameIds(int way, int kind, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
int getWayType(int way, int *type) __asm__("FUN_08223d64");
int readWayInfo(const CWayElement *way, SWayInfo *info) __asm__("FUN_08ecd8e0");
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class CRouteSegmentSender {
public:
    int isRequested(int flag) __asm__("FUN_08202600");
    int isOptionRequested(int option) __asm__("FUN_08202678");
    int writeName(const CSegmentName *name, char *text) __asm__("FUN_08220d70");
    int updateStart(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220e34");
    short getIcon(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220b08");
    int readArea(CWay *way, CSegmentArea *area) __asm__("FUN_08220c4c");
    int readSpeed(int way, char *text, int *speed) __asm__("FUN_08221424");
    int getSegmentEnd(int way, int isEnd, CWayPosition *position) __asm__("FUN_08220db8");
    int getWayClass(int way) __asm__("FUN_08220d14");
    void sendToResult(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_082214d4");

private:
    int updateArea(CRouteSegment *segment, CWay *way)
    {
        if (segment->getType() == SEGMENT_START)
            return way->isRoute() && readArea(way, &m_area);
        m_area = segment->getArea();
        return !m_area.isEmpty();
    }

    int m_0[21];
    int m_totalLength;
    int m_remainingLength;
    int m_time;
    int m_drivenLength;
    char m_roadNames[ROAD_COUNT][NAME_SIZE];
    char m_road[NAME_SIZE];
    char m_way[NAME_SIZE];
    char m_roadNumber[ROAD_NUMBER_SIZE];
    char m_nextRoad[NAME_SIZE];
    char m_exitNumber[NAME_SIZE];
    int m_2808[274];
    int m_isExpanded;
    short m_icon;
    unsigned char m_iconFlags;
    int m_3912[3];
    unsigned short m_attributes;
    int m_speedClass;
    int m_roadClass;
    int m_wayType;
    int m_state;
    CSegmentArea m_area;
    int m_speedChange;
    int m_startSpeed;
    int m_endSpeed;
    int m_startClass;
    int m_endClass;
    int m_nodeType;
    int m_delay;
    int m_distance;
    CSegmentId m_previousId;
    int m_4028[16];
    CWayPosition m_start;
    int m_4104[27];
    int m_roadKind;
    int m_4216[418];
    CSegmentFlags m_flags;
};

void CRouteSegmentSender::sendToResult(CRouteSegment *segment, const CTripDefinition *trip, CWay *way)
{
    if (isRequested(3)) {
        if (writeName(segment->getRoad(), m_road))
            m_flags.set(3);
    }
    if (isRequested(4)) {
        const CSegmentName road = segment->getNextRoad();
        if (writeName(&road, m_nextRoad))
            m_flags.set(4);
    }
    if (isRequested(7) || isRequested(21)) {
        if (updateStart(segment, trip, way)) {
            if (isRequested(7))
                m_flags.set(7);
            if (isRequested(21))
                m_flags.set(21);
        }
    }
    if (isRequested(11)) {
        for (unsigned int i = 0; i < ROAD_COUNT; i++) {
            if (!writeName(segment->m_names.at(i), m_roadNames[i]))
                break;
            m_flags.set(11);
        }
    }
    if (isRequested(5)) {
        if (segment->getNameId() == NO_NAME) {
            if (readWayName(segment->getEndWay(), m_way, NAME_SIZE))
                m_flags.set(5);
        } else {
            if (!readName(segment->getNameId(), m_way, NAME_SIZE))
                m_flags.set(5);
        }
    }
    if (isRequested(46)) {
        if (segment->getEndWay()) {
            if (readRoadNumber(segment->getEndWay(), m_roadNumber, ROAD_NUMBER_SIZE))
                m_flags.set(46);
        }
    }
    if (isRequested(1)) {
        m_totalLength = segment->getTotalLength();
        m_flags.set(1);
    }
    if (isRequested(2)) {
        m_remainingLength = segment->getRemainingLength();
        m_flags.set(2);
    }
    if (isRequested(10) && way->isExpanded()) {
        if ((unsigned int)segment->getType() <= 4 || segment->getType() == SEGMENT_FERRY) {
            m_isExpanded = 1;
            m_flags.set(10);
        }
    }
    if (isOptionRequested(1)) {
        if (segment->getTotalLength() - segment->getRemainingLength() >= 0) {
            m_drivenLength = segment->getTotalLength() - segment->getRemainingLength();
            m_flags.setOption(1);
        }
    }
    if (isRequested(9)) {
        m_icon = getIcon(segment, trip, way);
        if (m_icon)
            m_flags.set(9);
        if (way->isAlternative()) {
            m_iconFlags = 2;
            if (isEndOfTrip(segment->getStartLength(), segment->getEndLength()))
                m_iconFlags |= 1;
            else if (segment->isLast())
                m_iconFlags = 4;
            m_flags.set(9);
        }
    }
    if (segment->m_id.level() == 3)
        m_state = 6;
    else
        m_state = way->getState();
    if (isRequested(13))
        m_flags.set(13);
    if (isRequested(15)) {
        m_speedClass = segment->getSpeedClass();
        m_flags.set(15);
    }
    if (isRequested(16)) {
        m_roadClass = segment->getRoadClass();
        m_flags.set(16);
    }
    if (isRequested(17)) {
        short count = 0;
        int ids[NAME_COUNT];
        int kinds[NAME_COUNT];
        if (!readNameIds(segment->getEndWay() & 0xffff7ffe, 2, NAME_COUNT, &count, ids, kinds)) {
            for (int i = 0; i < count; i++) {
                if (kinds[i] == NAME_EXIT_NUMBER) {
                    if (!readName(ids[i], m_exitNumber, NAME_SIZE))
                        m_flags.set(17);
                    else
                        navTrace(segmentTrace, s_exitNumberFailed, i, ids[i]);
                    break;
                }
            }
        }
    }
    if (isRequested(18)) {
        if (getWayType(segment->getStartWay(), &m_wayType))
            m_flags.set(18);
    }
    if (isRequested(12))
        m_flags.set(12);
    if (isRequested(14)) {
        m_attributes = segment->getAttributes();
        if (segment->getType()) {
            if (way->isDestination())
                m_attributes |= 0x200;
            if (way->isWayPoint())
                m_attributes |= 0x100;
        }
        if (m_attributes)
            m_flags.set(14);
    }
    if (isRequested(25)) {
        m_time = segment->getTime();
        m_flags.set(25);
    }
    if (isRequested(22)) {
        if (updateArea(segment, way))
            m_flags.set(22);
    }
    if (isRequested(26) || isRequested(31) || isRequested(32)) {
        char text[256];
        int endSpeed;
        int startSpeed;
        const int hasEnd = readSpeed(segment->getEndWay(), text, &endSpeed);
        const int hasStart = readSpeed(segment->getStartWay(), text, &startSpeed);
        if (isRequested(31) && hasStart) {
            m_startSpeed = startSpeed;
            m_flags.set(31);
        }
        if (isRequested(32) && hasEnd) {
            m_endSpeed = endSpeed;
            m_flags.set(32);
        }
        if (isRequested(26) && hasStart) {
            if (hasEnd) {
                m_speedChange = endSpeed - startSpeed;
                m_flags.set(26);
            }
        }
    }
    if (isRequested(20)) {
        if (segment->getType() == SEGMENT_AREA) {
            segment->m_position.getFirstPosition(&m_start);
            m_flags.set(20);
        } else {
            if (getSegmentEnd(segment->getStartWay(), 0, &m_start))
                m_flags.set(20);
        }
    }
    if (isRequested(27)) {
        if (segment->getType() == SEGMENT_START || (segment->getType() == SEGMENT_TURN && segment->isFirst())) {
            if (way->isTripWay()) {
                const int index = way->getTripSegment();
                if (index >= 0 && trip->m_segmentCount > index) {
                    if (index > 0)
                        m_startClass = getWayClass(trip->m_segments[index].m_way);
                    else
                        m_startClass = way->getAlternative() == 1 ? 3 : 1;
                }
            } else {
                m_startClass = 1;
            }
        }
        if (m_startClass)
            m_flags.set(27);
    }
    if (isRequested(28)) {
        if (segment->getType() == SEGMENT_START || (segment->getType() == SEGMENT_TURN && segment->isLast())) {
            if (way->isTripWay()) {
                const int index = way->getTripSegment();
                if (index >= 0 && trip->m_segmentCount > index)
                    m_endClass = getWayClass(trip->m_segments[index + 1].m_way);
            } else {
                m_endClass = 1;
            }
        }
        if (m_endClass)
            m_flags.set(28);
    }
    if (isRequested(45)) {
        if (segment->getType() == SEGMENT_START || (segment->getType() == SEGMENT_TURN && segment->isLast())) {
            if (way->isTripWay()) {
                if (way->isMainRoad())
                    m_roadKind = 128;
                else
                    m_roadKind = 1;
                m_flags.set(45);
            }
        }
    }
    if (isRequested(33)) {
        m_nodeType = segment->m_id.nodeType();
        if (m_nodeType)
            m_flags.set(33);
    }
    if (isRequested(38) || isRequested(37)) {
        SWayInfo info;
        if (!readWayInfo(way->getElement(), &info)) {
            if (isRequested(37)) {
                m_delay = info.m_delay;
                m_flags.set(37);
            }
            if (isRequested(38)) {
                m_distance = info.m_distance;
                m_flags.set(38);
            }
        }
    }
    if (isRequested(39)) {
        m_previousId = way->getPreviousId();
        if (!m_previousId.isEmpty())
            m_flags.set(39);
    }
    if (way->isPending()) {
        if (isRequested(40) || isRequested(41) || isRequested(42))
            navTrace(segmentTrace, s_previousDisabled);
    }
}
