/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __sdivsi3_i4=0x08048e3c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceData __asm__("d_09cdfee8");
extern const char sFadeInNoBuffer[] __asm__("s_09557248");
extern const char sFadeOutNoBuffer[] __asm__("s_09557270");

void *hbMemcpy(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");

void CHBGWavePlayer::fadeIn(short *buffer, unsigned size)
{
    CHBTrace trace(&traceData);
    if (buffer) {
        int scaled = 0;
        short sample = 0;
        for (unsigned i = 0; i < size; i += 2) {
            sample = *buffer;
            scaled = sample * (i >> 1);
            if (size > 1)
                scaled = scaled / (int)(size >> 1);
            sample = scaled;
            hbMemcpy(buffer, &sample, 2);
            buffer++;
        }
    } else {
        trace.error(sFadeInNoBuffer, m_instanceId);
    }
}

void CHBGWavePlayer::fadeOut(short *buffer, unsigned size)
{
    CHBTrace trace(&traceData);
    if (buffer) {
        int scaled = 0;
        short sample = 0;
        for (unsigned i = 0; i < size; i += 2) {
            sample = *buffer;
            scaled = sample * (i >> 1);
            if (size > 1)
                scaled = scaled / (int)(size >> 1);
            sample -= scaled;
            hbMemcpy(buffer, &sample, 2);
            buffer++;
        }
    } else {
        trace.error(sFadeOutNoBuffer, m_instanceId);
    }
}
