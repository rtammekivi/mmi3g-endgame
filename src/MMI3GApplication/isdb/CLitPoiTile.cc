/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 sprintf=0x0804bf58 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN18CLitPoiTilePointerC1Ev=0x08cdeea8 _ZN18CLitPoiTilePointerC1ER22CHeapObjectBasePointer=0x08cdeeb0 _ZN11CLitPoiTileC1ER14CISLitIteratorji=0x08cdeee4 */
#include "CLitPoiTile.h"
#include "CISLitIterator.h"
#include "CGnTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceCreate __asm__("d_098285e4");
extern const CGnTraceContext traceObject_description __asm__("d_098285f0");
extern const CGnTraceContext traceReleaseUserLock __asm__("d_098285fc");
extern const char s_parserGetRecordTypeISLitPOITile[] __asm__("s_09828514");
extern const char s_text[] __asm__("s_0982853c");
extern const char s_litPoiTilePoi[] __asm__("s_09828560");
extern const char s_mUserLockCounter0[] __asm__("s_098285a0");
extern const char s_userLockCounter0[] __asm__("s_098285b8");

CLitPoiTilePointer::CLitPoiTilePointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer)
{
}

CLitPoiTilePointer createLitPoiTile(CISLitIterator &parser, CHeapManagement *management, int tileIndex)
{
    CGnTraceScope trace(&traceCreate);
    CLitPoiTilePointer tile;
    if (parser.getRecordType() != CISLitIterator::RecordPoiTile) {
        GN_ASSERT(&traceCreate, GnError, 31, s_parserGetRecordTypeISLitPOITile, (s_text));
        return tile;
    }
    unsigned poiAmount = parser.m_poiAmount;
    CLitPoiTile *object = new (management, poiAmount * sizeof(CLitPoiTileEntry)) CLitPoiTile(parser, poiAmount, tileIndex);
    if (object)
        tile.set(object);
    return tile;
}

void CLitPoiTile::getDescription(char *description)
{
    CGnTraceScope trace(&traceObject_description);
    if (description)
        sprintf(description, s_litPoiTilePoi, m_poiAmount);
}

int CLitPoiTile::addUserLock()
{
    CHeapLock lock(heapObjectMutex);
    int counter = ++m_userLockCounter;
    addReference();
    return counter;
}

int CLitPoiTile::releaseUserLock()
{
    GN_LIGHT_ASSERT(m_userLockCounter > 0, &traceReleaseUserLock, GnError, 165, s_mUserLockCounter0, (s_userLockCounter0, m_userLockCounter));
    CHeapLock lock(heapObjectMutex);
    if (m_userLockCounter > 0) {
        m_userLockCounter--;
        release();
    }
    return m_userLockCounter;
}
