/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fm_lock {
    int d[2];
    fm_lock(void *m);
    ~fm_lock();
};
__asm__(".set _ZN7fm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7fm_lockD1Ev, FUN_08165740");

void sem_post(void *s) __asm__("FUN_08165d60");

struct FmRefCount {
    void *vptr;
    void *sem;
    char mutex[8];
    int refs;
    int Release()
    {
        fm_lock l(mutex);
        if (--refs == 0 && sem)
            sem_post(sem);
        return refs;
    }
};

struct FmRefBuf {
    char pad[44];
    FmRefCount rc;
    int Release();
};

int FmRefBuf::Release()
{
    return rc.Release();
}
__asm__(".global FUN_0817f300\n.set FUN_0817f300, _ZN8FmRefBuf7ReleaseEv");
