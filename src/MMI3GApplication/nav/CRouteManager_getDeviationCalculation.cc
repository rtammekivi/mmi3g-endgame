/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CRouteSegmentC1Ev=0x08213d3c _ZN15CDeviationFlagsC1Ev=0x081fdba0 strtol=0x0804a400 */
#include "CRouteManager.h"
#include "SDeviationRequest.h"

extern "C" long strtol(const char *text, char **end, int base);

extern const char textMark[] __asm__("s_09419238");
extern const char textUnblockAll[] __asm__("s_09419268");
extern const char textBlockAhead[] __asm__("s_094192a4");
extern const char textBlockWay[] __asm__("s_094192e4");
extern const char textSingleSegment[] __asm__("s_09419338");
extern const char textSegment[] __asm__("s_09419394");
extern const char textSegmentEnd[] __asm__("s_094193c0");
extern const char textFromTo[] __asm__("s_094193c4");
extern const char textFrom[] __asm__("s_09419420");
extern const char textTo[] __asm__("s_09419450");
extern const char textNoUnblocking[] __asm__("s_09419480");
extern const char textDistances[] __asm__("s_094194cc");
extern const char textSegmentId[] __asm__("s_0941951c");
extern const char textUnknownSegmentType[] __asm__("s_0941954c");

int CRouteManager::getDeviationCalculation(const SDeviationRequest &request)
{
    navMarkLog->mark(textMark);
    int isStarted = 1;
    CDeviationFlags flags;
    CRouteSegment from;
    CRouteSegment to;
    int distance = 0;
    int hasCleared = 0;
    int changed = 0;
    do {
        switch (request.m_type) {
        case DEVIATION_UNBLOCK_ALL:
            logMessage(routeLogInfo, textUnblockAll, request.m_type);
            if (m_routes.clear(5))
                continue;
            goto done;
        case DEVIATION_BLOCK_AHEAD:
            distance = request.m_ahead.m_distance;
            logMessage(routeLogInfo, textBlockAhead, request.m_type, distance);
            if (distance == 0) {
                if (m_routes.clear(6))
                    continue;
                goto done;
            }
            changed = m_routes.blockAhead(flags, 1, distance);
            break;
        case DEVIATION_BLOCK_WAY: {
            logMessage(routeLogInfo, textBlockWay, request.m_type, request.m_way.m_handle, request.m_way.m_flags);
            flags = request.m_way.m_flags;
            char *end;
            distance = strtol(request.m_way.m_handle, &end, 10);
            if (distance == 0) {
                if (m_routes.clear(6))
                    continue;
                goto done;
            }
            changed = m_routes.blockAhead(flags, 1, distance);
            break;
        }
        case DEVIATION_SEGMENT:
            logMessage(routeLogInfo, textSingleSegment, request.m_type, request.m_segment.m_isBlocked, request.m_segment.m_flags);
            from.assign(request.m_segment.m_from);
            from.print(routeLogInfo, textSegment, textSegmentEnd);
            flags = request.m_segment.m_flags;
            if (!request.m_segment.m_isBlocked) {
                if (m_routes.removeSegment(from))
                    continue;
                goto done;
            }
            if (flags.isSet(DEVIATION_CLEAR) && m_routes.clear(5))
                hasCleared = 1;
            changed = m_routes.blockSegment(flags, from);
            break;
        case DEVIATION_FROM_TO:
            logMessage(routeLogInfo, textFromTo, request.m_type, request.m_segment.m_isBlocked, request.m_segment.m_flags);
            from.assign(request.m_segment.m_from);
            to.assign(request.m_segment.m_to);
            from.print(routeLogInfo, textFrom, textSegmentEnd);
            to.print(routeLogInfo, textTo, textSegmentEnd);
            flags = request.m_segment.m_flags;
            if (!request.m_segment.m_isBlocked) {
                logMessage(routeLogError, textNoUnblocking);
                isStarted = 0;
                goto done;
            }
            if (flags.isSet(DEVIATION_CLEAR) && m_routes.clear(5))
                hasCleared = 1;
            changed = m_routes.blockFromTo(flags, from, to);
            break;
        case DEVIATION_DISTANCE:
            logMessage(routeLogInfo, textDistances, request.m_type, request.m_distance.m_flags);
            from.assign(request.m_distance.m_from);
            from.print(routeLogInfo, textSegmentId, textSegmentEnd);
            flags = request.m_distance.m_flags;
            if (flags.isSet(DEVIATION_CLEAR) && m_routes.clear(5))
                hasCleared = 1;
            changed = m_routes.blockDistance(flags, from, request.m_distance.m_start, request.m_distance.m_length);
            break;
        default:
            logMessage(routeLogError, textUnknownSegmentType, request.m_type);
            isStarted = 0;
            goto done;
        }
        if (!changed) {
            if (!hasCleared)
                goto done;
        }
    } while (0);
    if (flags.isSet(DEVIATION_PREVIEW)) {
        if (__builtin_expect(changed, 1) && !flags.isSet(DEVIATION_SILENT))
            calcDeviationPreview(from, changed, 3);
    } else if (m_engine.m_reporter->isIdle(0)) {
        if (!flags.isSet(DEVIATION_SILENT))
            m_engine.m_reporter->startDeviation(distance, -1);
    } else if (__builtin_expect(changed, 1) && !flags.isSet(DEVIATION_SILENT)) {
        calcDeviationInactiveRouteGuidance(from, changed, 4);
    }
done:
    return isStarted;
}
