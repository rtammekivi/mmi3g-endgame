/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
void g0933edbc(char *, int, int) __asm__("FUN_09344ec8");
void f0933edbc(char *self, int a0, int a1) __asm__("FUN_0933edbc");
void f0933edbc(char *self, int a0, int a1)
{
    MutexGuard g(self + 772);
    return g0933edbc(self + 12, a0, a1);
}
