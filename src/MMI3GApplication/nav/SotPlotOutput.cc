/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12SotRouteTextC1Ev=0x082083f4 _ZN17SotWayPointMarkerC1Ei=0x08f35b32 */
#include "SotNavigation.h"

enum {
    DirectionMask = 1,
    SegmentMask = ~0x8001
};

struct SotRouteText {
    SotRouteText();

    int m_0[8];
};

struct SotRouteStatus {
    enum { Basket = 7, Active = 2 };

    int m_0;
    int m_state;
    int m_8[16];
    SotRouteText m_text;
    int m_isGuiding;
    int m_108[51];
};

struct SotSegmentEnds {
    SNavPoint m_first;
    int m_12;
    SNavPoint m_last;
    int m_28[7];
    int m_length;
    int m_60[2];
};

struct SotRouteReader {
    void open() __asm__("FUN_08ecdb84");
    int isInvalid() __asm__("FUN_08ecce40");
    int current() __asm__("FUN_08ecd214");
    int next() __asm__("FUN_08ecd2a8");

    int m_data[222];
};

struct SotNavSettings {
    int m_0[58];
    int m_maxAngle;
    int m_lookAhead;
};

extern const SotNavSettings navSettings __asm__("d_0987496c");

int readBasket(int basket, void *data, unsigned int size) __asm__("FUN_08e82bdc");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int readSegmentEnds(int segment, int isReverse, SotSegmentEnds *ends) __asm__("FUN_082731d4");
void interpolatePoint(const SNavPoint *from, const SNavPoint *to, int whole, int part, SNavPoint *result)
    __asm__("FUN_0827c844");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");

int SotPlotOutput::predict(const SMapMatches *matches, const SotDrivePosition *const drive, SNavPosition *position)
{
    SotRouteReader route;
    SotRouteStatus status;
    SotSegmentEnds ends;
    int twid = 0;
    int result = 0;
    int isOnRoute = 0;
    clearPoint(&position->m_matched);
    position->m_matchedSegment = 0;
    unsigned short size = readBasket(SotRouteStatus::Basket, &status, sizeof(status));
    if (size != sizeof(status)) {
        if (m_isEnabled)
            SotWayPointMarker(1).markPosition(position, 6);
        return 0;
    }
    if (matches->m_72 != 0 || matches->m_78 == 'R' || matches->m_count == 0) {
        if (m_isEnabled)
            SotWayPointMarker(1).markPosition(position, 4);
    } else if (status.m_state == SotRouteStatus::Active && status.m_isGuiding) {
        route.open();
        if (!route.isInvalid()) {
            int length = 0;
            int i;
            twid = route.current();
            for (i = 0; i < matches->m_count; i++) {
                if (matches->m_matches[i].m_segment == (twid & SegmentMask)
                    && matches->m_matches[i].m_direction == (twid & DirectionMask)) {
                    length = matches->m_matches[i].m_length;
                    break;
                }
            }
            if (i >= matches->m_count) {
                int isFound = 0;
                for (int step = 0; !isFound && step < navSettings.m_lookAhead; step++) {
                    twid = route.next();
                    for (i = 0; i < matches->m_count; i++) {
                        if (matches->m_matches[i].m_segment == (twid & SegmentMask)
                            && matches->m_matches[i].m_direction == (twid & DirectionMask)) {
                            length = matches->m_matches[i].m_length;
                            isFound = 1;
                            break;
                        }
                    }
                }
            }
            if (i < matches->m_count) {
                if (headingDifference(matches->m_matches[i].m_heading, drive->m_heading) > navSettings.m_maxAngle)
                    i = matches->m_count;
            }
            if (i < matches->m_count) {
                if (!readSegmentEnds(twid & SegmentMask, twid & DirectionMask, &ends)) {
                    interpolatePoint(&ends.m_first, &ends.m_last, ends.m_length, length, &position->m_matched);
                    position->m_matchedSegment = twid;
                    result = 1;
                    isOnRoute = 1;
                    if (m_isEnabled) {
                        SotWayPointMarker marker(1);
                        marker.markPosition(position, 1);
                        marker.markPosition((const SNavPosition *)&position->m_matched, 0);
                        marker.markMatch(position, (const SNavPosition *)&position->m_matched, 0);
                    }
                }
            }
        }
    }
    if (!isOnRoute) {
        if (isMatched(matches)) {
            result = matchedPoint(matches, 0, &position->m_matched, &position->m_matchedSegment);
            if (m_isEnabled) {
                SotWayPointMarker marker(1);
                marker.markPosition(position, 1);
                marker.markPosition((const SNavPosition *)&position->m_matched, 2);
                marker.markMatch(position, (const SNavPosition *)&position->m_matched, 2);
            }
        } else {
            result = 0;
        }
        if (!result) {
            if (m_isEnabled)
                SotWayPointMarker(1).markPosition(position, 3);
        }
    }
    SotTimer *timer = (SotTimer *)this;
    if (timer->isElapsed(1000))
        timer->restart();
    return result;
}
