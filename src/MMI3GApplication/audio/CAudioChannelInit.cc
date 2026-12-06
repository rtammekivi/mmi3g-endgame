/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioChannel __asm__("d_09cd95c0");
extern const char msgInit[] __asm__("s_094e38c0");
extern const char msgInitFifoNotEmpty[] __asm__("s_094e38d4");

struct CSoundFifo;
extern CSoundFifo soundFifo __asm__("d_09cd958c");
int fifoRead(CSoundFifo *fifo, void *item) __asm__("FUN_080642d0");
void fifoDrop(CSoundFifo *fifo, void *item) __asm__("FUN_08096d64");

struct CSoundSetting {
    int m_0;
};

class CAudioChannel {
public:
    void Init() __asm__("FUN_08386580");

private:
    void setSource(int a, int b, int c) __asm__("FUN_083854fc");
    void setSink(int a, int b, int c) __asm__("FUN_08385512");
    void setVolume(int a) __asm__("FUN_08385528");

    char m_0[32];
    CSoundSetting m_setting;
};

void CAudioChannel::Init()
{
    CHBTrace trace(&traceCAudioChannel);
    trace.info(msgInit);
    if (fifoRead(&soundFifo, &m_setting) != -1) {
        fifoDrop(&soundFifo, &m_setting);
        trace.warning(msgInitFifoNotEmpty);
    }
    setSource(0, 0, 0);
    setSink(0, 0, 0);
    setVolume(0);
}
