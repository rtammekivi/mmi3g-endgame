/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgSendMovingLensesStateGet[] __asm__("s_094e2948");

struct CAmpSendTargetMovingLenses {
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpSubMovingLenses {
    char m_pad[44];
    CAmpSendTargetMovingLenses *m_target;
};

class CAmpLC {
public:
    void sendMovingLensesStateGet() __asm__("FUN_083835b4");

private:
    char m_pad[124];
    char m_rest[512];
};

void CAmpLC::sendMovingLensesStateGet()
{
    CAmpSubMovingLenses *s = (CAmpSubMovingLenses *)((char *)this + 124);
    CHBTrace trace(&traceAmpLCSend);
    trace.info(msgSendMovingLensesStateGet);
    s->m_target->finish(1);
}
