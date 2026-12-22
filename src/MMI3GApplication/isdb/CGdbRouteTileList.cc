/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec memcpy=0x08049910 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN18CGdbRouteTileEntryC1Ev=0x08cb70d0 _ZN17CGdbRouteTileListC1EP22CHeapObjectBasePointer=0x08cb70ec _ZN17CGdbRouteTileListD1Ev=0x08cb7138 _ZN17CGdbRouteTileListD0Ev=0x08cb7180 _ZTV17CGdbRouteTileList=0x09820d48 */
#include "CGdbRouteTileList.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetTile __asm__("d_09820f48");
extern const CGnTraceContext traceInsertTile __asm__("d_09820f3c");
extern const char s_resultResultGetTileIdTileId[] __asm__("s_09820ef8");
extern const char s_invalidTileIdFound[] __asm__("s_09820f24");
extern const char s_tilePtr[] __asm__("s_09820e10");
extern const char s_errorAccessingTilePointerNullPointer[] __asm__("s_09820e1c");
extern const char s_cGdbRouteTileListNoPlaceFoundForTile[] __asm__("s_09820e54");

static inline int isEqual(unsigned a, unsigned b) { return a == b; }
static inline int isBelow(int a, int b) { return a < b; }

CGdbRouteTileList::CGdbRouteTileList(CHeapObjectBasePointer *selfReference) : CHeapObject(24, selfReference)
{
    m_usedAmount = MaximumTileAmount;
}

CGdbRouteTileList::~CGdbRouteTileList()
{
}

CGdbRouteTilePointer CGdbRouteTileList::getTile(unsigned tileId)
{
    CGnTraceScope trace(&traceGetTile);
    CGdbRouteTilePointer result;
    CHeapLock lock(heapMutex);
    for (int index = 0; index < MaximumTileAmount; index++) {
        if (m_tiles[index].m_tileId == tileId) {
            result = CGdbRouteTilePointer(m_tiles[index].m_tile);
            if (!(!result.isValid() || result->getTileId() == tileId))
                GN_ASSERT(&traceGetTile, GnError, 55, s_resultResultGetTileIdTileId, (s_invalidTileIdFound));
            break;
        }
    }
    return result;
}

void CGdbRouteTileList::insertTile(const CGdbRouteTilePointer &tilePtr)
{
    CGnTraceScope trace(&traceInsertTile);
    if (!tilePtr.isValid()) {
        GN_ASSERT(&traceInsertTile, GnError, 73, s_tilePtr, (s_errorAccessingTilePointerNullPointer));
        return;
    }
    unsigned tileId = tilePtr->getTileId();
    CHeapLock lock(heapMutex);
    CGnTraceNull debugTrace;
    int found = -1;
    int oldestTime = -1;
    int index;
    for (index = 0; index < MaximumTileAmount; index++) {
        const CGdbRouteTileEntry &entry = m_tiles[index];
        CHeapObject *tile = entry.m_tile.m_object;
        int isSameTile = entry.m_tileId == tileId;
        int isUnused = tile == 0;
        if (isSameTile | isUnused) {
            found = index;
            break;
        }
        if (tile->isFree()) {
            int time = tile->getTimestamp();
            int isFirst = found < 0;
            int isOlder = oldestTime > time;
            if (isFirst | isOlder) {
                oldestTime = time;
                found = index;
            }
        }
    }
    if (found >= 0) {
        m_tiles[found].m_tile.assign(tilePtr.m_object);
        m_tiles[found].m_tileId = tileId;
        if (m_usedAmount > found)
            m_usedAmount = found;
    } else {
        GN_TRACE(&traceInsertTile, GnStatus, (s_cGdbRouteTileListNoPlaceFoundForTile, tileId));
    }
}

int CGdbRouteTileList::removeTiles(int keepFree, int maximumAmount, unsigned *tileIds, TGdbRouteTileHeader *headers)
{
    CHeapLock lock(heapMutex);
    int amount = 0;
    m_usedAmount = MaximumTileAmount;
    for (int index = 0; index < MaximumTileAmount; index++) {
        CGdbRouteTile *tile = (CGdbRouteTile *)m_tiles[index].m_tile.m_object;
        if (tile) {
            if (!tile->isFree() || !keepFree) {
                if (amount < maximumAmount) {
                    if (tileIds)
                        tileIds[amount] = m_tiles[index].m_tileId;
                    if (headers)
                        headers[amount] = tile->m_header;
                }
                amount++;
            }
            tile->m_isObsolete = 1;
        }
        m_tiles[index].m_tile.reset();
    }
    return amount;
}
