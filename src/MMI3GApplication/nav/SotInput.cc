/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcpy -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16SotSegmentReaderC1Ev=0x08ecdb84 memset=0x0804b7cc memcpy=0x08049910 */
#include "SotTrace.h"
#include "SotMatchMessage.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

class SotSegmentReader {
public:
    SotSegmentReader();
    ~SotSegmentReader() {}
    int isInvalid() __asm__("FUN_08ecce40");
    int current() __asm__("FUN_08ecd214");
    int distance() __asm__("FUN_08ecd380");

private:
    int m_data[222];
};

struct SotSegment {
    int m_0[4];
    SNavPoint m_start;
    SNavPoint m_end;
    int m_40[4];
    int m_length;
    int m_60[2];
};


int hasSotOption(int option) __asm__("FUN_08f41c6c");
int readSegment(unsigned int twid, int direction, SotSegment *segment) __asm__("FUN_082731d4");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
void pointOnSegment(const SNavPoint *start, const SNavPoint *end, int length, int offset, SNavPoint *point) __asm__("FUN_0827c844");
int simulatePosition(SotMatchMessage *match, SotPositionMessage *position) __asm__("FUN_0829a528");
int basketCount(int basket) __asm__("FUN_08e82c70");
int readBasket(int basket, void *data, unsigned int size) __asm__("FUN_08e82bdc");
extern const char s_demoFailed[] __asm__("s_09928230");
extern const char s_failed[] __asm__("s_0992825c");

int SotInput::isNew()
{
    if (hasSotOption(8)) {
        SotSegmentReader reader;
        if (!reader.isInvalid()) {
            int way = reader.current();
            int distance = reader.distance();
            int twid = way & ~0x8001;
            int direction = way & 1;
            SotSegment segment;
            if (readSegment(twid, direction, &segment))
                return 0;
            SNavPoint point;
            clearPoint(&point);
            pointOnSegment((const SNavPoint *)&segment, &segment.m_start, segment.m_length, distance, &point);
            memset(&m_match, 0, sizeof(m_match));
            memset(&m_position, 0, sizeof(m_position));
            memcpy(&m_match.m_point, &point, sizeof(point));
            m_match.m_count = 1;
            m_match.m_matches[0].m_twid = twid;
            m_match.m_matches[0].m_direction = direction;
            return 1;
        }
        if (simulatePosition(&m_match, &m_position))
            return 0;
        if (m_time == m_match.m_time)
            return 0;
        return 1;
    }
    int count = basketCount(3);
    if (count < 0)
        return 0;
    if (m_matchCount == count)
        return 0;
    m_matchCount = count;
    count = basketCount(4);
    if (count < 0)
        return 0;
    if (m_positionCount == count)
        return 0;
    m_positionCount = count;
    return 1;
}

int SotInput::read()
{
    int isMatchRead;
    int isPositionRead;
    int isDemo;
    if (hasSotOption(8)) {
        isDemo = 1;
        SotPositionMessage *position = &m_position;
        isMatchRead = simulatePosition(&m_match, position);
        m_time = m_match.m_time;
        if (!isMatchRead && m_position.m_state == 4) {
            isPositionRead = 1;
        } else {
            isPositionRead = readBasket(4, position, sizeof(m_position));
            isPositionRead = (unsigned short)isPositionRead == sizeof(m_position);
        }
    } else {
        isDemo = 0;
        isMatchRead = (unsigned short)readBasket(3, &m_match, sizeof(m_match)) == sizeof(m_match);
        isPositionRead = readBasket(4, &m_position, sizeof(m_position));
        isPositionRead = (unsigned short)isPositionRead == sizeof(m_position);
    }
    if (int isRead = (isMatchRead != 0) & (isPositionRead != 0)) {
        m_isFailed = 0;
        return 0;
    }
    if (!m_isFailed) {
        if (isDemo)
            sotTrace(&sotWarning, s_demoFailed);
        else
            sotTrace(&sotWarning, s_failed);
        m_isFailed = 1;
    }
    return 1;
}
