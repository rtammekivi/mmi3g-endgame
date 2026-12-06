/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CAudioVectorD1Ev=0x0837db68 _ZN10CAudioListD1Ev=0x080728e0 _ZdaPv=0x0807e79c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioVector __asm__("d_09cd9544");
extern const char msgDestructor[] __asm__("s_094e05f8");

struct CAudioList {
    ~CAudioList();
    int m_0[4];
};

struct CAudioVectorEntry {
    int m_0[6];
};

class CAudioVector {
public:
    ~CAudioVector();

private:
    CAudioVectorEntry *m_data;
    CAudioList m_list4;
    CAudioList m_list20;
    int m_36[4];
    int m_52;
    int m_56;
};

CAudioVector::~CAudioVector()
{
    CHBTrace trace(&traceCAudioVector);
    trace.info(msgDestructor);
    if (m_data)
        delete[] m_data;
    m_data = 0;
    m_52 = 0;
    m_56 = 0;
}
