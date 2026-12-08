/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#pragma interface
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo t0877eadc __asm__("d_09cf8534");
extern const char ma0877eadc[] __asm__("s_095edc64");
extern const char mb0877eadc[] __asm__("s_095edc8c");
extern const char mc0877eadc[] __asm__("s_095edcd4");

class Sub0877eadc {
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
    virtual void v37();
    virtual void v38(int value);
};

int convert0877eadc(void *o, int v) __asm__("FUN_0879d4c8");

int CPMMEPlayerPresCtrl::syncMode(int mode)
{
    CHBTrace trace(&t0877eadc);
    Sub0877eadc *sub = (Sub0877eadc *)((char *)this + 0x260);
    int v = convert0877eadc(sub, mode);
    m_5c0.setMode(v);
    m_seeking = 0;
    if (v != m_8e4) {
        if (v == 1) {
            if (m_5c0.flag() == 1 && *(int *)((char *)this + 0x2e80)) {
                trace.info(ma0877eadc);
                m_8e4 = v;
                initSubControllers();
                sub->v38(1);
                m_7e0.set(1);
                active().setActive(1);
            } else
                trace.info(mb0877eadc);
        } else {
            trace.info(mc0877eadc);
            m_8e4 = 0;
            sub->v38(0);
            m_7e0.set(0);
            active().setActive(0);
        }
    }
    return v;
}
