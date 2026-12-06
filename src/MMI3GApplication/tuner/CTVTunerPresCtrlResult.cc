/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTVTunerPresCtrlV.h"

extern const CHBTraceInfo traceSelectService __asm__("d_09d085ec");
extern const char msgResultSelectService[] __asm__("s_097165dc");
extern const char msgCallSelectService[] __asm__("s_09716600");
extern const CHBTraceInfo traceSelectNextService __asm__("d_09d085e0");
extern const char msgResultSelectNextService[] __asm__("s_09716628");
extern const char msgCallSelectNextService[] __asm__("s_09716650");
extern const CHBTraceInfo traceSwitchSource __asm__("d_09d085d4");
extern const char msgResultSwitchSource[] __asm__("s_0971667c");
extern const char msgCallSwitchSource[] __asm__("s_097166a0");
extern const CHBTraceInfo traceGetEPGDetailData __asm__("d_09d085c8");
extern const char msgResultGetEPGDetailData[] __asm__("s_097166c8");
extern const char msgCallGetEPGDetailData[] __asm__("s_097166f0");
extern const CHBTraceInfo traceStartAutostore __asm__("d_09d085b0");
extern const char msgResultStartAutostore[] __asm__("s_09716800");
extern const char msgCallStartAutostore[] __asm__("s_09716824");
extern const CHBTraceInfo traceStopAutostore __asm__("d_09d085a4");
extern const char msgResultStopAutostore[] __asm__("s_0971684c");
extern const char msgCallStopAutostore[] __asm__("s_09716870");

class CTVTunerPresCtrl : public CTVTunerPresCtrlV {
public:
    void resultSelectService() __asm__("FUN_089b2f6c");
    void resultSelectNextService() __asm__("FUN_089b2ff4");
    void resultSwitchSource() __asm__("FUN_089b307c");
    void resultGetEPGDetailData() __asm__("FUN_089b3104");
    void resultStartAutostore() __asm__("FUN_089b3484");
    void resultStopAutostore() __asm__("FUN_089b350c");

private:
    int &word(int off) { return *(int *)(m_result + off); }
    char m_4[0x368];
    char *m_result;
};

void CTVTunerPresCtrl::resultSelectService()
{
    CHBTrace trace(&traceSelectService);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultSelectService, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallSelectService, result);
    s48(result);
}

void CTVTunerPresCtrl::resultSelectNextService()
{
    CHBTrace trace(&traceSelectNextService);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultSelectNextService, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallSelectNextService, result);
    s49(result);
}

void CTVTunerPresCtrl::resultSwitchSource()
{
    CHBTrace trace(&traceSwitchSource);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultSwitchSource, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallSwitchSource, result);
    s50(result);
}

void CTVTunerPresCtrl::resultGetEPGDetailData()
{
    CHBTrace trace(&traceGetEPGDetailData);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultGetEPGDetailData, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallGetEPGDetailData, result);
    s51(result);
}

void CTVTunerPresCtrl::resultStartAutostore()
{
    CHBTrace trace(&traceStartAutostore);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultStartAutostore, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallStartAutostore, result);
    s52(result);
}

void CTVTunerPresCtrl::resultStopAutostore()
{
    CHBTrace trace(&traceStopAutostore);
    int state = word(0x260);
    int value = word(0x264);
    int result = 0;
    if (state == 2) {
        trace.info(msgResultStopAutostore, value);
        if (value == 1)
            result = value;
    }
    trace.info(msgCallStopAutostore, result);
    s53(result);
}
