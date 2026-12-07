/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08605f48 __asm__("d_09ce3050");
extern const char dbg08605f48[] __asm__("s_095a360c");
extern const char err08605f48[] __asm__("s_095a3660");
void lock08605f48(char *) __asm__("FUN_0807a1cc");
void done08605f48(char *) __asm__("FUN_08605e08");
void f08605f48(char *self, char **req, const int &msg) __asm__("FUN_08605f48");
void f08605f48(char *self, char **req, const int &msg)
{
    CHBTrace trace(&trace08605f48);
    if (msg == 2) {
        if (trace.isEnabled(64))
            trace.debug(dbg08605f48, *req + 17, *(int *)(*req + 12));
        char *m = self + 620;
        lock08605f48(m);
        char *p = *req;
        (*(int (**)(char *, char *, int))(*(char **)(m + 4) + 20))(m + 4, p + 17, *(int *)(p + 12));
        done08605f48(m);
    } else {
        trace.error(err08605f48, (int)msg);
    }
}
