/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SLogged {
    int f[32];
};

void logState(SLogged *self, int kind, const char *msg, int v) __asm__("FUN_0885777c");
extern const CHBTraceInfo trace1 __asm__("d_09cfde34");
extern const char msg1[] __asm__("s_0966c27c");
extern const CHBTraceInfo trace2 __asm__("d_09cfde10");
extern const char msg2[] __asm__("s_0966c328");
extern const CHBTraceInfo trace3 __asm__("d_09cfe05c");
extern const char msg3[] __asm__("s_0966d8b4");
extern const CHBTraceInfo trace4 __asm__("d_09cfe02c");
extern const char msg4[] __asm__("s_0966d994");

int resolve1(int) __asm__("FUN_091f38ea");
int set1(int, int) __asm__("FUN_0884f80c");
int set2(int, int) __asm__("FUN_08c5ae20");
void logged1(SLogged *self, const int &v) __asm__("FUN_088508e8");
int resolve2(int) __asm__("FUN_091f38ae");
int set3(int, int) __asm__("FUN_0884f54c");
int set4(int, int) __asm__("FUN_0884f58c");
int set5(int, int) __asm__("FUN_0884f50c");
void logged2(SLogged *self, const int &v) __asm__("FUN_08850b50");
int resolve3(int) __asm__("FUN_091e45ce");
int set6(int, int) __asm__("FUN_0885381c");
int set7(int, int, int) __asm__("FUN_08c5c738");
void logged3(SLogged *self, const int &v) __asm__("FUN_08853dd4");
int resolve4(int) __asm__("FUN_091e4452");
int set8(int, int) __asm__("FUN_088532f4");
int set9(int, int) __asm__("FUN_0885334c");
int set10(int, int) __asm__("FUN_08c65774");
void logged4(SLogged *self) __asm__("FUN_08853fa4");

void logged1(SLogged *self, const int &v)
{
    CHBTrace trace(&trace1);
    logState(self, 1, msg1, self->f[24]);
    if (self->f[9] == 1 && self->f[24] == 1) {
        set1(resolve1(self->f[15]), v);
        set2(resolve1(self->f[15]), 0);
    }
}

void logged2(SLogged *self, const int &v)
{
    CHBTrace trace(&trace2);
    logState(self, 1, msg2, self->f[21]);
    if (self->f[9] == 1 && self->f[21] == 1) {
        set3(resolve2(self->f[15]), 0);
        set4(resolve2(self->f[15]), 0);
        set5(resolve2(self->f[15]), v);
        set2(resolve2(self->f[15]), 0);
    }
}

void logged3(SLogged *self, const int &v)
{
    CHBTrace trace(&trace3);
    logState(self, 0, msg3, self->f[15]);
    if (self->f[9] == 1 && self->f[15] == 1) {
        set6(resolve3(self->f[11]), v != 0);
        set7(resolve3(self->f[11]), 0, 1);
    }
}

void logged4(SLogged *self)
{
    CHBTrace trace(&trace4);
    logState(self, 0, msg4, self->f[12]);
    if (self->f[9] == 1 && self->f[12] == 1) {
        set8(resolve4(self->f[11]), 0);
        set9(resolve4(self->f[11]), 0);
        set10(resolve4(self->f[11]), 2);
    }
}
