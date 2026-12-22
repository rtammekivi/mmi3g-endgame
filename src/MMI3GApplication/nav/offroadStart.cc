/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "segmentPosition.h"

struct SRouteWay;

extern int guidancePhase __asm__("d_09cb8888");
extern SRouteWay routeWay __asm__("d_09cb00ac");
extern SNavPoint routeStart __asm__("d_09cb88dc");
extern int offroadOffset __asm__("d_09cb055c");
extern int offroadLength __asm__("d_09cb0560");
extern int offroadDistance __asm__("d_09cb0558");

int firstTwid(SRouteWay *way) __asm__("FUN_08ecd180");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int projectOnSegment(const SNavPoint *end, const SSegmentPosition *position, const SNavPoint *point, const SNavPoint *start, int *offset) __asm__("FUN_0827c870");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
void locateRouteStart() __asm__("FUN_0829e568");

void locateRouteStart()
{
    if (guidancePhase == 2 || guidancePhase == 3) {
        int twid = firstTwid(&routeWay);
        if (twid) {
            SNavPoint start;
            SSegmentPosition position;
            if (!readPosition(twid, &position)) {
                start = position.m_start;
                int length = position.m_part.m_length;
                if (length > 30 && !hasNoPoint(&routeStart)) {
                    int end = projectOnSegment(&position.m_part.m_end, &position, &routeStart, &start, &offroadOffset) + 10;
                    offroadLength = end;
                    if (end > length - 10)
                        offroadLength = length - 10;
                } else {
                    offroadLength = length - 1;
                }
                if (offroadLength > length)
                    offroadLength = length;
                if (offroadLength <= 9)
                    offroadLength = 10;
                if (offroadOffset < 0)
                    offroadOffset = 0;
                offroadDistance = 0;
                if (!hasNoPoint(&routeStart))
                    offroadDistance = pointDistance(&start, &routeStart);
            }
        }
    }
}
