/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTVTunerPresCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo processEventTrace __asm__("d_09d086dc");
extern const char s_eventId[] __asm__("s_09716d9c");
extern const char s_eventType[] __asm__("s_09716da8");
extern const char s_file[] __asm__("s_097165bc");
extern const char s_unknownEvent[] __asm__("s_09717458");
extern const char s_responseTuneTo[] __asm__("s_09716db8");
extern const char s_responseTuneUpDown[] __asm__("s_09716dfc");
extern const char s_responseSwitchSource[] __asm__("s_09716e44");
extern const char s_responseEpgDetail[] __asm__("s_09716e8c");
extern const char s_processDeviceAvailable[] __asm__("s_09716edc");
extern const char s_processDeviceActivated[] __asm__("s_09716f1c");
extern const char s_processProgramList[] __asm__("s_09716f5c");
extern const char s_processTunedProgram[] __asm__("s_09716f98");
extern const char s_processMuteState[] __asm__("s_09716fd4");
extern const char s_processFixMode[] __asm__("s_09717010");
extern const char s_processSource[] __asm__("s_09717048");
extern const char s_processNormAreas[] __asm__("s_09717080");
extern const char s_processNormArea[] __asm__("s_097170b8");
extern const char s_processAudioFormat[] __asm__("s_097170f0");
extern const char s_processAVNorm[] __asm__("s_0971712c");
extern const char s_processTerminalMode[] __asm__("s_09717160");
extern const char s_processKeyPanelStatus[] __asm__("s_0971719c");
extern const char s_processEpgMode[] __asm__("s_097171dc");
extern const char s_processEpgProgress[] __asm__("s_09717214");
extern const char s_processEpgDataList[] __asm__("s_09717250");
extern const char s_processEpgDetail[] __asm__("s_0971728c");
extern const char s_processPresetKeyPanel[] __asm__("s_097172cc");
extern const char s_processTunerInfo[] __asm__("s_09717310");
extern const char s_responseStartAutostore[] __asm__("s_09717348");
extern const char s_responseStopAutostore[] __asm__("s_09717394");
extern const char s_processAutostoreStatus[] __asm__("s_097173e0");
extern const char s_processEwsData[] __asm__("s_09717420");

void CTVTunerPresCtrl::processEvent(const CTVTunerEvent &event)
{
    CHBTrace trace(&processEventTrace);
    if (trace.isEnabled(64))
        trace.debug(s_eventId, event.m_id);
    if (trace.isEnabled(64))
        trace.debug(s_eventType, event.m_type);
    if (m_tvTuner == 0) {
        hbAssertFailed(72, s_file);
    } else {
        switch (event.m_id) {
        case 0x80000004:
            trace.info(s_responseTuneTo);
            responseTuneTo();
            break;
        case 0x80000001:
            trace.info(s_responseTuneUpDown);
            responseTuneUpDown();
            break;
        case 0x80000007:
            trace.info(s_responseSwitchSource);
            responseSwitchSource();
            break;
        case 0x80000010:
            trace.info(s_responseEpgDetail);
            responseEpgDetail();
            break;
        case 0xc0000000:
            trace.info(s_processDeviceAvailable);
            processDeviceAvailable();
            break;
        case 0xc0000001:
            trace.info(s_processDeviceActivated);
            processDeviceActivated();
            break;
        case 0xc0000004:
            trace.info(s_processProgramList);
            processProgramList();
            break;
        case 0xc0000005:
            trace.info(s_processTunedProgram);
            processTunedProgram();
            break;
        case 0xc000000e:
            trace.info(s_processMuteState);
            processMuteState();
            break;
        case 0xc0000002:
            trace.info(s_processFixMode);
            processFixMode();
            break;
        case 0xc0000006:
            trace.info(s_processSource);
            processSource();
            break;
        case 0xc000000d:
            trace.info(s_processNormAreas);
            processNormAreas();
            break;
        case 0xc0000007:
            trace.info(s_processNormArea);
            processNormArea();
            break;
        case 0xc0000009:
            trace.info(s_processAudioFormat);
            processAudioFormat();
            break;
        case 0xc000000a:
            trace.info(s_processAVNorm);
            processAVNorm();
            break;
        case 0xc000000b:
            trace.info(s_processTerminalMode);
            processTerminalMode();
            break;
        case 0xc000000c:
            trace.info(s_processKeyPanelStatus);
            processKeyPanelStatus();
            break;
        case 0xc000000f:
            trace.info(s_processEpgMode);
            processEpgMode();
            break;
        case 0xc0000010:
            trace.info(s_processEpgProgress);
            processEpgProgress();
            break;
        case 0xc0000011:
            trace.info(s_processEpgDataList);
            processEpgDataList();
            break;
        case 0xc0000012:
            trace.info(s_processEpgDetail);
            processEpgDetail();
            break;
        case 0xc0000014:
            trace.info(s_processPresetKeyPanel);
            processPresetKeyPanel();
            break;
        case 0xc0000016:
            trace.info(s_processTunerInfo);
            processTunerInfo();
            break;
        case 0x80000003:
            trace.info(s_responseStartAutostore);
            responseStartAutostore();
            break;
        case 0x80000011:
            trace.info(s_responseStopAutostore);
            responseStopAutostore();
            break;
        case 0xc0000003:
            trace.info(s_processAutostoreStatus);
            processAutostoreStatus();
            break;
        case 0xc0000017:
            trace.info(s_processEwsData);
            processEwsData();
            break;
        default:
            trace.warning(s_unknownEvent);
            break;
        }
    }
}
