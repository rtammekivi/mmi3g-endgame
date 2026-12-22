/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CNavTrace.h"
#include "CWayPosition.h"

extern const CNavTraceChannel wayInfoTrace __asm__("d_09b0dac8");
extern const char s_updateEnd[] __asm__("s_09423cec");

class CWayPart {
public:
    void getEnds(CWayPosition *start, CWayPosition *end) __asm__("FUN_0822b350");
    void getPosition(int distance, CWayPosition *position) __asm__("FUN_0822b3d4");
    void getPosition(const CWayPosition &way, CWayPosition *position) __asm__("FUN_0822b318");
    int getDistance(const CWayPosition &position) __asm__("FUN_0822b338");

    int m_values[4];
    CWayPoint m_point;
    int m_values2[10];
};

class CWayReader {
public:
    int restart() __asm__("FUN_08ecd180");
    int move(int distance) __asm__("FUN_08ecfb84");
    int getDistance() __asm__("FUN_08ecd380");
    int getCurrentWay() __asm__("FUN_08ecd214");
    int getCurrentPosition() __asm__("FUN_08eccd98");
    int getWay() __asm__("FUN_08ecd164");
    int getPosition() __asm__("FUN_08eccd7c");
};

struct CWayRange {
    int m_values[3];
    CWayPosition m_end;
};

class CWay {
public:
    int isForward() __asm__("FUN_08228d38");
    int getLength() __asm__("FUN_0822af2c");
    CWayRange *getRange() __asm__("FUN_0822af3c");
    int getTripStart(CWayPosition *start, unsigned int *mode) __asm__("FUN_08229208");
};

int readWayPart(int way, int isReverse, CWayPart *part) __asm__("FUN_082731d4");
int isTripWay(const CWayPosition &way, const unsigned int *mode) __asm__("FUN_0822b260");
void selectPosition(const unsigned int *mode, const CWayPosition *end, const CWayPosition &point,
                    const CWayPosition *position, CWayPosition *result) __asm__("FUN_0822b2a0");

class CWayInfoEnd {
public:
    void update(CWay *way, CWayReader *reader) __asm__("FUN_0822b3fc");

private:
    int m_isValid;
    int m_position;
    int m_way;
    CWayPosition m_end;
    CWayPosition m_trip;
    int m_distance;
};

void CWayInfoEnd::update(CWay *way, CWayReader *reader)
{
    if (m_isValid)
        return;
    CWayPart part;
    if (way->isForward()) {
        int length = way->getLength();
        reader->restart();
        reader->move(-length);
        m_distance = reader->getDistance();
        m_way = reader->getCurrentWay();
        m_position = reader->getCurrentPosition();
        navTrace(wayInfoTrace, s_updateEnd, length, m_distance, m_way, m_position);
        if (readWayPart(m_way & 0xffff7ffe, m_way & 1, &part))
            return;
        unsigned int mode = 0;
        if (!way->getTripStart(&m_trip, &mode))
            return;
        if (isTripWay(m_trip, &mode)) {
            part.getPosition(m_distance, &m_end);
            m_trip = m_end;
        } else if (m_distance > 0) {
            part.getPosition(m_distance, &m_end);
            selectPosition(&mode, &way->getRange()->m_end, CWayPosition(part.m_point), &m_end, &m_trip);
        } else {
            part.getPosition(m_trip, &m_end);
            selectPosition(&mode, &way->getRange()->m_end, CWayPosition(part.m_point), &m_end, &m_trip);
        }
        m_isValid = 1;
    } else {
        m_way = reader->getWay();
        m_position = reader->getPosition();
        if (!readWayPart(m_way & 0xffff7ffe, m_way & 1, &part)) {
            unsigned int mode = 0;
            if (way->getTripStart(&m_trip, &mode)) {
                if (isTripWay(m_trip, &mode))
                    part.getEnds(&m_end, &m_trip);
                else
                    part.getPosition(m_trip, &m_end);
                m_distance = part.getDistance(m_end);
                m_isValid = 1;
            } else {
                part.getEnds(&m_end, &m_trip);
                m_distance = 0;
                m_isValid = 1;
            }
        }
    }
}
