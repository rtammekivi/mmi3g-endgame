/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN18CLitPoiTilePointerC1Ev=0x08cdeea8 _ZN18CLitPoiTilePointerC1ER22CHeapObjectBasePointer=0x08cdeeb0 _ZN11CLitPoiTileC1ER22CISLitDatabaseIteratorjRK13CLitPoiTileDb=0x08cdeee4 */
#include "CLitPoiTile.h"
#include "CISLitDatabaseIterator.h"
#include "CLitPoiTileDb.h"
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

CLitPoiTilePointer createLitPoiTile(CISLitDatabaseIterator &parser, CHeapManagement *management, const CLitPoiTileDb &database)
{
    CGnTraceScope trace(&traceCreate);
    CLitPoiTilePointer tile;
    if (parser.getRecordType() != CISLitIterator::RecordPoiTile) {
        GN_ASSERT(&traceCreate, GnError, 31, s_parserGetRecordTypeISLitPOITile, (s_text));
        return tile;
    }
    unsigned poiAmount = parser.m_poiAmount;
    CLitPoiTile *object = new (management, poiAmount * sizeof(CLitPoiTileEntry)) CLitPoiTile(parser, poiAmount, database);
    if (object)
        tile.set(object);
    return tile;
}

void CLitPoiTile::getDescription(char *description)
{
    CGnTraceScope trace(&traceObject_description);
    if (description)
        sprintf(description, s_litPoiTilePoi, m_header.m_poiAmount);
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
