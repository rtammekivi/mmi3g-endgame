/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898ec24 __asm__("d_09d06f3c");
extern const char msg00898ec24[] __asm__("s_096fffb4");
extern const char msg10898ec24[] __asm__("s_096ffff4");
extern const char msg20898ec24[] __asm__("s_09700034");
extern const char msg30898ec24[] __asm__("s_09700078");
extern const char msg40898ec24[] __asm__("s_097000bc");
extern const char msg50898ec24[] __asm__("s_09700108");
extern const char msg60898ec24[] __asm__("s_09700154");
extern const char msg70898ec24[] __asm__("s_0970019c");
extern const char msg80898ec24[] __asm__("s_097001e8");
extern const char msg90898ec24[] __asm__("s_09700234");
extern const char msg100898ec24[] __asm__("s_09700278");
extern const char msg110898ec24[] __asm__("s_097002c0");
extern const char msg120898ec24[] __asm__("s_09700310");
extern const char msgD0898ec24[] __asm__("s_0970035c");

struct Sub42E {
    char m_0[0x5d0];
    void *m_5d0;
};

void send42E(void *o, int *v) __asm__("FUN_0921c418");

void f0898ec24(char *self, const int *sel, const unsigned *q) __asm__("FUN_0898ec24");
void f0898ec24(char *self, const int *sel, const unsigned *q)
{
    CHBTrace trace(&trace0898ec24);
    int c1;
    if (*q <= 1) {
        void *o = (*(Sub42E **)(self + 44))->m_5d0;
        c1 = 13;
        send42E(o, &c1);
        return;
    }
    {
        int code;
        switch (*sel) {
        case 1:
            code = 0;
            trace.info(msg00898ec24);
            break;
        case 2:
            code = 1;
            trace.info(msg10898ec24);
            break;
        case 3:
            code = 2;
            trace.info(msg20898ec24);
            break;
        case 4:
            code = 3;
            trace.info(msg30898ec24);
            break;
        case 5:
            code = 4;
            trace.info(msg40898ec24);
            break;
        case 6:
            code = 5;
            trace.info(msg50898ec24);
            break;
        case 7:
            code = 6;
            trace.info(msg60898ec24);
            break;
        case 8:
            code = 7;
            trace.info(msg70898ec24);
            break;
        case 9:
            code = 8;
            trace.info(msg80898ec24);
            break;
        case 10:
            code = 9;
            trace.info(msg90898ec24);
            break;
        case 11:
            code = 10;
            trace.info(msg100898ec24);
            break;
        case 12:
            code = 11;
            trace.info(msg110898ec24);
            break;
        case 13:
            code = 12;
            trace.info(msg120898ec24);
            break;
        default:
            code = 13;
            trace.info(msgD0898ec24);
            break;
        }
        send42E((*(Sub42E **)(self + 44))->m_5d0, &code);
    }
}
