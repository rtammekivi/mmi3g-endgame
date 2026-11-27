/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");

int a2dp_lock(void *mutex) __asm__("FUN_082038e0");
int a2dp_unlock(void *mutex) __asm__("FUN_0820390c");

int a2dp_lock(void *mutex)
{
    int ret = 0;

    if (mutex != 0) {
        if (StarRec_PAL_MutexWait(mutex) == 0)
            ret = 1;
    }
    return ret;
}

int a2dp_unlock(void *mutex)
{
    int ret = 0;

    if (mutex != 0) {
        if (StarRec_PAL_MutexSignal(mutex) == 0)
            ret = 1;
    }
    return ret;
}
