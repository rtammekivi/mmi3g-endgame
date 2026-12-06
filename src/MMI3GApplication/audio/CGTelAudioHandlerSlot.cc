/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCGTelAudioHandler __asm__("d_09d76b4c");
extern const char sourceFile[] __asm__("s_09936848");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CGTelAudioSlot {
    int m_a;
    int m_b;
};

struct CGTelAudioDevice {
    void apply_08f7ec4c(int *a, int *b) __asm__("FUN_08390ab4");
    void apply_08f7ecbc(int *a, int *b) __asm__("FUN_08390af4");
};

class CGTelAudioHandler {
public:
    void f08f7ec4c(int index) __asm__("FUN_08f7ec4c");
    void f08f7ecbc(int index) __asm__("FUN_08f7ecbc");

private:
    char m_0[76];
    CGTelAudioSlot m_slots[12];
    CGTelAudioDevice *m_device;
};

void CGTelAudioHandler::f08f7ec4c(int index)
{
    CHBTrace trace(&traceCGTelAudioHandler);
    if (m_device == 0)
        hbAssertFailed(304, sourceFile);
    else
        m_device->apply_08f7ec4c(&m_slots[index].m_a, &m_slots[index].m_b);
}

void CGTelAudioHandler::f08f7ecbc(int index)
{
    CHBTrace trace(&traceCGTelAudioHandler);
    if (m_device == 0)
        hbAssertFailed(319, sourceFile);
    else
        m_device->apply_08f7ecbc(&m_slots[index].m_a, &m_slots[index].m_b);
}
