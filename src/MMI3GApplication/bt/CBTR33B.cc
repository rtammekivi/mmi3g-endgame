/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN5SListC1Ev=0x080642b0 _ZN5SListD1Ev=0x0804d4b0 _ZN4PLstC1Ev=0x08073e7c _ZN4PLstD1Ev=0x0804d504 _ZN4SBufC1Ev=0x08832c80 _ZN4SBufD1Ev=0x088341fc */
#include "CHBTrace.h"
#include "CHBString.h"

struct SList {
    SList();
    ~SList();
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int d[4];
};

struct PLst {
    PLst();
    ~PLst();
    void append(const int &v) __asm__("FUN_0806bec8");
    int d[4];
};

struct SBuf {
    SBuf();
    ~SBuf();
    void add(const int &v) __asm__("FUN_08834ee8");
    int d[4];
};

int name08825314(int o) __asm__("FUN_08825314");

extern const CHBTraceInfo trace8834f10 __asm__("d_09cfd154");
extern const char m8834f10[] __asm__("s_09661da0");
extern const char lit8834f10[] __asm__("s_09661458");

void send08834f10(char *self, int *a, int *c) __asm__("FUN_08834f10");
void send08834f10(char *self, int *a, int *c)
{
    register char *sf __asm__("r12") = self;
    __asm__("" : "+r"(sf));
    CHBTrace t(&trace8834f10);
    if (t.isEnabled(64))
        t.debug(m8834f10, name08825314(*(int *)(sf + 64 + 12)));
    SList sl;
    PLst pl;
    SBuf sb;
    int x = 4;
    sb.add(x);
    {
        CHBString s(lit8834f10);
        sl.append(s);
    }
    int y = 1;
    pl.append(y);
    if (*c == 2 && *a == 1) {
        char *sub = sf + 64;
        __asm__("" : "+r"(sub));
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *pr = *(char **)(h + k);
        if (pr) {
            register char *vt __asm__("r0") = *(char **)pr;
            k += 4;
            ((int (*)(char *, int, int, PLst *))*(int *)(vt + k))(pr, 0, 0, &pl);
        }
    }
    __asm__("" : : "r"(sf));
}
