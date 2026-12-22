/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CPMmeMostDevConfig {
public:
    void construct(char id, const char *name, char channels, const char *title, int address, char mode, char flags) __asm__("FUN_0873bc50");

    int m_data[6];
};

extern CPMmeMostDevConfig frontDevices[7] __asm__("d_09cf69a0");
extern CPMmeMostDevConfig rearDevices[7] __asm__("d_09cf68f8");
extern CPMmeMostDevConfig commonDevices[7] __asm__("d_09cf6850");
extern const char deviceEnt3[] __asm__("s_095db420");
extern const char deviceUnknown1[] __asm__("s_095db428");
extern const char deviceUnknown2[] __asm__("s_095db434");
extern const char deviceM51[] __asm__("s_095db440");
extern const char deviceM20d[] __asm__("s_095db444");
extern const char deviceM51d[] __asm__("s_095db44c");
extern const char deviceAux[] __asm__("s_095db454");
extern const char deviceM20[] __asm__("s_095db458");
extern const CHBTraceInfo traceCPMmeMostDevConfigCtor __asm__("d_09cf6a48");
extern const char textCPMmeMostDevConfigCtor[] __asm__("s_095db3ec");

void staticInitCPMmeMostDevConfig(int initialize, int priority) __asm__("FUN_0873c510");

void staticInitCPMmeMostDevConfig(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMmeMostDevConfigCtor, textCPMmeMostDevConfigCtor);
    if (int now = priority == 0xffff && initialize == 1) {
        frontDevices[0].construct(1, deviceEnt3, 4, deviceEnt3, 0, 2, 0);
        frontDevices[1].construct(2, deviceUnknown1, 4, deviceUnknown1, 255, 2, 0);
        frontDevices[2].construct(3, deviceUnknown2, 4, deviceUnknown2, 255, 2, 0);
        frontDevices[3].construct(4, deviceM51, 12, deviceM51, 0, 2, 0);
        frontDevices[4].construct(5, deviceM20d, 6, deviceM20d, 0, 2, 0);
        frontDevices[5].construct(6, deviceM51d, 14, deviceM51d, 0, 2, 0);
        frontDevices[6].construct(7, deviceAux, 4, deviceAux, 0, 2, 0);
    }
    if (int now = priority == 0xffff && initialize == 1) {
        rearDevices[0].construct(1, deviceEnt3, 4, deviceEnt3, 0, 2, 0);
        rearDevices[1].construct(2, deviceUnknown1, 4, deviceUnknown1, 255, 2, 0);
        rearDevices[2].construct(3, deviceUnknown2, 4, deviceUnknown2, 255, 2, 0);
        rearDevices[3].construct(4, deviceM51, 12, deviceM51, 0, 2, 0);
        rearDevices[4].construct(5, deviceM20d, 6, deviceM20d, 0, 2, 0);
        rearDevices[5].construct(6, deviceM51d, 14, deviceM51d, 0, 2, 0);
        rearDevices[6].construct(7, deviceAux, 4, deviceAux, 0, 2, 0);
    }
    if (int now = priority == 0xffff && initialize == 1) {
        commonDevices[0].construct(1, deviceEnt3, 4, deviceEnt3, 0, 2, 0);
        commonDevices[1].construct(2, deviceM20, 4, deviceM20, 0, 2, 0);
        commonDevices[2].construct(3, deviceUnknown2, 4, deviceUnknown2, 255, 2, 0);
        commonDevices[3].construct(4, deviceM51, 12, deviceM51, 0, 2, 0);
        commonDevices[4].construct(5, deviceM20d, 6, deviceM20d, 0, 2, 0);
        commonDevices[5].construct(6, deviceM51d, 14, deviceM51d, 0, 2, 0);
        commonDevices[6].construct(7, deviceAux, 4, deviceAux, 0, 2, 0);
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMmeMostDevConfigCtor);
}
