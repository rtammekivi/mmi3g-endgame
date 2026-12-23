/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "cdmAccessLock.h"
#include "cdmTrace.h"

int muxInitialize(SCdmAccessLock *lock) __asm__("FUN_08e88ff4");
int muxLock(SCdmAccessLock *lock, int timeout) __asm__("FUN_08e890c4");
int muxUnlock(SCdmAccessLock *lock) __asm__("FUN_08e8916c");

extern const char canTGetLockResText[] __asm__("s_0987dea8");
extern const char emptyText[] __asm__("s_0987dea4");
extern const char canTInitLockResText[] __asm__("s_0987dec8");
extern const char releaseLockCalledWithoutLockText[] __asm__("s_0987dee8");

int acquireCdmAccessLock(SCdmAccessLock *lock, const char *user)
{
    int result = muxInitialize(lock);
    if (result == 0) {
        result = muxLock(lock, -1);
        if (result != 0) {
            CDM_TRACE(cdmError, canTGetLockResText, result, user ? user : emptyText);
            return result;
        }
    } else {
        CDM_TRACE(cdmError, canTInitLockResText, result, user ? user : emptyText);
    }
    return result;
}

void releaseCdmAccessLock(SCdmAccessLock *lock, const char *user)
{
    int result = muxUnlock(lock);
    if (result != 0)
        CDM_TRACE(cdmError, releaseLockCalledWithoutLockText, result, user ? user : emptyText);
}
