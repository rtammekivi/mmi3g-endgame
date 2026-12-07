/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5SListC1Ev=0x080642b0 _ZN5SListD1Ev=0x0804d4b0 _ZN4PLstC1Ev=0x08073e7c _ZN4PLstD1Ev=0x0804d504 _ZN4SBufC1Ev=0x08832c80 _ZN4SBufD1Ev=0x088341fc */
#include "CHBTrace.h"

struct SList {
    SList();
    ~SList();
    int d[4];
};

struct PLst {
    PLst();
    ~PLst();
    int d[4];
};

struct SBuf {
    SBuf();
    ~SBuf();
    int d[4];
};

int name08825314(int o) __asm__("FUN_08825314");
int name08825140(const char *s, int a) __asm__("FUN_08825140");
void sleep08080784(int ms) __asm__("FUN_08080784");
int post088323b0(char *o, int *v) __asm__("FUN_088323b0");

extern const CHBTraceInfo trace8834230 __asm__("d_09cfd1b4");
extern const char mA[] __asm__("s_09661a1c");
extern const char mB[] __asm__("s_09661a48");
extern const char sA[] __asm__("s_09662854");

typedef int (*Fn)(char *, int, int, PLst *, SList *, SList *, SBuf *, int, int);

void reply08834230(char *self, int a) __asm__("FUN_08834230");
void reply08834230(char *self, int a)
{
    CHBTrace t(&trace8834230);
    char *sub = self + 64;
    int n = name08825314(*(int *)(sub + 12));
    t.info(mA, n, name08825140(sA, a));
    if (a != 0x205) {
        SList s1;
        PLst p;
        SList s2;
        SBuf b;
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        register char *h0 __asm__("r0") = h;
        char *pr = *(char **)(h0 + k);
        if (pr) {
            register int g __asm__("r1") = 0x588;
            register char *h1 __asm__("r0") = h;
            int gv = *(int *)(h1 + g);
            register char *vt __asm__("r0");
            ((Fn)*(int *)((vt = *(char **)pr) + 0x12c))(pr, 0, 0, &p, &s1, &s2, &b, 5, gv);
        }
        char *gt = *(char **)(sub + 12) + 0x57c;
        *(int *)(gt + 12) = 0;
        *(int *)(gt + 16) = -1;
    } else {
        sleep08080784(1000);
        t.info(mB, name08825314(*(int *)(sub + 12)));
        int x = 1;
        post088323b0(self + 48, &x);
    }
}
