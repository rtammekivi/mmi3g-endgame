/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0879d42c __asm__("d_09cf9388");
extern const char msg0879d42ca[] __asm__("s_095ffe8c");
extern const char msg0879d42cb[] __asm__("s_095ffeac");
extern const char msg0879d42cc[] __asm__("s_095ffec4");
extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");

struct Update0879d42c {
    char m_pad0[28];
    unsigned m_id;
};

struct SubA0879d42c {
    int m_0;
    char m_pad4[24 - 4];
    int ready() const { return m_0 == 2; }
};

struct SubB0879d42c {
    char m_pad0[32];
    int m_20;
    int ready() const { return m_20 == 2; }
};

struct State0879d42c {
    char m_pad0[100];
    SubA0879d42c m_a;
    SubB0879d42c m_b;
};

struct Ctrl0879d42c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual int setOn(int on);
    void update(const Update0879d42c &u) __asm__("FUN_0879d42c");
};

struct CtrlData0879d42c {
    char m_pad0[56];
    State0879d42c *m_state;
};

void Ctrl0879d42c::update(const Update0879d42c &u)
{
    CHBTrace trace(&trace0879d42c);
    if (u.m_id == 0xc0000001) {
        trace.info(msg0879d42ca);
        State0879d42c *s = ((CtrlData0879d42c *)this)->m_state;
        if (s->m_b.ready()) {
            int on = 0;
            if (s->m_a.ready()) {
                TraceEvent(0x30000020, 501, msg0879d42cb);
                trace.info(msg0879d42cc);
                on = 1;
            }
            setOn(on);
        }
    }
}
