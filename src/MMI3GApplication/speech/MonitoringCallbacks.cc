/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CSpeechIntListC1Ei=0x08069378 _ZN14CSpeechIntListD1Ev=0x0804d504 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechImpl.h"

extern const CHBTraceInfo tiStopMonitoringSelection __asm__("d_09ce2e30");
extern const CHBTraceInfo tiStopMonitoring __asm__("d_09ce2e3c");
extern const CHBTraceInfo tiStartMonitoring __asm__("d_09ce2e48");
extern CDiagnoseSpeechImpl *diagnoseSpeech __asm__("d_09a383cc");
extern int monitoredSelection __asm__("d_09a383d0");

extern const char sCallBackToStopAudioRecordingSel[] __asm__("s_0959ed2c");
extern const char sCallBackStopAudioRecordingSelSelection[] __asm__("s_0959ed54");
extern const char sCallBackStopAudioRecordingSelMic1Recog[] __asm__("s_0959ed88");
extern const char sCallBackStopAudioRecordingSelRefChannelRecog[] __asm__("s_0959edb8");
extern const char sCallBackStopAudioRecordingSelNADUl1[] __asm__("s_0959edf0");
extern const char sCallBackStopAudioRecordingSelNADUl2[] __asm__("s_0959ee20");
extern const char sCallBackStopAudioRecordingSelNADRefCh[] __asm__("s_0959ee50");
extern const char sCallBackStopAudioRecordingSelNADDl[] __asm__("s_0959ee80");
extern const char sCallBackStopAudioRecordingSelBTUl1[] __asm__("s_0959eeac");
extern const char sCallBackStopAudioRecordingSelBTUl2[] __asm__("s_0959eed8");
extern const char sCallBackStopAudioRecordingSelBTRefCh[] __asm__("s_0959ef04");
extern const char sCallBackStopAudioRecordingSelBTDl[] __asm__("s_0959ef34");
extern const char sCallBackStopAudioRecordingSelBTHSUl[] __asm__("s_0959ef60");
extern const char sCallBackStopAudioRecordingSelBTHSDl[] __asm__("s_0959ef8c");
extern const char sCallBackStopAudioRecordingSelMIC1RecogAndNAD[] __asm__("s_0959efb8");
extern const char sPlatformMostdevCollectSpeechhmiStopMonitorin[] __asm__("s_0959eff4");
extern const char sMntHdisk[] __asm__("s_0959f044");
extern const char sCallBackToStopAudioRecording[] __asm__("s_0959f050");
extern const char sCallBackStopAudioRecordingSelection[] __asm__("s_0959f074");
extern const char sCallBackStopAudioRecordingMic1Recog[] __asm__("s_0959f0a4");
extern const char sCallBackStopAudioRecordingRefChannelRecog[] __asm__("s_0959f0d0");
extern const char sCallBackStopAudioRecordingNADUl1[] __asm__("s_0959f104");
extern const char sCallBackStopAudioRecordingNADUl2[] __asm__("s_0959f130");
extern const char sCallBackStopAudioRecordingNADRefCh[] __asm__("s_0959f15c");
extern const char sCallBackStopAudioRecordingNADDl[] __asm__("s_0959f188");
extern const char sCallBackStopAudioRecordingBTUl1[] __asm__("s_0959f1b0");
extern const char sCallBackStopAudioRecordingBTUl2[] __asm__("s_0959f1d8");
extern const char sCallBackStopAudioRecordingBTRefCh[] __asm__("s_0959f200");
extern const char sCallBackStopAudioRecordingBTDl[] __asm__("s_0959f22c");
extern const char sCallBackStopAudioRecordingBTHSUl[] __asm__("s_0959f254");
extern const char sCallBackStopAudioRecordingBTHSDl[] __asm__("s_0959f27c");
extern const char sCallBackStopAudioRecordingMIC1RecogAndNADDL[] __asm__("s_0959f2a4");
extern const char sPlatformMostdevCollectSpeechhmiStopMonitorin2[] __asm__("s_0959f2dc");
extern const char sCallBackToStartAudioRecording[] __asm__("s_0959f328");
extern const char sCallBackStartAudioRecordingSelection[] __asm__("s_0959f34c");
extern const char sCallBackStartAudioRecordingMic1Recog[] __asm__("s_0959f37c");
extern const char sCallBackStartAudioRecordingRefChannelRecog[] __asm__("s_0959f3a8");
extern const char sCallBackStartAudioRecordingNADUl1[] __asm__("s_0959f3dc");
extern const char sCallBackStartAudioRecordingNADUl2[] __asm__("s_0959f408");
extern const char sCallBackStartAudioRecordingNADRefCh[] __asm__("s_0959f434");
extern const char sCallBackStartAudioRecordingNADDl[] __asm__("s_0959f460");
extern const char sCallBackStartAudioRecordingBTUl1[] __asm__("s_0959f488");
extern const char sCallBackStartAudioRecordingBTUl2[] __asm__("s_0959f4b4");
extern const char sCallBackStartAudioRecordingBTRefCh[] __asm__("s_0959f4e0");
extern const char sCallBackStartAudioRecordingBTDl[] __asm__("s_0959f50c");
extern const char sCallBackStartAudioRecordingBTHSUl[] __asm__("s_0959f534");
extern const char sCallBackStartAudioRecordingBTHSDl[] __asm__("s_0959f560");
extern const char sCallBackStartAudioRecordingMIC1RecogAndNADDL[] __asm__("s_0959f58c");
extern const char sPlatformMostdevCollectSpeechhmiStartMonitori[] __asm__("s_0959f5c4");

int stopMonitoringSelection(int selection) __asm__("FUN_08601a18");
int stopMonitoring() __asm__("FUN_08601ca8");
int startMonitoring(int selection) __asm__("FUN_08601f40");

int stopMonitoringSelection(int selection)
{
    CHBTrace trace(&tiStopMonitoringSelection);
    trace.info(sCallBackToStopAudioRecordingSel);
    CSpeechIntList modes(2);
    trace.info(sCallBackStopAudioRecordingSelSelection, selection);
    switch (selection) {
    case 1:
        trace.info(sCallBackStopAudioRecordingSelMic1Recog);
        modes.insert(0, 1, 0);
        break;
    case 2:
        trace.info(sCallBackStopAudioRecordingSelRefChannelRecog);
        modes.insert(0, 1, 1);
        break;
    case 3:
        trace.info(sCallBackStopAudioRecordingSelNADUl1);
        modes.insert(0, 1, 2);
        break;
    case 4:
        trace.info(sCallBackStopAudioRecordingSelNADUl2);
        modes.insert(0, 1, 3);
        break;
    case 5:
        trace.info(sCallBackStopAudioRecordingSelNADRefCh);
        modes.insert(0, 1, 4);
        break;
    case 6:
        trace.info(sCallBackStopAudioRecordingSelNADDl);
        modes.insert(0, 1, 5);
        break;
    case 7:
        trace.info(sCallBackStopAudioRecordingSelBTUl1);
        modes.insert(0, 1, 6);
        break;
    case 8:
        trace.info(sCallBackStopAudioRecordingSelBTUl2);
        modes.insert(0, 1, 7);
        break;
    case 9:
        trace.info(sCallBackStopAudioRecordingSelBTRefCh);
        modes.insert(0, 1, 8);
        break;
    case 10:
        trace.info(sCallBackStopAudioRecordingSelBTDl);
        modes.insert(0, 1, 9);
        break;
    case 11:
        trace.info(sCallBackStopAudioRecordingSelBTHSUl);
        modes.insert(0, 1, 10);
        break;
    case 12:
        trace.info(sCallBackStopAudioRecordingSelBTHSDl);
        modes.insert(0, 1, 11);
        break;
    default:
        trace.info(sCallBackStopAudioRecordingSelMIC1RecogAndNAD);
        modes.insert(0, 1, 0);
        modes.insert(1, 1, 5);
        break;
    }
    if (!diagnoseSpeech)
        trace.error(sPlatformMostdevCollectSpeechhmiStopMonitorin);
    else
        diagnoseSpeech->stopMonitoring(modes, sMntHdisk);
    return 1;
}

int stopMonitoring()
{
    CHBTrace trace(&tiStopMonitoring);
    trace.info(sCallBackToStopAudioRecording);
    CSpeechIntList modes(2);
    trace.info(sCallBackStopAudioRecordingSelection, monitoredSelection);
    switch (monitoredSelection) {
    case 1:
        trace.info(sCallBackStopAudioRecordingMic1Recog);
        modes.insert(0, 1, 0);
        break;
    case 2:
        trace.info(sCallBackStopAudioRecordingRefChannelRecog);
        modes.insert(0, 1, 1);
        break;
    case 3:
        trace.info(sCallBackStopAudioRecordingNADUl1);
        modes.insert(0, 1, 2);
        break;
    case 4:
        trace.info(sCallBackStopAudioRecordingNADUl2);
        modes.insert(0, 1, 3);
        break;
    case 5:
        trace.info(sCallBackStopAudioRecordingNADRefCh);
        modes.insert(0, 1, 4);
        break;
    case 6:
        trace.info(sCallBackStopAudioRecordingNADDl);
        modes.insert(0, 1, 5);
        break;
    case 7:
        trace.info(sCallBackStopAudioRecordingBTUl1);
        modes.insert(0, 1, 6);
        break;
    case 8:
        trace.info(sCallBackStopAudioRecordingBTUl2);
        modes.insert(0, 1, 7);
        break;
    case 9:
        trace.info(sCallBackStopAudioRecordingBTRefCh);
        modes.insert(0, 1, 8);
        break;
    case 10:
        trace.info(sCallBackStopAudioRecordingBTDl);
        modes.insert(0, 1, 9);
        break;
    case 11:
        trace.info(sCallBackStopAudioRecordingBTHSUl);
        modes.insert(0, 1, 10);
        break;
    case 12:
        trace.info(sCallBackStopAudioRecordingBTHSDl);
        modes.insert(0, 1, 11);
        break;
    default:
        trace.info(sCallBackStopAudioRecordingMIC1RecogAndNADDL);
        modes.insert(0, 1, 0);
        modes.insert(1, 1, 5);
        break;
    }
    if (!diagnoseSpeech)
        trace.error(sPlatformMostdevCollectSpeechhmiStopMonitorin2);
    else
        diagnoseSpeech->stopMonitoring(modes, sMntHdisk);
    return 1;
}

int startMonitoring(int selection)
{
    CHBTrace trace(&tiStartMonitoring);
    trace.info(sCallBackToStartAudioRecording);
    CSpeechIntList modes(2);
    monitoredSelection = selection;
    trace.info(sCallBackStartAudioRecordingSelection, selection);
    switch (selection) {
    case 1:
        trace.info(sCallBackStartAudioRecordingMic1Recog);
        modes.insert(0, 1, 0);
        break;
    case 2:
        trace.info(sCallBackStartAudioRecordingRefChannelRecog);
        modes.insert(0, 1, 1);
        break;
    case 3:
        trace.info(sCallBackStartAudioRecordingNADUl1);
        modes.insert(0, 1, 2);
        break;
    case 4:
        trace.info(sCallBackStartAudioRecordingNADUl2);
        modes.insert(0, 1, 3);
        break;
    case 5:
        trace.info(sCallBackStartAudioRecordingNADRefCh);
        modes.insert(0, 1, 4);
        break;
    case 6:
        trace.info(sCallBackStartAudioRecordingNADDl);
        modes.insert(0, 1, 5);
        break;
    case 7:
        trace.info(sCallBackStartAudioRecordingBTUl1);
        modes.insert(0, 1, 6);
        break;
    case 8:
        trace.info(sCallBackStartAudioRecordingBTUl2);
        modes.insert(0, 1, 7);
        break;
    case 9:
        trace.info(sCallBackStartAudioRecordingBTRefCh);
        modes.insert(0, 1, 8);
        break;
    case 10:
        trace.info(sCallBackStartAudioRecordingBTDl);
        modes.insert(0, 1, 9);
        break;
    case 11:
        trace.info(sCallBackStartAudioRecordingBTHSUl);
        modes.insert(0, 1, 10);
        break;
    case 12:
        trace.info(sCallBackStartAudioRecordingBTHSDl);
        modes.insert(0, 1, 11);
        break;
    default:
        trace.info(sCallBackStartAudioRecordingMIC1RecogAndNADDL);
        modes.insert(0, 1, 0);
        modes.insert(1, 1, 5);
        break;
    }
    if (!diagnoseSpeech)
        trace.error(sPlatformMostdevCollectSpeechhmiStartMonitori);
    else
        diagnoseSpeech->startMonitoring(modes, sMntHdisk);
    return 1;
}
