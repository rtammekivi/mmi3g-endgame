/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec memcpy=0x08049910 __udivsi3_i4=0x0804a33c _ZN18CLitPoiTilePointerC1Ev=0x08cdeea8 _ZN23CLitPoiTileSubDirectoryC1EP22CHeapObjectBasePointer=0x08cdf408 */
#include "CLitPoiTileDb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetTilesInRect __asm__("d_098283f8");
extern const char s_layerIndexMNumberOfLayers[] __asm__("s_09828014");
extern const char s_invalidLayer[] __asm__("s_09827e58");
extern const char s_poiTileExpected[] __asm__("s_09828034");
extern const char s_iterGetRecordTypeISLitPOITile[] __asm__("s_09828048");
extern const char s_didNotFindTile[] __asm__("s_09828070");
extern const char s_didNotFindLayer[] __asm__("s_0982809c");
extern const CGnTraceContext traceGetTile __asm__("d_0982841c");
extern const char s_subDir[] __asm__("s_09828348");
extern const char s_outOfMemory[] __asm__("s_09828338");
extern const char s_canNotAccessTile[] __asm__("s_09828350");

static inline unsigned getSubDirectorySize() { return CLitPoiTileSubDirectory::SizeOfLitTileSubDirectory; }
static inline int isBelow(unsigned first, unsigned second) { return first < second; }
static inline int isUsed(unsigned value) { return value != 0; }
static inline int isZero(unsigned value) { return value == 0; }
static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

int CLitPoiTileDb::getTilesInRect(unsigned layerIndex, const TLitRectangle &rect, CISLitDatabaseIterator &iterator, unsigned startAt,
                                  unsigned short maxTiles, int *outBlocks, TLitRectangle *outRects, short *outIndices,
                                  short *outAmounts) const
{
    CGnTraceScope trace(&traceGetTilesInRect);
    int amount = 0;
    if (mNumberOfLayers <= layerIndex)
        GN_ASSERT(&traceGetTilesInRect, GnError, 572, s_layerIndexMNumberOfLayers, (s_invalidLayer));
    if ((isBelow(layerIndex, mNumberOfLayers) & isUsed(maxTiles)) && mLayers) {
        if (iterator.position(&mLayers[(unsigned short)layerIndex].m_location, 0, 0) && iterator.m_recordType == 33) {
            CISLitLocation start = iterator.getTileStart();
            CISLitLocation first = iterator.getTileParent();
            CISLitLocation last = iterator.getTileChild();
            if (isUnset(first)) {
                first.m_block = start.m_block + 1;
                first.m_index = 0;
            }
            if (isUnset(last)) {
                last.m_block = first.m_block + 10000;
                last.m_index = 0;
            }
            if (!isUnset(start) && iterator.position(&start, 0, 0)) {
                if (iterator.m_recordType == 34) {
                    amount = collectLitPoiTiles(rect, iterator, first, last, startAt, maxTiles, outBlocks, outRects, outIndices, outAmounts);
                } else {
                    if (iterator.m_recordType != CISLitIterator::RecordPoiTile)
                        GN_ASSERT(&traceGetTilesInRect, GnError, 605, s_iterGetRecordTypeISLitPOITile, (s_poiTileExpected));
                    if (isZero(startAt) & isUsed(maxTiles)) {
                        if (outBlocks)
                            *outBlocks = start.m_block;
                        if (outIndices)
                            *outIndices = start.m_index;
                        if (outAmounts)
                            *outAmounts = -1;
                        if (outRects)
                            *outRects = mLayers[layerIndex].m_boundRect;
                        amount = 1;
                    }
                }
            } else {
                GN_TRACE(&traceGetTilesInRect, GnError, (s_didNotFindTile, layerIndex, start.getBlock(), start.getIndex()));
            }
        } else {
            GN_TRACE(&traceGetTilesInRect, GnError,
                     (s_didNotFindLayer, layerIndex, mLayers[layerIndex].m_location.m_block, (unsigned short)mLayers[layerIndex].m_location.m_index));
        }
    }
    return amount;
}

CLitPoiTilePointer CLitPoiTileDb::getTile(int blockIndex, CISLitDatabaseIterator &iterator, CHeapManagement &management)
{
    CGnTraceScope trace(&traceGetTile);
    CLitPoiTilePointer tile;
    unsigned tileNumber = blockIndex - m_firstTile;
    if (tileNumber >= m_tileAmount)
        return tile;
    unsigned directoryIndex = tileNumber / getSubDirectorySize();
    unsigned tileIndex = tileNumber - directoryIndex * getSubDirectorySize();
    if (directoryIndex >= m_subDirectoryAmount || !m_subDirectories)
        return tile;
    CLitPoiTileSubDirectoryPointer subDirectory(m_subDirectories[directoryIndex]);
    if (!subDirectory.isValid()) {
        m_subDirectories[directoryIndex].lock();
        subDirectory = CLitPoiTileSubDirectoryPointer(m_subDirectories[directoryIndex]);
        if (!subDirectory.isValid()) {
            m_subDirectories[directoryIndex].assign(new (&management, 0) CLitPoiTileSubDirectory(0));
            subDirectory = CLitPoiTileSubDirectoryPointer(m_subDirectories[directoryIndex]);
        }
        m_subDirectories[directoryIndex].unlock();
        if (!subDirectory.isValid())
            GN_ASSERT(&traceGetTile, GnError, 867, s_subDir, (s_outOfMemory));
    }
    if (subDirectory.isValid()) {
        unsigned short index = tileIndex;
        tile = subDirectory->getTile(index);
        if (!tile.isValid()) {
            if (iterator.seek(blockIndex, 0, 0, 0) && iterator.getRecordType() == CISLitIterator::RecordPoiTile) {
                tile = createLitPoiTile(iterator, &management, *this);
                if (tile.isValid())
                    subDirectory->setTile(index, tile);
            } else {
                GN_TRACE(&traceGetTile, GnError, (s_canNotAccessTile, blockIndex));
            }
        }
    }
    return tile;
}
