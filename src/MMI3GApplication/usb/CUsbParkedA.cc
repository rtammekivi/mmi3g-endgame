/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tr_09d08c58 __asm__("d_09d08c58");
extern const char str_0971d0dc[] __asm__("s_0971d0dc");
extern const CHBTraceInfo tr_09d08c70 __asm__("d_09d08c70");
extern const char str_0971d518[] __asm__("s_0971d518");

extern "C" int F08555b8c(int *) __asm__("FUN_08555b8c");
extern "C" int *F0804acc0() __asm__("FUN_0804acc0");
extern "C" const char *F080491bc(int) __asm__("FUN_080491bc");

extern "C" int FUN_089c6304(void *, int *t) {
    int ret = 0;
    CHBTrace trace(&tr_09d08c58);
    int r = F08555b8c(t);
    int *ep = F0804acc0();
    int err = *ep;
    if (err != 0 || r != *t) {
        ret = -1;
        const char *s = F080491bc(err);
        trace.error(str_0971d0dc, *ep, s);
    }
    return ret;
}

struct S77Msg;

struct C77Obj {
    char pad[0xa4];
    void *m_a4;
    void onMsg(const S77Msg &msg) __asm__("FUN_089c77f0");
};

struct S77MsgBody {
    int m_0;
    unsigned short m_4;
    unsigned short m_6;
    int m_8;
    int m_c;
};

struct S77Msg {
    char pad[20];
    S77MsgBody b;
    inline const S77MsgBody *body() const { return &b; }
};

extern "C" void F089c7694(C77Obj *) __asm__("FUN_089c7694");
extern "C" int F08c6f78c(void *) __asm__("FUN_08c6f78c");
extern "C" int F08c6f774(void *) __asm__("FUN_08c6f774");

void C77Obj::onMsg(const S77Msg &msg) {
    CHBTrace trace(&tr_09d08c70);
    int id = msg.b.m_0;
    switch (id) {
    case 11:
        F089c7694(this);
        F08c6f78c(m_a4);
        break;
    case 12:
        F08c6f774(m_a4);
        break;
    default:
        {
            unsigned short b = msg.body()->m_6;
            int c = msg.body()->m_8;
            int d = msg.body()->m_c;
            trace.warning(str_0971d518, id, b, c, d);
        }
        break;
    }
}
