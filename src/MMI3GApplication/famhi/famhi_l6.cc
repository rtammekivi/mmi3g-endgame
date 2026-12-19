/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
void g0933ee0c(char *, int) __asm__("FUN_093468b8");
void f0933ee0c(char *self, int a0) __asm__("FUN_0933ee0c");
void f0933ee0c(char *self, int a0)
{
    MutexGuard g(self + 772);
    return g0933ee0c(self + 12, a0);
}

void g0933f0a4(char *, int) __asm__("FUN_09346400");
void f0933f0a4(char *self, int a0) __asm__("FUN_0933f0a4");
void f0933f0a4(char *self, int a0)
{
    MutexGuard g(self + 772);
    return g0933f0a4(self + 12, a0);
}
