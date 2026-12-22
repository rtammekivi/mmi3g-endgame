/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/trail */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTVN4IsDb10CTrailTileE=0x0982bb9c _ZN4IsDb10CTrailTileC1Ej=0x08cf0c5c _ZN4IsDb17CTrailTilePointerC1Ev=0x08cf0c28 _ZN4IsDb12CTrailBoundsC1Ev=0x08ca1598 _ZN4IsDb10CTrailTile14getDescriptionEPc=0x08cf0dc8 memset=0x0804b7cc sprintf=0x0804bf58 */
#include "CTrailTile.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceCreate __asm__("d_0982bd00");
extern const CGnTraceContext traceAddUserLock __asm__("d_0982bd0c");
extern const CGnTraceContext traceReleaseUserLock __asm__("d_0982bd18");
extern const CGnTraceContext traceDescription __asm__("d_0982bd24");
extern const char s_counterPositive[] __asm__("s_0982bc74");
extern const char s_userLockCounter[] __asm__("s_0982bc8c");
extern const char s_description[] __asm__("s_0982bce8");

namespace IsDb {

CTrailTile::CTrailTile(UInt32 amount)
    : CHeapObject(Type, 0), m_userLockCounter(0), m_pointAmount(-1)
{
    UInt32 size = amount * sizeof(STrailPoint);
    m_capacity = amount;
    m_maximumAmount = amount;
    m_dataSize = size;
    memset(getPoints(), 0, size);
}

CTrailTilePointer CTrailTile::create(UInt32 amount, CHeapManagement &heap)
{
    CGnTraceScope trace(&traceCreate);
    CTrailTilePointer pointer;
    CTrailTile *tile = new (&heap, amount * sizeof(STrailPoint)) CTrailTile(amount);
    if (tile)
        pointer.assign(tile);
    return pointer;
}

void CTrailTile::addUserLock()
{
    CGnTraceScope trace(&traceAddUserLock);
    m_userLockCounter++;
    addReference();
}

void CTrailTile::releaseUserLock()
{
    CGnTraceScope trace(&traceReleaseUserLock);
    if (!(m_userLockCounter > 0))
        GN_ASSERT(&traceReleaseUserLock, GnError, 71, s_counterPositive, (s_userLockCounter, m_userLockCounter));
    if (m_userLockCounter > 0) {
        m_userLockCounter--;
        release();
    }
}

void CTrailTile::getDescription(char *description)
{
    CGnTraceScope trace(&traceDescription);
    if (description)
        sprintf(description, s_description, m_pointAmount);
}

}
