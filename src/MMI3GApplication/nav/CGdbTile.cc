/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGHeapLockC1EP11CGHeapMutex=0x080b8bb8 _ZN10CGHeapLockD1Ev=0x080b8b88 _ZN12CGHeapObject7object5EPS_=0x080b7390 */
#include "../hb/CGHydraServer.h"
#include "CGdbTile.h"
#include "gdbCheck.h"

extern const CGTraceInfo idInfo __asm__("d_0981d834");
extern const char validCondition[] __asm__("s_0981d3c4");
extern const char idText[] __asm__("s_0981d3cc");

int CGdbTile::get_id() const
{
    GDB_CHECK(this, &idInfo, 86, validCondition, (idText));
    if (this)
        return m_id;
    return -1;
}

int CGdbTile::kind() const
{
    if (reinterpret_cast<const char *>(this)[15] == 10)
        return 2;
    if (m_isReplaced)
        return 1;
    return 0;
}

int CGdbTile::addUserLock()
{
    CGHeapLock lock(&gdbHeapMutex);
    int userLocks = ++m_userLocks;
    setLoaded();
    return userLocks;
}

void CGdbTile::setNext(CGdbTile *next)
{
    if (next) {
        if (m_next.object())
            m_next.object()->moveTo(next->m_next);
    } else {
        m_next.release();
    }
    CGHeapObject::object5(next);
}
