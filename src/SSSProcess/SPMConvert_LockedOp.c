/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SPMConvert_LockedOpData {
    int f0;
    void *obj;
    char pad8[16];
    void *mutex;
};

int StarRec_PAL_MutexWait(void *m);
int StarRec_PAL_MutexSignal(void *m);
int FUN_080d45d0();

int SPMConvert_LockedOp(struct SPMConvert_LockedOpData *d) __asm__("FUN_08077bb4");

int SPMConvert_LockedOp(struct SPMConvert_LockedOpData *d)
{
    int r = 0;

    if (d != 0 && d->mutex != 0 && StarRec_PAL_MutexWait(d->mutex) == 0) {
        r = FUN_080d45d0(d->obj, 28, 0, 1) == 0;
        if (StarRec_PAL_MutexSignal(d->mutex) != 0)
            r = 0;
    }
    return r;
}
