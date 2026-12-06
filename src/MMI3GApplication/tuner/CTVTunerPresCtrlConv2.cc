/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CTVTunerPresCtrlV.h"

extern const CHBTraceInfo traceAudioFormat __asm__("d_09d08658");
extern const CHBTraceInfo traceMuteState __asm__("d_09d086a0");
extern const CHBTraceInfo traceKeyPanelState __asm__("d_09d08634");
extern const char msgAudioFormat[] __asm__("s_09716924");
extern const char msgMuteState[] __asm__("s_09716a04");
extern const char msgKeyPanelState[] __asm__("s_09716ac8");

class CTVTunerPresCtrl : public CTVTunerPresCtrlV {
public:
    void audioFormat() __asm__("FUN_089b3874");
    void muteState() __asm__("FUN_089b3bb8");
    void keyPanelState() __asm__("FUN_089b3d90");

private:
    int convertAudioFormat(const unsigned char &v) __asm__("FUN_089b5e20");
    int convertMuteState(const int &v) __asm__("FUN_089b6168");
    int convertKeyPanelState(const int &v) __asm__("FUN_089b60d8");
    int &word(int off) { return *(int *)(m_result + off); }
    unsigned char &byte(int off) { return *(unsigned char *)(m_result + off); }
    char m_4[0x368];
    char *m_result;
};

void CTVTunerPresCtrl::audioFormat()
{
    CHBTrace trace(&traceAudioFormat);
    int state = word(0x224);
    unsigned char in = byte(0x114);
    if (state == 2) {
        int out = convertAudioFormat(in);
        trace.info(msgAudioFormat, out);
        s9(out);
    }
}

void CTVTunerPresCtrl::muteState()
{
    CHBTrace trace(&traceMuteState);
    int state = word(0x238);
    int in = word(0x128);
    if (state == 2) {
        int out = convertMuteState(in);
        trace.info(msgMuteState, out);
        s11(out);
    }
}

void CTVTunerPresCtrl::keyPanelState()
{
    CHBTrace trace(&traceKeyPanelState);
    int state = word(0x230);
    int in = word(0x124);
    if (state == 2) {
        int out = convertKeyPanelState(in);
        trace.info(msgKeyPanelState, out);
        s14(out);
    }
}
