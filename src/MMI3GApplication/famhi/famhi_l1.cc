/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
int g0933eb20(char *, int) __asm__("FUN_09342aec");
int f0933eb20(char *self, int a0) __asm__("FUN_0933eb20");
int f0933eb20(char *self, int a0)
{
    MutexGuard g(self + 772);
    return g0933eb20(self + 12, a0);
}

int g0933ed70(char *, int) __asm__("FUN_09346514");
int f0933ed70(char *self, int a0) __asm__("FUN_0933ed70");
int f0933ed70(char *self, int a0)
{
    MutexGuard g(self + 772);
    return g0933ed70(self + 12, a0);
}

int g0933f000(char *, int) __asm__("FUN_09342820");
int f0933f000(char *self, int a0) __asm__("FUN_0933f000");
int f0933f000(char *self, int a0)
{
    MutexGuard g(self + 772);
    return g0933f000(self + 12, a0);
}
