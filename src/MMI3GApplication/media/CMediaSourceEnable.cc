/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
extern const CHBTraceInfo trace087d26a0 __asm__("d_09cfa57c");
extern const char on087d26a0[] __asm__("s_096280e0");
extern const char get087d26a0[] __asm__("s_09628104");
extern const char name087d26a0[] __asm__("s_09628150");
extern const char none087d26a0[] __asm__("s_09628154");
extern const char off087d26a0[] __asm__("s_0962818c");
void *lookup087d26a0(const CHBString &name) __asm__("FUN_08f5b488");
struct Q { int empty() __asm__("FUN_087d193e"); };
struct C {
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
    void f(const int &on) __asm__("FUN_087d26a0");
    char pad4[36];
    void *m_28;
    char pad2c[56 - 44];
    Q m_38;
    char pad3c[0xf8 - 57];
    int m_f8;
    char padfc[0x164 - 0xfc];
    int m_164;
};
void C::f(const int &on) {
    CHBTrace trace(&trace087d26a0);
    int value = on;
    if (value) {
        trace.info(on087d26a0);
        if (m_f8 == 0) {
            m_f8 = 1;
            v25();
            if (m_28 == 0) {
                trace.info(get087d26a0, m_164);
                m_28 = lookup087d26a0(CHBString(name087d26a0));
            }
            if (m_38.empty() == 0) {
                trace.info(none087d26a0);
                v24();
            }
        }
    } else {
        trace.info(off087d26a0);
        if (m_f8 != 0) {
            m_f8 = value;
            v25();
        }
    }
}
