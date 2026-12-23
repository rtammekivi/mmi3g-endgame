/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "rgTrace.h"
#include "SotPositionQueue.h"

struct SGraIZReply {
    int m_x;
    int m_y;
    short m_heading;
    char m_order;
    char m_data[10013];
};

struct SGraSegment {
    SNavPoint m_start;
    int m_12;
    SNavPoint m_end;
    int m_28[7];
    int m_length;
    int m_60;
    short m_heading;
};

struct SGraMatches {
    int m_0[3];
    short m_count;
    int m_16[7];
    int m_x;
    int m_y;
    int m_52[5];
    short m_offroad;
    char m_74[4];
    char m_state;
    char m_79[9];
    SMapMatch m_matches[11];
};

struct SGraGuidance {
    int m_0;
    int m_state;
    int m_8[24];
    int m_isActive;
    int m_108[51];
};

class CWayPointer {
public:
    void open() __asm__("FUN_08ecdb84");
    int isInvalid() __asm__("FUN_08ecce40");
    int current() __asm__("FUN_08ecd214");
    int next() __asm__("FUN_08ecd2a8");
    int distance() __asm__("FUN_08ecd380");

private:
    int m_data[222];
};

extern STraceChannel graError __asm__("d_09d66a08");
extern STraceChannel graWarning __asm__("d_09d669f8");
extern STraceChannel graInfo __asm__("d_09d669e8");
extern STraceChannel graDebug __asm__("d_09d669d8");
extern const char s_heading[] __asm__("s_0992427c");
extern const char s_segmentFailed[] __asm__("s_09924288");
extern const char s_demo[] __asm__("s_099242b4");
extern const char s_match[] __asm__("s_099242e4");
extern const char s_way[] __asm__("s_09924320");
extern const char s_other[] __asm__("s_0992434c");
extern unsigned int systemState __asm__("d_09d11b3c");
extern char isPrepared __asm__("d_09d6915c");
extern int positionState[] __asm__("d_09d693f8");
extern int demoCount __asm__("d_09d694e8");
extern SGraMatches lastMatches __asm__("d_09d691cc");
extern SotDrivePosition lastPosition __asm__("d_09d69170");
extern SGraGuidance lastGuidance __asm__("d_09d693b0");
extern int matchLevel __asm__("d_09a5c2b0");

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" unsigned int atomic_set_value(unsigned int *value, unsigned int bits) __asm__("FUN_0804b36c");
int readSegment(unsigned int way, int direction, SGraSegment *segment) __asm__("FUN_082731d4");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
void pointOnSegment(const SNavPoint *start, const SNavPoint *end, int length, int offset, SNavPoint *point) __asm__("FUN_0827c844");
void prepareState(int *state) __asm__("FUN_082083f4");
int simulatePosition(SGraMatches *matches, SotDrivePosition *position) __asm__("FUN_0829a528");
int readBasket(int basket, void *data, unsigned int size) __asm__("FUN_08e82bdc");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int mapHeading(short heading) __asm__("FUN_08f31bfc");
void positionOnWay(SGraIZReply *reply, int twid, int distance) __asm__("FUN_08f31b34");
void readPosition(SGraIZReply *reply, int *twid, int *distance) __asm__("FUN_08f31c18");

static inline int isCloserHeading(short heading, short first, short other)
{
    return headingDifference(heading, first) > 20 && headingDifference(heading, other) < 20;
}

static inline short hasState(unsigned int state)
{
    return (atomic_set_value(&systemState, 0) & state) != 0;
}

static inline void readCurrentPosition(SGraIZReply *reply, int *twid, int *distance)
{
    CWayPointer way;
    int hasWay;
    int wayTwid = 0;
    int wayDistance = 0;
    const SGraMatches *matches = 0;
    if ((unsigned short)readBasket(3, &lastMatches, sizeof(lastMatches)) == sizeof(lastMatches))
        matches = &lastMatches;
    const SotDrivePosition *position = 0;
    if ((unsigned short)readBasket(4, &lastPosition, sizeof(lastPosition)) == sizeof(lastPosition))
        position = &lastPosition;
    const SGraGuidance *guidance = 0;
    hasWay = 0;
    if (matchLevel > 0) {
        way.open();
        hasWay = !way.isInvalid();
        if (hasWay) {
            wayTwid = way.current();
            wayDistance = way.distance();
            if ((unsigned short)readBasket(7, &lastGuidance, sizeof(lastGuidance)) == sizeof(lastGuidance))
                guidance = &lastGuidance;
        }
    }
    if (((hasWay != 0) & (matches != 0)) != 0 && !matches->m_offroad && matches->m_state != 'R'
        && ((matches->m_count > 0) & (guidance != 0)) != 0 && guidance->m_state == 2 && guidance->m_isActive) {
        int steps = 0;
        int best = matches->m_count;
        int next = wayTwid;
        while (((next != 0) & (steps < 10)) != 0) {
            for (int i = 0; i < best; i++) {
                if (((matches->m_matches[i].m_kind == 1) | (matches->m_matches[i].m_kind == 3)) == 0)
                    break;
                if ((next & 0xffff7ffe) == matches->m_matches[i].m_segment && (next & 1) == matches->m_matches[i].m_direction) {
                    if (i > 0 && matchLevel > 1) {
                        short first = matches->m_matches[0].m_heading;
                        short candidate = matches->m_matches[i].m_heading;
                        short heading = position->m_heading;
                        if (headingDifference(heading, first) > 20 && headingDifference(heading, candidate) < 20) {
                            best = i;
                            break;
                        }
                    } else {
                        best = i;
                        break;
                    }
                }
            }
            if (!best)
                break;
            next = way.next();
            steps++;
        }
        if (best >= 0 && best < matches->m_count) {
            *twid = matches->m_matches[best].m_segment | (matches->m_matches[best].m_direction == 1);
            *distance = matches->m_matches[best].m_length;
            positionOnWay(reply, *twid, *distance);
            if (matchLevel > 2)
                reply->m_heading = mapHeading(position->m_heading);
            rgTrace(&graDebug, s_match, reply->m_x, reply->m_y, (unsigned short)reply->m_heading, *twid, *distance, best);
            return;
        }
    }
    reply->m_x = 0;
    reply->m_y = 0;
    reply->m_heading = -1;
    *twid = 0;
    *distance = 0;
    if (position && position->m_state > 2) {
        reply->m_x = position->m_point.m_x;
        reply->m_y = position->m_point.m_y;
        reply->m_heading = mapHeading(position->m_heading);
        if (position->m_state > 3) {
            *twid = position->m_16[0];
            if (*twid)
                *distance = position->m_16[2];
        }
    } else if (matches) {
        reply->m_x = matches->m_x;
        reply->m_y = matches->m_y;
        reply->m_heading = mapHeading(position->m_heading);
        *twid = matches->m_matches[0].m_segment | (matches->m_matches[0].m_direction == 1);
        *distance = matches->m_matches[0].m_length;
    }
    if (!reply->m_x && ((!reply->m_y) & (hasWay != 0)) != 0) {
        positionOnWay(reply, wayTwid, wayDistance);
        *twid = wayTwid;
        *distance = wayDistance;
        if (matchLevel > 2)
            reply->m_heading = mapHeading(position->m_heading);
        rgTrace(&graDebug, s_way, reply->m_x, reply->m_y, (unsigned short)reply->m_heading, *twid, *distance);
    } else {
        rgTrace(&graDebug, s_other, reply->m_x, reply->m_y, (unsigned short)reply->m_heading, *twid, *distance);
    }
}

static inline void prepareOnce(char &isDone)
{
    if (!isDone) {
        prepareState(positionState);
        isDone = 1;
    }
}

void readPosition(SGraIZReply *reply, int *twid, int *distance)
{
    prepareOnce(isPrepared);
    memset(reply, 0, sizeof(*reply));
    reply->m_order = 11;
    *twid = 0;
    *distance = 0;
    if (hasState(8)) {
        CWayPointer way;
        reply->m_heading = -1;
        reply->m_x = 0;
        reply->m_y = 0;
        way.open();
        if (!way.isInvalid()) {
            *twid = way.current();
            *distance = way.distance();
            positionOnWay(reply, *twid, *distance);
        } else {
            SGraMatches matches;
            SotDrivePosition position;
            if (!simulatePosition(&matches, &position)) {
                reply->m_x = matches.m_x;
                reply->m_y = matches.m_y;
                reply->m_heading = mapHeading(position.m_heading);
                *twid = position.m_16[0];
            }
        }
        demoCount++;
        rgTrace(demoCount % 200 == 0 ? &graInfo : &graDebug, s_demo, reply->m_x, reply->m_y,
            (unsigned short)reply->m_heading, *twid, *distance);
    } else {
        readCurrentPosition(reply, twid, distance);
    }
}

void positionOnWay(SGraIZReply *reply, int twid, int distance)
{
    SGraSegment segment;
    unsigned int way = twid & 0xffff7ffe;
    int error = readSegment(way, twid & 1, &segment);
    if (!error) {
        SNavPoint point;
        clearPoint(&point);
        pointOnSegment(&segment.m_start, &segment.m_end, segment.m_length, distance, &point);
        reply->m_heading = segment.m_heading;
        reply->m_x = point.m_x;
        reply->m_y = point.m_y;
        if (reply->m_heading < 0) {
            rgTrace(&graWarning, s_heading, (unsigned short)reply->m_heading);
            reply->m_heading = 0;
        }
        reply->m_heading -= 90;
        if (reply->m_heading < 0)
            reply->m_heading += 360;
    } else {
        rgTrace(&graError, s_segmentFailed, way, error);
    }
}
