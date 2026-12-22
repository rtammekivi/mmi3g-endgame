/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRouteManager.h"

extern const char textNoList[] __asm__("s_094190e8");
extern const char textUnknownType[] __asm__("s_09419108");
extern const char textPreviewDatabase[] __asm__("s_09419120");
extern const char textPreviewScout[] __asm__("s_09419164");
extern const char textInactiveDatabase[] __asm__("s_094191a4");
extern const char textInactiveScout[] __asm__("s_094191ec");

int reportFailure(void *error, const char *text, unsigned short code) __asm__("FUN_08edb6a0");
CMostStringListPool *mostStringListPool() __asm__("FUN_082037a4");
SMostStringList *acquireList(CMostStringListPool *pool) __asm__("FUN_081fd994");
void releaseList(CMostStringListPool *pool, SMostStringList *list) __asm__("FUN_081fd9e4");

enum { DEVIATION_DISTANCES = 1 };

enum { MAX_DISTANCES = 19 };

int CRouteManager::fillDistances(CRouteList *list, unsigned max, unsigned skip, int mode, CNavRequester *client, void *error,
                                 unsigned short code)
{
    list->reset();
    unsigned skipped = 0;
    for (unsigned i = 1; i <= MAX_DISTANCES && list->count() <= max; ++i) {
        if (skip > skipped) {
            ++skipped;
        } else {
            unsigned distance = i * 10;
            if (i > 9)
                distance = i * 100 - 900;
            if (!list->append(0, distance))
                break;
        }
    }
    return 1;
}

int CRouteManager::getDeviationStrings(CNavRequester *client, const SNavOrderKey &order, unsigned max, unsigned skip, int type,
                                       int mode, void *error, unsigned short code)
{
    int isSent = 0;
    SMostStringList *list = acquireList(mostStringListPool());
    if (!list) {
        if (error)
            reportFailure(error, textNoList, code);
    } else {
        if (type == DEVIATION_DISTANCES) {
            if (fillDistances((CRouteList *)list, max, skip, mode, client, error, code)) {
                m_engine.m_reporter->sendStrings(client, order, list, type);
                isSent = 1;
            }
        } else if (error) {
            reportFailure(error, textUnknownType, code);
        }
        releaseList(mostStringListPool(), list);
    }
    return isSent;
}

void CRouteManager::calcDeviationPreview(const CRouteSegment &segment, int mode, int kind)
{
    if (m_preview.m_scoutJob.prepare(kind, 2, 4, segment.target() + 1, mode)) {
        if (m_preview.m_databaseJob.prepare(segment.target(), segment.alternative(), segment.index(), segment.index()))
            m_preview.start();
        else
            logMessage(routeLogWarning, textPreviewDatabase);
    } else {
        logMessage(routeLogWarning, textPreviewScout);
    }
}

void CRouteManager::calcDeviationInactiveRouteGuidance(const CRouteSegment &segment, int mode, int kind)
{
    if (m_deviation.m_scoutJob.prepare(kind, 2, 4, segment.target() + 1, mode)) {
        if (m_deviation.m_databaseJob.prepare(segment.target(), segment.alternative(), segment.index(), segment.index()))
            m_deviation.start();
        else
            logMessage(routeLogWarning, textInactiveDatabase);
    } else {
        logMessage(routeLogWarning, textInactiveScout);
    }
}
