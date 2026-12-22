/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN13CGdbRouteTileD1Ev=0x08cb7620 _ZN13CGdbRouteTileD0Ev=0x08cb763c _ZTV13CGdbRouteTile=0x09820f54 */
#include "CGdbRouteTile.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceReleaseUserLock __asm__("d_098215a4");
extern const char s_mUserLockCounter0[] __asm__("s_098210c0");
extern const char s_canNotRelease[] __asm__("s_098210d8");

CGdbRouteTile::~CGdbRouteTile()
{
    CGnTraceNull trace;
    {
        CGnTraceNull innerTrace;
    }
}

int CGdbRouteTile::addUserLock()
{
    CHeapLock lock(heapObjectMutex);
    int userLockCounter = ++m_userLockCounter;
    addReference();
    return userLockCounter;
}

int CGdbRouteTile::releaseUserLock()
{
    CGnTraceScope trace(&traceReleaseUserLock);
    if (!(m_userLockCounter > 0))
        GN_ASSERT(&traceReleaseUserLock, GnError, 286, s_mUserLockCounter0, (s_canNotRelease));
    CHeapLock lock(heapObjectMutex);
    if (m_userLockCounter > 0) {
        --m_userLockCounter;
        release();
    }
    return m_userLockCounter;
}
