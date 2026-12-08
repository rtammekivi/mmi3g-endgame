/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceListReset __asm__("d_09cf8950");
extern const char msgListResetA[] __asm__("s_095f329c");
extern const char msgListResetB[] __asm__("s_095f330c");
extern const char msgListResetC[] __asm__("s_095f3380");
extern const CHBTraceInfo traceListRequest __asm__("d_09cf8908");

class CPIPodListResetHub {
public:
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
    virtual void notify(unsigned id);
};

struct CPIPodListResetSrc {
    char m_pad0[4];
    int m_4;
};

struct CPIPodListReset {
    void reset() __asm__("FUN_08787f10");
    void request(int value) __asm__("FUN_087887d8");
    int ready() __asm__("FUN_0878834c");
    void apply(int value) __asm__("FUN_08787ea4");

    char m_pad0[32];
    CPIPodListResetHub *m_hub;
    char m_pad36[4];
    CPIPodListResetSrc *m_src;
    char m_pad44[4];
    int m_48;
    int m_52;
    char m_pad56[0xc4 - 56];
    int m_c4;
    char m_pad_c8[0xf0 - 0xc8];
    int m_f0;
};

void CPIPodListReset::reset()
{
    CHBTrace trace(&traceListReset);
    if (!m_c4) {
        m_c4 = 1;
        switch (m_52) {
        case 1:
            trace.info(msgListResetA);
            m_52 = 2;
            m_hub->notify(0x80000000);
            break;
        case 3:
            trace.info(msgListResetB);
            m_52 = 2;
            break;
        default:
            trace.info(msgListResetC, m_52, m_48);
        }
    }
}

void CPIPodListReset::request(int value)
{
    CHBTrace trace(&traceListRequest);
    if (!m_src->m_4) {
        m_f0 = value;
        if (ready() && m_48 == 2) {
            m_hub->notify(0xc0000005);
            apply(value);
        }
    }
}
