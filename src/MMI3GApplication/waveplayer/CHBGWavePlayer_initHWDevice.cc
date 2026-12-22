/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/waveplayer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern "C" int snd_pcm_open(void **handle, int card, int device, int mode) __asm__("FUN_0804c498");
extern const CHBTraceInfo traceInitHWDevice __asm__("d_09cdfedc");
extern const char sDeviceOpenFailed[] __asm__("s_0955752c");
extern const char sHardwareInitFailed[] __asm__("s_09557564");

void *CHBGWavePlayer::initHWDevice(const int &card, const int &device)
{
    CHBTrace trace(&traceInitHWDevice);
    int result = 0;
    void *handle = 0;
    result = snd_pcm_open(&handle, card, device, 1);
    if (result < 0) {
        trace.error(sDeviceOpenFailed, m_instanceId);
        handle = 0;
        trace.error(sHardwareInitFailed, m_instanceId);
    }
    return handle;
}
