/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t087a42b4 __asm__("d_09cf9578");
extern const char a087a42b4[] __asm__("s_09603214");
extern const char b087a42b4[] __asm__("s_09603220");
extern const char c087a42b4[] __asm__("s_0960323c");
extern const char d087a42b4[] __asm__("s_09603260");
extern const char e087a42b4[] __asm__("s_09603284");
extern const char f087a42b4[] __asm__("s_096032a4");
extern const char g087a42b4[] __asm__("s_096032d4");

struct View087a42b4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int count();
};

struct Request087a42b4 {
    long long m_id;
    char m_8[56];
    char m_64[4];
    View087a42b4 *m_count;
    View087a42b4 *m_select;
    int valid() __asm__("FUN_087d190e");
};

struct Requests087a42b4 {
    Request087a42b4 *find(View087a42b4 *v) __asm__("FUN_087d1abc");
};

struct Selects087a42b4 {
    char m_0[12];
    View087a42b4 *m_delUpdate;
    View087a42b4 *m_delCounts;
};

class CMediaDmsValuesChanged {
public:
    void valuesChanged(View087a42b4 *view) __asm__("FUN_087a42b4");
    void delUpdateChanged(View087a42b4 *view) __asm__("FUN_087a4130");
    void delCountsChanged(View087a42b4 *view) __asm__("FUN_087a1418");
    void countChanged(View087a42b4 *view, Request087a42b4 *r) __asm__("FUN_087a15a4");
    void selectChanged(View087a42b4 *view, Request087a42b4 *r) __asm__("FUN_087a33fc");
    void inherited(View087a42b4 *view) __asm__("FUN_087d4790");

private:
    char m_0[56];
    Requests087a42b4 m_56;
    char m_57[0x17c - 57];
    Selects087a42b4 m_17c;
};

void CMediaDmsValuesChanged::valuesChanged(View087a42b4 *view)
{
    CHBTrace trace(&t087a42b4);
    trace.info(a087a42b4, view);
    if (!view) {
        trace.warning(b087a42b4);
        return;
    }
    if (m_17c.m_delUpdate == view) {
        trace.info(c087a42b4);
        delUpdateChanged(view);
        return;
    }
    if (m_17c.m_delCounts == view) {
        trace.info(d087a42b4);
        delCountsChanged(view);
        return;
    }
    Request087a42b4 *r = m_56.find(view);
    if (r->valid()) {
        if (view == r->m_count) {
            trace.info(e087a42b4);
            countChanged(view, r);
            return;
        }
        if (view == r->m_select) {
            if (trace.isEnabled(64))
                trace.debug(f087a42b4, view->count());
            selectChanged(view, r);
            return;
        }
    }
    trace.info(g087a42b4);
    inherited(view);
}
