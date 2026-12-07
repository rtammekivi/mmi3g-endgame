/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct ExtMed10DevC {
    char m_0[8];
};

struct ExtMed10SubC {
    char m_0[40];
    int m_40;
    int m_44;
};

extern const CHBTraceInfo trace085d3a98 __asm__("d_09ce1990");
extern const char msg085d3a98[] __asm__("s_0958d23c");
ExtMed10DevC *get085d3a98(ExtMed10DevC *p) __asm__("FUN_0874fe62");
int probe09d03c(char *p) __asm__("FUN_0809d03c");

class ExtMed10PlayerC {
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
    void f085d3a98() __asm__("FUN_085d3a98");

private:
    char m_4[40];
    ExtMed10DevC *m_44;
    char m_48[204];
    ExtMed10SubC m_fc;
    int &word(int off) { return *(int *)((char *)this + off); }
};

void ExtMed10PlayerC::f085d3a98()
{
    CHBTrace trace(&trace085d3a98);
    if (m_44) {
        switch (probe09d03c((char *)get085d3a98(m_44) + 0x1a8)) {
        case 0:
            m_fc.m_40 = 1;
            m_fc.m_44 = 0;
            break;
        case 1:
            m_fc.m_40 = 1;
            m_fc.m_44 = 6;
            break;
        case 2:
            m_fc.m_40 = 4;
            m_fc.m_44 = 7;
            break;
        case 3:
            m_fc.m_40 = 3;
            m_fc.m_44 = 7;
            break;
        case 4:
            word(0x128) = 5;
            break;
        case 5:
            word(0x128) = 4;
            break;
        case 6:
            word(0x128) = 1;
            break;
        default:
            trace.warning(msg085d3a98);
            break;
        }
        v11();
    }
}
