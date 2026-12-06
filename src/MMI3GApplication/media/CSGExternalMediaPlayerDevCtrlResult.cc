/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace08f90498 __asm__("d_09d77540");
extern const CHBTraceInfo trace08f90538 __asm__("d_09d77534");
extern const CHBTraceInfo trace08f905d8 __asm__("d_09d77528");
extern const char file[] __asm__("s_0994001c");
extern const char msg08f90498[] __asm__("s_0994052c");
extern const char msg08f90538[] __asm__("s_09940564");

class CSGExternalMediaPlayerDevCtrl {
public:
    void result08f90498(int a, int b) __asm__("FUN_08f90498");
    void result08f90538(int a, int b) __asm__("FUN_08f90538");
    void result08f905d8(int a, int b) __asm__("FUN_08f905d8");

private:
    char m_0[144];
    void *m_target;
};

int deliver(void *target, void *self, int a, int len, int b) __asm__("FUN_08c75724");

void CSGExternalMediaPlayerDevCtrl::result08f90498(int a, int b)
{
    CHBTrace trace(&trace08f90498);
    if (m_target == 0)
        hbAssertFailed(0x309, file);
    else if (deliver(m_target, (char *)this + 0xf8, a, 0x268, b) < 0)
        trace.error(msg08f90498);
}

void CSGExternalMediaPlayerDevCtrl::result08f90538(int a, int b)
{
    CHBTrace trace(&trace08f90538);
    if (m_target == 0)
        hbAssertFailed(0x320, file);
    else if (deliver(m_target, (char *)this + 0x1ac, a, 0x268, b) < 0)
        trace.error(msg08f90538);
}

void CSGExternalMediaPlayerDevCtrl::result08f905d8(int a, int b)
{
    CHBTrace trace(&trace08f905d8);
    if (m_target == 0)
        hbAssertFailed(0x334, file);
    else if (deliver(m_target, (char *)this + 0x104, a, 8, b) < 0)
        trace.error(msg08f90498);
}
