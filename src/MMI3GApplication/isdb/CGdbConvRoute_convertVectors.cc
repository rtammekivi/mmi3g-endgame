/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN11CGdbLineRefC1Ev=0x08cadd54 _ZN13CGdbRefFinderC1ERK17TGdbRefFinderLinesP11CGdbLineRefiP4CGdbP16CGdbLineRefCache=0x08cb6540 */
#include "CGdbConvRoute.h"
#include "CGdb.h"
#include "CGdbRefFinder.h"
#include "CGnTrace.h"

struct TGdbConversionInfo {
    void resetReusedRoute() __asm__("FUN_08c901bc");

    int m_rawPos;
    int m_finalReferences;
    int m_finalVectors;
    int m_12[6];
    short m_level;
    int m_40[2];
    int m_bounds[4];
    int m_tileId;
    CGdbConvRoutePointer m_reusedRoute;
    int m_reusedRawStart;
    int m_reusedRawEnd;
    int m_reusedStart;
    int m_reusedEnd;
    int m_rawOffset;
};

int findTile(CGdb *const gdb, TGdbConversionInfo &conversion, int x, int y) __asm__("FUN_08cc141c");

extern const CGnTraceContext traceConvert __asm__("d_09825fe4");
extern const char s_rawRoute[] __asm__("s_0982536c");
extern const char s_rawRouteIsNull[] __asm__("s_09825378");
extern const char s_positionInvalid[] __asm__("s_09825394");
extern const char s_positionCondition[] __asm__("s_098253b0");
extern const char s_invalidCount[] __asm__("s_098253c4");
extern const char s_countCondition[] __asm__("s_098253e0");
extern const char s_endCondition[] __asm__("s_098253f4");
extern const char s_incompatibleRoute[] __asm__("s_09825434");
extern const char s_isCompatible[] __asm__("s_09825460");
extern const char s_invalidRest[] __asm__("s_09825494");
extern const char s_restCondition[] __asm__("s_098254bc");
extern const char s_invalidAccess[] __asm__("s_098254c8");
extern const char s_memoryCondition[] __asm__("s_098254e0");
extern const char s_reuse[] __asm__("s_09825520");
extern const char s_mismatchAtStart[] __asm__("s_0982558c");
extern const char s_startCondition[] __asm__("s_098255a8");
extern const char s_continuedCondition[] __asm__("s_098255e8");
extern const char s_mismatchAtEnd[] __asm__("s_09825648");
extern const char s_reusedEndCondition[] __asm__("s_09825660");
extern const char s_weird[] __asm__("s_098256a8");
extern const char s_tooMany[] __asm__("s_098256cc");
extern const char s_notTooMany[] __asm__("s_098256d8");
extern const char s_false[] __asm__("s_098256e4");
extern const char s_noStartTile[] __asm__("s_098256ec");
extern const char s_startTile[] __asm__("s_09825714");
extern const char s_noEndTile[] __asm__("s_0982572c");
extern const char s_endTile[] __asm__("s_09825754");
extern const char s_previousCondition[] __asm__("s_0982576c");
extern const char s_finalMismatch[] __asm__("s_09825784");
extern const char s_finalCondition[] __asm__("s_098257e0");
extern const char s_insufficientMemory[] __asm__("s_09825848");
extern const char s_freeCondition[] __asm__("s_09825864");

enum {
    NoTile = -1,
    TwidMask = ~1,
    UndirectedVersion = 32,
    ResultFailed = CGdbRefFinder::ResultNotLoaded | CGdbRefFinder::ResultTileMissing | CGdbRefFinder::ResultBagMissing |
                   CGdbRefFinder::ResultAmbiguous | CGdbRefFinder::ResultNotFound
};

static inline int isSet(const int &flag)
{
    return flag;
}

static inline int isSameTwid(const CGdbRawRoutePointer &rawRoute, const CGdbLineRef &first, const CGdbLineRef &second)
{
    if (rawRoute.isValid() && first.getRawRoutePos() + (unsigned short)first.getRawRouteCount() < rawRoute->m_data.getVectorAmount()) {
        int rawPos = second.getRawRoutePos();
        if (rawPos < rawRoute->m_data.getVectorAmount() - 1)
            return (rawRoute->m_data.getVector(rawPos - 1).m_twid & TwidMask) == (rawRoute->m_data.getVector(rawPos).m_twid & TwidMask);
    }
    return 0;
}

int CGdbConvRoute::convertVectors(const CGdbRawRoutePointer &rawRoute, int count, TGdbConversionInfo &conversion,
                                  int loadAndWait, CGdb *const gdb, CGdbMissingBlocks *missingBlocks)
{
    CGnTraceScope trace(&traceConvert);
    int start = conversion.m_rawPos;
    if (!rawRoute.isValid() || (start < 0 || count < 0) != 0 || start + count > rawRoute->m_data.getVectorAmount() - 1) {
        if (!rawRoute.isValid())
            GN_ASSERT(&traceConvert, GnError, 490, s_rawRoute, (s_rawRouteIsNull));
        if (!(start >= 0))
            GN_ASSERT(&traceConvert, GnError, 491, s_positionCondition, (s_positionInvalid));
        if (!(count >= 0))
            GN_ASSERT(&traceConvert, GnError, 492, s_countCondition, (s_invalidCount));
        if (!(start + count <= rawRoute->m_data.getVectorAmount() - 1))
            GN_ASSERT(&traceConvert, GnError, 493, s_endCondition, (s_invalidCount));
        return -1;
    }
    if (m_36 == 0) {
        m_36 = rawRoute->m_data.getId();
    } else {
        if (!isForRawRoute(rawRoute->m_data.getId()))
            GN_ASSERT(&traceConvert, GnError, 503, s_isCompatible, (s_incompatibleRoute));
    }
    int missing = 0;
    int oldNumberOfLineRefs = m_numberOfLineRefs;
    int oldRawPos = conversion.m_rawPos;
    for (int vector = 0; ((vector < count) & (missing == 0)) != 0; vector++) {
        int rest = m_vectorSize - m_numberOfLineRefs;
        if (!(rest >= 0))
            GN_ASSERT(&traceConvert, GnError, 513, s_restCondition, (s_invalidRest));
        CGdbLineRef *firstFree = m_references + m_numberOfLineRefs;
        if (!firstFree)
            break;
        if (!((char *)(firstFree + rest) <= (char *)this + getSize()))
            GN_ASSERT(&traceConvert, GnError, 518, s_memoryCondition, (s_invalidAccess));
        int amount = 0;
        if (conversion.m_reusedRoute.isValid() && conversion.m_reusedRawStart == start + vector &&
            conversion.m_reusedRawEnd > conversion.m_reusedRawStart && conversion.m_reusedEnd > conversion.m_reusedStart) {
            const TGdbRawRouteVector &first = rawRoute->m_data.getVector(conversion.m_reusedRawStart);
            const TGdbRawRouteVector &last = rawRoute->m_data.getVector(conversion.m_reusedRawEnd);
            amount = conversion.m_reusedEnd - conversion.m_reusedStart;
            GN_TRACE(&traceConvert, GnInfo, (s_reuse, conversion.m_level, amount, conversion.m_reusedRawStart, conversion.m_reusedRawEnd,
                                             first.m_x, first.m_y, last.m_x, last.m_y));
            if (amount <= rest) {
                int position = conversion.m_reusedStart;
                for (int i = 0; i < amount; i++) {
                    firstFree[i] = *((const CGdbConvRoute *)conversion.m_reusedRoute.m_object)->getUnsorted(position++);
                    firstFree[i].m_rawRoutePos += conversion.m_rawOffset;
                }
                if (!(firstFree[0].getRawRoutePos() == conversion.m_reusedRawStart))
                    GN_ASSERT(&traceConvert, GnError, 544, s_startCondition, (s_mismatchAtStart));
                if (!(m_numberOfLineRefs == 0 || firstFree[0].getRawRoutePos() == firstFree[-1].getNextRawRoutePos()))
                    GN_ASSERT(&traceConvert, GnError, 545, s_continuedCondition, (s_mismatchAtStart));
                if (!(firstFree[amount - 1].getNextRawRoutePos() == conversion.m_reusedRawEnd))
                    GN_ASSERT(&traceConvert, GnError, 546, s_reusedEndCondition, (s_mismatchAtEnd));
                m_numberOfLineRefs += amount;
                conversion.m_finalReferences = m_numberOfLineRefs;
                conversion.m_rawPos = conversion.m_reusedRawEnd;
                conversion.m_finalVectors = conversion.m_rawPos;
                conversion.resetReusedRoute();
            } else {
                missing += amount - rest;
                m_numberOfLineRefs = m_vectorSize;
            }
        } else {
            const CGdbRawRoute *route = rawRoute.operator->();
            int rawPos = start + vector;
            const TGdbRawRouteVector &from = route->m_data.getVector(rawPos);
            const TGdbRawRouteVector &to = route->m_data.getVector(rawPos + 1);
            TGdbRefFinderLine line;
            line.m_twid = from.m_twid & TwidMask;
            line.m_isOdd = from.m_twid & 1;
            if (line.m_isOdd > 0) {
                line.m_x1 = from.m_x;
                line.m_y1 = from.m_y;
                line.m_x2 = to.m_x;
                line.m_y2 = to.m_y;
            } else {
                line.m_x1 = to.m_x;
                line.m_y1 = to.m_y;
                line.m_x2 = from.m_x;
                line.m_y2 = from.m_y;
            }
            int result = 0;
            int isMetaRoute = 0;
            bool isMissing = 0;
            int isUnresolvable = 0;
            if (line.m_x1 == line.m_x2 && line.m_y1 == line.m_y2) {
                amount = 0;
            } else {
                int options = CGdbRefFinder::OptionWaitForData | CGdbRefFinder::OptionMetaRoute;
                if (loadAndWait)
                    options |= CGdbRefFinder::OptionUseCache;
                CGdbRefFinder finder(line, conversion.m_level, firstFree, rest, gdb, 0);
                result = finder.findByTwid(options, amount, missingBlocks);
                if (result & ResultFailed)
                    return -1;
                if (!(result & CGdbRefFinder::ResultMissing)) {
                    if (result & CGdbRefFinder::ResultTooMany) {
                        if (!(amount > rest))
                            GN_ASSERT(&traceConvert, GnError, 621, s_tooMany, (s_weird));
                    } else {
                        if (!(amount <= rest))
                            GN_ASSERT(&traceConvert, GnError, 625, s_notTooMany, (s_weird));
                    }
                    if (amount < 0) {
                        GN_ASSERT(&traceConvert, GnError, 631, s_false, (s_weird));
                        return -1;
                    }
                    if (amount == 0 && conversion.m_level == 0 && !isSet(loadAndWait) && (result & CGdbRefFinder::ResultLimitReached))
                        isMetaRoute = 1;
                } else {
                    isMissing = 1;
                    isUnresolvable = 1;
                }
            }
            if (amount == 0 || isMissing || isSet(isMetaRoute)) {
                int firstTile = findTile(gdb, conversion, line.m_x1, line.m_y1);
                int lastTile = findTile(gdb, conversion, line.m_x2, line.m_y2);
                if (!(firstTile != NoTile))
                    GN_ASSERT(&traceConvert, GnError, 653, s_startTile, (s_noStartTile, line.m_x1, line.m_y1));
                if (!(lastTile != NoTile))
                    GN_ASSERT(&traceConvert, GnError, 654, s_endTile, (s_noEndTile, line.m_x2, line.m_y2));
                firstFree[0].clear();
                firstFree[0].setRawRouteReference(rawPos, firstTile, isMetaRoute);
                if (isUnresolvable)
                    firstFree[0].setUnresolvable();
                amount = 1;
                if (firstTile != lastTile) {
                    if (rest > 1) {
                        firstFree[1].clear();
                        firstFree[1].setRawRouteReference(rawPos, lastTile, isMetaRoute);
                        if (isUnresolvable)
                            firstFree[1].setUnresolvable();
                    }
                    amount = 2;
                }
            } else if (amount <= rest) {
                for (int i = 0; i < amount; i++)
                    firstFree[i].setRawRouteRange(rawPos, 1);
                if (!line.m_isOdd) {
                    int i;
                    for (i = 0; i < amount; i++)
                        firstFree[i].reverse();
                    for (i = 0; i < amount / 2; i++) {
                        CGdbLineRef reference;
                        reference = firstFree[i];
                        firstFree[i] = firstFree[amount - i - 1];
                        firstFree[amount - i - 1] = reference;
                    }
                }
            }
            if (amount <= rest) {
                if (amount > 0 && m_numberOfLineRefs > 0) {
                    CGdbLineRef &previous = m_references[m_numberOfLineRefs - 1];
                    if (!(&previous == firstFree - 1))
                        GN_ASSERT(&traceConvert, GnError, 706, s_previousCondition, (s_invalidAccess));
                    if (!isSameTwid(rawRoute, previous, firstFree[0]) && previous.merge(firstFree[0])) {
                        for (int i = 1; i < amount; i++)
                            firstFree[i - 1] = firstFree[i];
                        amount--;
                    } else {
                        conversion.m_finalReferences = m_numberOfLineRefs;
                        conversion.m_finalVectors = conversion.m_rawPos;
                        if (!(conversion.m_finalVectors == m_references[m_numberOfLineRefs - 1].getNextRawRoutePos()))
                            GN_ASSERT(&traceConvert, GnError, 738, s_finalCondition, (s_finalMismatch));
                    }
                }
                for (int i = 0; i < amount; i++) {
                    firstFree[i].m_flags |= CGdbLineRef::FlagUnknownCount;
                    if (gdb->m_904 <= UndirectedVersion)
                        firstFree[i].clearDirection();
                }
                m_numberOfLineRefs += amount;
                conversion.m_rawPos++;
                if (!((char *)(m_references + m_numberOfLineRefs) <= (char *)this + getSize()))
                    GN_ASSERT(&traceConvert, GnError, 757, s_freeCondition, (s_insufficientMemory));
            } else {
                missing += amount - rest;
                m_numberOfLineRefs = m_vectorSize;
            }
        }
    }
    if (missing != 0) {
        m_numberOfLineRefs = oldNumberOfLineRefs;
        conversion.m_rawPos = oldRawPos;
    }
    return missing;
}

static inline int isInside(const TGdbConversionInfo &conversion, int x, int y)
{
    return x >= conversion.m_bounds[0] && x < conversion.m_bounds[2] && y >= conversion.m_bounds[1]
        && y < conversion.m_bounds[3];
}

int findTile(CGdb *const gdb, TGdbConversionInfo &conversion, int x, int y)
{
    if (!isInside(conversion, x, y) || conversion.m_tileId == -1)
        return conversion.m_tileId = gdb->getTileIdAtPosition(conversion.m_level, x, y, 1, conversion.m_bounds);
    return conversion.m_tileId;
}
