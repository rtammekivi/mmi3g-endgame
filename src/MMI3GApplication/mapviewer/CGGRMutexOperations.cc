/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 */
#include "CGSyncMutex.h"

class CGGRMutexOperations {
public:
    void lock(sync_t *mutex) const __asm__("FUN_093210c0");
    void unlock(sync_t *mutex) const __asm__("FUN_09321118");
};

void CGGRMutexOperations::lock(sync_t *mutex) const
{
    _mutex_lock(mutex);
}

void CGGRMutexOperations::unlock(sync_t *mutex) const
{
    _mutex_unlock(mutex);
}
