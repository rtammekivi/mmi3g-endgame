/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
void g0933eb6c(char *) __asm__("FUN_09342dc4");
void f0933eb6c(char *self) __asm__("FUN_0933eb6c");
void f0933eb6c(char *self)
{
    MutexGuard g(self + 772);
    return g0933eb6c(self + 12);
}

void g0933ebac(char *) __asm__("FUN_0934493c");
void f0933ebac(char *self) __asm__("FUN_0933ebac");
void f0933ebac(char *self)
{
    MutexGuard g(self + 772);
    return g0933ebac(self + 12);
}

void g0933ebec(char *) __asm__("FUN_09342d50");
void f0933ebec(char *self) __asm__("FUN_0933ebec");
void f0933ebec(char *self)
{
    MutexGuard g(self + 772);
    return g0933ebec(self + 12);
}

void g0933ec7c(char *) __asm__("FUN_09342e40");
void f0933ec7c(char *self) __asm__("FUN_0933ec7c");
void f0933ec7c(char *self)
{
    MutexGuard g(self + 772);
    return g0933ec7c(self + 12);
}

void g0933ee54(char *) __asm__("FUN_09343854");
void f0933ee54(char *self) __asm__("FUN_0933ee54");
void f0933ee54(char *self)
{
    MutexGuard g(self + 772);
    return g0933ee54(self + 12);
}
