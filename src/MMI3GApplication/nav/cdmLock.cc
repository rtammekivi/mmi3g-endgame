/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "cdmLock.h"
#include "cdmTrace.h"

int muxInitialize(SCdmLock *lock) __asm__("FUN_08e88ff4");
int muxLock(SCdmLock *lock, int timeout) __asm__("FUN_08e890c4");
int muxUnlock(SCdmLock *lock) __asm__("FUN_08e8916c");

extern const char cdmGetLockLckIsText[] __asm__("s_0987dce4");
extern const char canTGetLockResText[] __asm__("s_0987dd04");
extern const char emptyText[] __asm__("s_0987dd00");
extern const char canTInitLockResText[] __asm__("s_0987dd24");
extern const char cdmReleaseLockLckIsText[] __asm__("s_0987dd44");
extern const char releaseLockCalledWithoutLockText[] __asm__("s_0987dd64");

int lockCdm(SCdmLock *lock, const char *user)
{
    if (!lock) {
        CDM_TRACE(cdmFatal, cdmGetLockLckIsText);
        return -1;
    }
    int result = muxInitialize(lock);
    if (result == 0) {
        result = muxLock(lock, -1);
        if (result != 0) {
            CDM_TRACE(cdmError, canTGetLockResText, result, user ? user : emptyText);
        }
    } else {
        CDM_TRACE(cdmError, canTInitLockResText, result, user ? user : emptyText);
    }
    return result;
}


void unlockCdm(SCdmLock *lock, const char *user)
{
    if (!lock) {
        CDM_TRACE(cdmFatal, cdmReleaseLockLckIsText);
        return;
    }
    int result = muxUnlock(lock);
    if (result != 0)
        CDM_TRACE(cdmError, releaseLockCalledWithoutLockText, result, user ? user : emptyText);
}
