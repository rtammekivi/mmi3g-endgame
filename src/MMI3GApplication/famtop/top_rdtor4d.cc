/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
void detach(char *self) __asm__("FUN_089eb7e8");
int lock(char *m, int t) __asm__("FUN_080804bc");
void unlock(char *m) __asm__("FUN_08080678");
void memberDtor(char *m) __asm__("FUN_08084844");
void baseDtor(char *self) __asm__("FUN_089ec67c");
void release(void *p) __asm__("FUN_0807e3c4");
extern char vt0922e1d4[] __asm__("d_099e94bc");
extern char vt20922e1d4[] __asm__("d_099e9508");
struct E0922e1d4 {
    void *p;
};
void f0922e1d4(char *self) __asm__("FUN_0922e1d4");
void f0922e1d4(char *self)
{
    *(char **)self = vt0922e1d4;
    { register int k __asm__("r0") = 0x8c; *(char **)(self + k) = vt20922e1d4; }
    detach(self);
    lock(self + 0x94, -1);
    if (*(E0922e1d4 **)(self + 124 + 20)) {
        for (unsigned i = 0; i < *(unsigned *)(self + 124 + 56); i++) {
            if ((*(E0922e1d4 **)(self + 124 + 20))[i].p)
                release((*(E0922e1d4 **)(self + 124 + 20))[i].p);
        }
        release(*(E0922e1d4 **)(self + 124 + 20));
        *(int *)(self + 124 + 56) = 0;
        *(int *)(self + 124 + 20) = 0;
    }
    unlock(self + 0x94);
    memberDtor(self + 0x94);
    baseDtor(self);
    operator delete(self);
}
