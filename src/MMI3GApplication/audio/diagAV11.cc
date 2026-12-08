/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace086060a0 __asm__("d_09ce3074");
extern const char dbg086060a0[] __asm__("s_095a3740");
extern const char err086060a0[] __asm__("s_095a378c");
void lock086060a0(char *) __asm__("FUN_0807a1cc");
void done086060a0(char *) __asm__("FUN_08605e08");
void f086060a0(char *self, char **req, const int &msg) __asm__("FUN_086060a0");
void f086060a0(char *self, char **req, const int &msg)
{
    CHBTrace trace(&trace086060a0);
    if (msg == 2) {
        if (trace.isEnabled(64))
            trace.debug(dbg086060a0, *(int *)(*req + 12));
        char *m = self + 332;
        lock086060a0(m);
        char *p = *req;
        (*(int (**)(char *, char *, int))(*(char **)(m + 4) + 20))(m + 4, p + 17, *(int *)(p + 12));
        done086060a0(m);
    } else {
        trace.error(err086060a0, (int)msg);
    }
}

extern const CHBTraceInfo trace08606154 __asm__("d_09ce3080");
extern const char dbg08606154[] __asm__("s_095a37c8");
extern const char err08606154[] __asm__("s_095a380c");
void lock08606154(char *) __asm__("FUN_0807a1cc");
void done08606154(char *) __asm__("FUN_08605e08");
void f08606154(char *self, char **req, const int &msg) __asm__("FUN_08606154");
void f08606154(char *self, char **req, const int &msg)
{
    CHBTrace trace(&trace08606154);
    if (msg == 2) {
        if (trace.isEnabled(64))
            trace.debug(dbg08606154, *(int *)(*req + 12));
        char *m = self + 308;
        lock08606154(m);
        char *p = *req;
        (*(int (**)(char *, char *, int))(*(char **)(m + 4) + 20))(m + 4, p + 17, *(int *)(p + 12));
        done08606154(m);
    } else {
        trace.error(err08606154, (int)msg);
    }
}
