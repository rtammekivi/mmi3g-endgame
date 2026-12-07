/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087910e0 __asm__("d_09cf8c40");
extern const char msg087910e0a[] __asm__("s_095f7da8");
extern const char msg087910e0b[] __asm__("s_095f7dd0");

struct Source087910e0 {
    char m_pad0[0xf8];
    int m_mask;
    char m_padfc[0x120 - 0xfc];
    int m_state;
};

struct Model087910e0 {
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
    virtual void setMask(const int &mask);

    char m_pad4[0x1e4 - 4];
    int m_mask;
    char m_pad1e8[0x24c - 0x1e8];
    int m_state;
};

void modelInvalidate087910e0(Model087910e0 *m, unsigned id) __asm__("FUN_091832a8");
void maskChanged087910e0(int mask) __asm__("FUN_08790e2c");

struct Ctrl087910e0 {
    void updateMask() __asm__("FUN_087910e0");

    char m_pad0[8];
    Model087910e0 *m_model;
    char m_pad0c[4];
    Source087910e0 *m_source;
};

void Ctrl087910e0::updateMask()
{
    CHBTrace trace(&trace087910e0);
    Source087910e0 *src = m_source;
    int state = src->m_state;
    int mask = src->m_mask;
    if (state == 2) {
        int current = 0;
        if (m_model->m_state == 2)
            current = m_model->m_mask;
        if (current != mask) {
            trace.info(msg087910e0a, mask);
            maskChanged087910e0(mask);
            m_model->setMask(int(mask));
        }
    } else {
        trace.info(msg087910e0b);
        modelInvalidate087910e0(m_model, 0xc0000015);
    }
}
