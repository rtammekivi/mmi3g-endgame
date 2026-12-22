/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CPAudi3GAllocateLogDevCtrlC1Eiii=0x0874b8a8 _ZTV26CPAudi3GAllocateLogDevCtrl=0x095e05e8 _ZN19CAllocateLogDevCtrlC2Eii=0x09039e90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09cf6d44");
extern const char s_095e0648[] __asm__("d_095e0648");

class CLogDevCtrl {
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

private:
    int m_4[3];
};

class CLogDevListener {
public:
    virtual void l0();

private:
    int m_4[42];
};

class CAllocateLogDevCtrl : public CLogDevCtrl, public CLogDevListener {
public:
    CAllocateLogDevCtrl(int block, int instance);
};

class CPAudi3GAllocateLogDevCtrl : public CAllocateLogDevCtrl {
public:
    CPAudi3GAllocateLogDevCtrl(int block, int manager, int instance);
    virtual void v0();

private:
    int m_188;
};

CPAudi3GAllocateLogDevCtrl::CPAudi3GAllocateLogDevCtrl(int block, int manager, int instance)
    : CAllocateLogDevCtrl(block, instance), m_188(manager)
{
    CHBTrace trace(&traceConstructor);
    trace.info(s_095e0648, block);
}
