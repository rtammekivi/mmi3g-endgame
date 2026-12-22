/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "CRGRouteList.h"
#include "rgTrace.h"
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SDriveTime {
    char m_0[14];
};

struct SDriveStamp {
    int m_distance;
    SDriveTime m_time;
};

struct SDrivingInfo {
    int m_0[7];
    int m_restDistance;
    int m_32;
    int m_sinceStamp;
};

extern int optimizerPhase __asm__("d_09cafd3c");
extern int currentDistance __asm__("d_09cafe54");
extern int currentOffset __asm__("d_09cafe58");
extern int currentElement __asm__("d_09cafe60");
extern short currentHeading __asm__("d_09cafd24");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern int savedDistance __asm__("d_09cb8884");
extern int freeDistance __asm__("d_09cb887c");
extern int guidancePhase __asm__("d_09cb8888");
extern int restDistance __asm__("d_09cb7bcc");
extern short routeHeading __asm__("d_09cb8de2");
extern SDrivingInfo drivingInfo __asm__("d_09cb8ddc");

extern const char s_noInfo[] __asm__("s_09461d98");
extern const char s_getFailed[] __asm__("s_09461de0");
extern const char s_late[] __asm__("s_09461e00");
extern const char s_setFailed[] __asm__("s_09461e24");

int databaseState() __asm__("FUN_082b6604");
int optimizerState() __asm__("FUN_0829d5f4");
CRGRouteList *routeList() __asm__("FUN_0829908c");
void readTwid(CRGRouteList *list, int index, int *twid, signed char *direction) __asm__("FUN_08298a90");
void movePoint(SNavPoint *point, int distance, short heading) __asm__("FUN_0827c5d4");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
short normalHeading(int heading) __asm__("FUN_082c2ff8");
void readTime(SDriveTime *time) __asm__("FUN_082acffc");
int isTimeValid(const SDriveTime *time) __asm__("FUN_08e84320");
int kdv_get_timestamp(int kind, SDriveStamp *stamp) __asm__("FUN_08ed61fc");
int kdv_set_timestamp(int kind, const SDriveStamp *stamp) __asm__("FUN_08ed6188");
int drivenDistance() __asm__("FUN_0829d4bc");
void updateDrivingInfo() __asm__("FUN_082ad6e4");

static inline int areBoth(int first, int second)
{
    return first & second;
}

void updateDrivingInfo()
{
    SDriveTime now;
    SDriveStamp stamp;
    routeHeading = -1;
    if (optimizerPhase != 3 && databaseState() <= 3 && optimizerState() > 5 && currentDistance > 0) {
        signed char direction;
        SSegmentPosition position;
        SNavPoint ahead;
        short heading;
        int offset = currentOffset;
        int index = currentElement;
        int isRead = 1;
        if (offset > 199) {
            heading = routeList()->direction(index);
        } else {
            if (offset < 0)
                offset = 0;
            for (;;) {
                if (offset > 199) {
                    offset -= 200;
                    break;
                }
                index++;
                if (routeList()->isEnd(index)) {
                    index--;
                    offset = 0;
                    break;
                }
                offset += routeList()->length(index);
            }
            int twid;
            readTwid(routeList(), index, &twid, &direction);
            if (readPosition(twid, direction, &position)) {
                rgTrace(&traceError, s_noInfo, twid, direction);
                isRead = 0;
            } else {
                int distance;
                ahead = position.m_part.m_end;
                movePoint(&ahead, -offset, position.m_part.m_heading);
                CNavPoint point(ahead);
                measure(&point, &currentPoint, &distance, &heading);
            }
        }
        if (isRead)
            routeHeading = normalHeading(turnAngle(heading, currentHeading));
    }
    if (optimizerPhase != 3 && databaseState() <= 3 && optimizerState() > 5 && currentDistance > 0) {
        if (guidancePhase == 3)
            restDistance += savedDistance;
        else
            restDistance += freeDistance;
    }
    if (restDistance >= 0 && guidancePhase <= 4)
        drivingInfo.m_restDistance = restDistance < 100 ? 100 : restDistance;
    readTime(&now);
    int isNowValid = isTimeValid(&now);
    if (kdv_get_timestamp(0, &stamp) < 0)
        rgTrace(&traceSpeech, s_getFailed);
    int isStampValid = isTimeValid(&stamp.m_time);
    if (areBoth(isNowValid != 0, !isStampValid)) {
        memcpy(&stamp.m_time, &now, sizeof(now));
        rgTrace(&traceState, s_late);
        if (kdv_set_timestamp(0, &stamp) < 0)
            rgTrace(&traceSpeech, s_setFailed);
    }
    drivingInfo.m_32 = 0;
    drivingInfo.m_sinceStamp = drivenDistance() - stamp.m_distance;
}
