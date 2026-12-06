/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CAudioTransitionHandlerC1Eii=0x08386c0c _ZN17CAudioTransitionsC1Ei=0x08386b84 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioTransitionHandler __asm__("d_09cd95e4");
extern const char msgConstructor[] __asm__("s_094e3ce8");
extern const char sourceFile[] __asm__("s_094e3d10");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CAudioTransitions {
    CAudioTransitions(int kind);
    int m_0[4];
};

struct CAudioManager {
};

CAudioManager *audioManager() __asm__("FUN_0837da6c");

class CAudioTransitionHandler {
public:
    CAudioTransitionHandler(int a, int b);

private:
    int m_0;
    int m_4;
    CAudioTransitions m_8;
    int m_24;
    CAudioManager *m_28;
    int m_32;
};

CAudioTransitionHandler::CAudioTransitionHandler(int a, int b) : m_0(-1), m_4(0), m_8(2), m_24(a), m_32(b)
{
    CHBTrace trace(&traceCAudioTransitionHandler);
    trace.info(msgConstructor);
    m_28 = audioManager();
    if (!m_28)
        hbAssertFailed(54, sourceFile);
}
