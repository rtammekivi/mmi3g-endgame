/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CBTCtx;

void *ctxMember(CBTCtx *c) __asm__("FUN_08ff93de");
int ctxApply(void *p, int v) __asm__("FUN_08f826bc");
int ctxEnable(void *p) __asm__("FUN_08ff60a0");
int ctxRelease(void *p) __asm__("FUN_08c6d43a");

extern const CHBTraceInfo traceDevListenerCtx __asm__("d_09d76b6c");
extern const CHBTraceInfo traceDevListenerList __asm__("d_09d76b60");

struct CBTItemSink {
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
    virtual void push(int item, int mode);
};

struct CBTItemList {
    int count() __asm__("FUN_08f6d540");
    int at(int i) __asm__("FUN_08f6de84");
    void clear() __asm__("FUN_08f820ec");
};

class CGBluetoothDevListenerCtx {
public:
    void apply(int v) __asm__("FUN_08f82af8");
    void flush() __asm__("FUN_08f82128");

private:
    int m_0;
    union {
        CBTCtx *m_4;
        CBTItemSink *m_sink;
    };
    CBTItemList m_8;
};

void CGBluetoothDevListenerCtx::apply(int v)
{
    CHBTrace trace(&traceDevListenerCtx);
    ctxApply(ctxMember(m_4), v);
    ctxEnable(ctxMember(m_4));
    ctxRelease(ctxMember(m_4));
}

void CGBluetoothDevListenerCtx::flush()
{
    int i = 0;
    CHBTrace trace(&traceDevListenerList);
    int n = m_8.count();
    for (; i < n; i++)
        m_sink->push(m_8.at(i), 2);
    m_8.clear();
}
