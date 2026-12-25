/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

static inline int isSet(const void *pointer) { return pointer != 0; }
static inline int isUnset(CISLitLocation location) { return location.m_block < 0; }
static inline int isZero(int value) { return value == 0; }
static inline int isPresent(int value) { return value >= 0; }

static inline int isTouching(const CISLitArea &area, const TLitRectangle &rect)
{
    return area.m_upper.m_x >= rect.m_lower.m_x && area.m_upper.m_y >= rect.m_lower.m_y && area.m_lower.m_x < rect.m_upper.m_x &&
        area.m_lower.m_y < rect.m_upper.m_y;
}

static inline void copyArea(TLitRectangle &rect, const CISLitArea &area)
{
    rect.m_lower.m_x = area.m_lower.m_x;
    rect.m_lower.m_y = area.m_lower.m_y;
    rect.m_upper.m_x = area.m_upper.m_x;
    rect.m_upper.m_y = area.m_upper.m_y;
}

int collectLitPoiTiles(const TLitRectangle &rect, CISLitDatabaseIterator &iterator, const CISLitLocation &first, const CISLitLocation &last,
                       unsigned &startAt, unsigned short maxTiles, int *outBlocks, TLitRectangle *outRects, short *outIndices,
                       short *outAmounts)
{
    CGnTraceNull nullTrace;
    int amount = 0;
    while (iterator.m_recordType == 34) {
        CISLitLocation start = iterator.getTileStart();
        CISLitLocation end = iterator.getTileEnd();
        int startAmount = -1;
        int endAmount = -1;
        if (isSet(outIndices) & isSet(outAmounts)) {
            if (isUnset(iterator.getTileParent()) != 1) {
                start = iterator.getTileParent();
                startAmount = (short)iterator.m_poiAmount;
            }
            if (isUnset(iterator.getTileChild()) != 1) {
                end = iterator.getTileChild();
                endAmount = (short)iterator.m_tileX;
            }
        }
        CISLitArea area = iterator.m_poiArea;
        const CISLitArea &startArea = iterator.m_tileArea;
        int isStartTouching = isTouching(startArea, rect);
        int isEndTouching = isTouching(area, rect);
        if (isStartTouching) {
            if (isEndTouching) {
                if ((isZero(start.m_index) | isPresent(startAmount)) && start.m_block >= first.m_block && start.m_block <= last.m_block) {
                    if (startAt) {
                        startAt--;
                    } else if (maxTiles) {
                        maxTiles--;
                        if (outBlocks)
                            *outBlocks++ = start.m_block;
                        if (outIndices)
                            *outIndices++ = start.m_index;
                        if (outAmounts)
                            *outAmounts++ = startAmount;
                        if (outRects) {
                            copyArea(*outRects, startArea);
                            outRects++;
                        }
                        amount++;
                    }
                } else {
                    if (!iterator.position(&start, 0, 0) || iterator.m_recordType != 34)
                        return 0;
                    int count = collectLitPoiTiles(rect, iterator, first, last, startAt, maxTiles, outBlocks, outRects, outIndices, outAmounts);
                    if (outBlocks)
                        outBlocks += count;
                    if (outRects)
                        outRects += count;
                    if (outIndices)
                        outIndices += count;
                    if (outAmounts)
                        outAmounts += count;
                    maxTiles -= count;
                    amount += count;
                }
            } else {
                end = start;
                area = startArea;
                endAmount = startAmount;
            }
        } else if (!isEndTouching) {
            break;
        }
        if ((isZero(end.m_index) | isPresent(endAmount)) && end.m_block >= first.m_block && start.m_block <= last.m_block) {
            if (startAt) {
                startAt--;
            } else if (maxTiles) {
                if (outBlocks)
                    *outBlocks = end.m_block;
                if (outIndices)
                    *outIndices = end.m_index;
                if (outAmounts)
                    *outAmounts = endAmount;
                if (outRects)
                    copyArea(*outRects, area);
                amount++;
            }
            break;
        }
        if (!iterator.position(&end, 0, 0))
            return 0;
    }
    return amount;
}
