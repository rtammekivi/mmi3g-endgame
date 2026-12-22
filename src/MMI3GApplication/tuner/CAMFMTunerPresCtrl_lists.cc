/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CHBBinDataC1Ei=0x0807dc60 _ZN10CHBBinDataD1Ev=0x0807d524 _ZN17CInterfaceVersionC1Ess=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceDumpStream __asm__("d_09cfa9b8");
extern const CHBTraceInfo traceTriggerDebugCommand __asm__("d_09cfa9ac");
extern const CHBTraceInfo traceDebugHelp __asm__("d_09cfa9c4");
extern const CHBTraceInfo traceTunerEvent __asm__("d_09cfab74");
extern const CHBTraceInfo traceStoreStationLists __asm__("d_09cfabd4");
extern const CHBTraceInfo traceLoadData __asm__("d_09cfabe0");
extern const char sStreamSize[] __asm__("s_0962d43c");
extern const char sFmt[] __asm__("s_0962d44c");
extern const char sFmt2[] __asm__("s_0962d454");
extern const char sCallBackTriggerDebugCommandCommandParam1Param2[] __asm__("s_0962d46c");
extern const char sCommand0PrintThisHelp[] __asm__("s_0962c870");
extern const char sCommand1SelectStation[] __asm__("s_0962c890");
extern const char sParam1Frequency[] __asm__("s_0962c8b0");
extern const char sParam2PI[] __asm__("s_0962c8cc");
extern const char sCommand2SeekStation[] __asm__("s_0962c8e0");
extern const char sParam11UP2DOWN3ABORT[] __asm__("s_0962c900");
extern const char sCommand3Autostore[] __asm__("s_0962c928");
extern const char sParam11START2ABORT[] __asm__("s_0962c944");
extern const char sCommand4SwitchAF[] __asm__("s_0962c968");
extern const char sParam10OFF1ON[] __asm__("s_0962c984");
extern const char sCommand5TuneWaveband[] __asm__("s_0962c9a0");
extern const char sParam11FM2SW3MW[] __asm__("s_0962c9c0");
extern const char sCommand6SwitchAnnouncement[] __asm__("s_0962c9e8");
extern const char sParam10OFF1TP2PTY31[] __asm__("s_0962ca0c");
extern const char sCommand7AbortAnnouncement[] __asm__("s_0962ca40");
extern const char sParam11TP2PTY31[] __asm__("s_0962ca64");
extern const char sCommand9TuneFrequencySteps[] __asm__("s_0962ca84");
extern const char sParam1StepsUpPositiveValuesOrDown[] __asm__("s_0962caac");
extern const char sCommand10SwitchREG[] __asm__("s_0962caf4");
extern const char sParam11ON2OFF3AUTO[] __asm__("s_0962cb10");
extern const char sCommand11SetTestMode[] __asm__("s_0962cb34");
extern const char sParam11OFF2A3B[] __asm__("s_0962cb54");
extern const char sCommand12SetIndexForTestMode[] __asm__("s_0962cb88");
extern const char sParam1TheIndex[] __asm__("s_0962cbb0");
extern const char sCommand13SwitchBackgroundTuner[] __asm__("s_0962cbcc");
extern const char sParam11OFFDiagMode2ON[] __asm__("s_0962cbf4");
extern const char sCommand14SetFrequencyOfTunerWorks[] __asm__("s_0962cc30");
extern const char sParam1TheFerquency[] __asm__("s_0962cc84");
extern const char sParam2TheTuner[] __asm__("s_0962cca4");
extern const char sCommand15PrintFMStationList[] __asm__("s_0962ccc0");
extern const char sCommand16PrintMWStationList[] __asm__("s_0962cce8");
extern const char sCommand17PrintLWStationList[] __asm__("s_0962cd10");
extern const char sCommand18SelectStationHD[] __asm__("s_0962cd38");
extern const char sStoreFMStationLists[] __asm__("s_0962dccc");
extern const char sStoreMWStationLists[] __asm__("s_0962dce4");
extern const char sStoreLWStationLists[] __asm__("s_0962dcfc");
extern const char sLoadFMStationList[] __asm__("s_0962e1e8");
extern const char sLoadMWStationList[] __asm__("s_0962e200");
extern const char sLoadLWStationList[] __asm__("s_0962e218");

class CSPHAMFMTunerProxy {
public:
    void requestTriggerDebugCommand(int command, int param1, int param2) __asm__("FUN_0912f5d4");
};

struct SConsoleCommand;
struct SConsoleArgument;

extern const SConsoleCommand debugCommand __asm__("d_09cfa97c");
extern const SConsoleArgument debugCommandId __asm__("d_09cfa96c");
extern const SConsoleArgument debugCommandParam1 __asm__("d_09cfa95c");
extern const SConsoleArgument debugCommandParam2 __asm__("d_09cfa94c");
void getArgument(const SConsoleCommand *command, const SConsoleArgument *argument, int *value) __asm__("FUN_0807c07c");
extern CSPHAMFMTunerProxy *debugTunerProxy __asm__("d_09a39d28");
int connectDebugTunerProxy() __asm__("FUN_087dee44");
int storeFMStations(const SStationList &list, CHBOutStream &stream) __asm__("FUN_087e14bc");
int storeFrequencies(const SFrequencyList &list, CHBOutStream &stream) __asm__("FUN_080625e4");
int loadFMStations(SStationList &list, const CHBBinData &data) __asm__("FUN_087e29ac");
int loadFrequencies(SFrequencyList &list, const CHBBinData &data) __asm__("FUN_080627b4");

void dumpStream(const CHBBinData &stream) __asm__("FUN_087decfc");
int callBackTriggerDebugCommand() __asm__("FUN_087dee7c");

void dumpStream(const CHBBinData &stream)
{
    CHBTrace trace(&traceDumpStream);
    const unsigned char *data = stream.data();
    CHBString byte;
    CHBString line;
    if (trace.isEnabled(64))
        trace.debug(sStreamSize, stream.size);
    unsigned i;
    for (i = 0; i < stream.size; i++) {
        byte.format(sFmt, data[i]);
        line.append(byte);
        if ((i + 1) % 20 == 0) {
            if (trace.isEnabled(64))
                trace.debug(sFmt2, line.c_str());
            line.truncate(0);
        }
    }
    if (i != 0 && i % 20 != 0) {
        if (trace.isEnabled(64))
            trace.debug(sFmt2, line.c_str());
    }
}

int callBackTriggerDebugCommand()
{
    CHBTrace trace(&traceTriggerDebugCommand);
    int command = 0;
    int param1 = 0;
    int param2 = 0;
    getArgument(&debugCommand, &debugCommandId, &command);
    getArgument(&debugCommand, &debugCommandParam1, &param1);
    getArgument(&debugCommand, &debugCommandParam2, &param2);
    if (connectDebugTunerProxy() == 1) {
        trace.info(sCallBackTriggerDebugCommandCommandParam1Param2, command, param1, param2);
        debugTunerProxy->requestTriggerDebugCommand(command, param1, param2);
    }
    return 0;
}

void CAMFMTunerPresCtrl::printDebugHelp()
{
    CHBTrace trace(&traceDebugHelp);
    trace.info(sCommand0PrintThisHelp);
    trace.info(sCommand1SelectStation);
    trace.info(sParam1Frequency);
    trace.info(sParam2PI);
    trace.info(sCommand2SeekStation);
    trace.info(sParam11UP2DOWN3ABORT);
    trace.info(sCommand3Autostore);
    trace.info(sParam11START2ABORT);
    trace.info(sCommand4SwitchAF);
    trace.info(sParam10OFF1ON);
    trace.info(sCommand5TuneWaveband);
    trace.info(sParam11FM2SW3MW);
    trace.info(sCommand6SwitchAnnouncement);
    trace.info(sParam10OFF1TP2PTY31);
    trace.info(sCommand7AbortAnnouncement);
    trace.info(sParam11TP2PTY31);
    trace.info(sCommand9TuneFrequencySteps);
    trace.info(sParam1StepsUpPositiveValuesOrDown);
    trace.info(sCommand10SwitchREG);
    trace.info(sParam11ON2OFF3AUTO);
    trace.info(sCommand11SetTestMode);
    trace.info(sParam11OFF2A3B);
    trace.info(sCommand12SetIndexForTestMode);
    trace.info(sParam1TheIndex);
    trace.info(sCommand13SwitchBackgroundTuner);
    trace.info(sParam11OFFDiagMode2ON);
    trace.info(sCommand14SetFrequencyOfTunerWorks);
    trace.info(sParam1TheFerquency);
    trace.info(sParam2TheTuner);
    trace.info(sCommand15PrintFMStationList);
    trace.info(sCommand16PrintMWStationList);
    trace.info(sCommand17PrintLWStationList);
    trace.info(sCommand18SelectStationHD);
    trace.info(sParam1Frequency);
    trace.info(sParam2PI);
}

void CAMFMTunerPresCtrl::processTunerEvent(const CHBUpdateEvent &event)
{
    CHBTrace trace(&traceTunerEvent);
    switch (event.id) {
    case 0xc0000001:
        processSeekProcessing();
        break;
    case 0xc0000002:
        processAutostoreProcessing();
        break;
    case 0xc0000004:
        processAFStatus();
        break;
    case 0xc000000e:
        processAnnouncementStatus();
        break;
    case 0xc0000005:
        processSwitchAnnouncementStatus();
        break;
    case 0xc0000007:
        processFMStationList();
        break;
    case 0xc0000013:
        processAMStationList();
        break;
    case 0xc000000a:
        processWavebandInfo();
        break;
    case 0xc0000006:
        processAnnouncementSwitch();
        break;
    case 0xc000000c:
        processREGStatus();
        break;
    case 0xc000000d:
        processRadioText();
        break;
    case 0xc0000000:
        processActiveStation();
        break;
    case 0xc0000011:
        processTPStatus();
        break;
    case 0xc0000009:
        processDeviceState();
        break;
    case 0xc0000014:
        processOccupationState();
        break;
    }
}

void CAMFMTunerPresCtrl::storeStationLists()
{
    CHBTrace trace(&traceStoreStationLists);
    if (m_fmListReceived == 1) {
        CHBBinData data(1600);
        CSPHAMFMTunerStub *stub = this;
        m_fmListStored = 1;
        storeFMStations(stub->fmStations, data);
        m_persistency->requestStoreData(persistencyClient(this), CHBString(m_persistencyName), PERSISTENCY_FM_LIST,
                                        CInterfaceVersion(2, 0), data, 1, 3);
        trace.info(sStoreFMStationLists);
        dumpStream(data);
    }
    if (m_mwListReceived == 1) {
        CHBBinData data(160);
        m_mwListStored = 1;
        storeFrequencies(mwStations, data);
        m_persistency->requestStoreData(persistencyClient(this), CHBString(m_persistencyName), PERSISTENCY_MW_LIST,
                                        CInterfaceVersion(1, 0), data, 1, 3);
        trace.info(sStoreMWStationLists);
        dumpStream(data);
    }
    if (m_lwListReceived == 1) {
        CHBBinData data(160);
        m_lwListStored = 1;
        storeFrequencies(lwStations, data);
        m_persistency->requestStoreData(persistencyClient(this), CHBString(m_persistencyName), PERSISTENCY_LW_LIST,
                                        CInterfaceVersion(1, 0), data, 1, 3);
        trace.info(sStoreLWStationLists);
        dumpStream(data);
    }
    if (m_fmListStored == 0 && m_mwListStored == 0 && m_lwListStored == 0)
        responseStoreGeneralData(CHBString(m_persistencyName));
}

void CAMFMTunerPresCtrl::responseLoadData(const signed char &key, const CInterfaceVersion &version,
                                          const CHBBinData &data)
{
    CHBTrace trace(&traceLoadData);
    if ((key == PERSISTENCY_FM_LIST && version == CInterfaceVersion(2, 0) && m_fmListLoaded == 0) != 0) {
        trace.info(sLoadFMStationList);
        dumpStream(data);
        m_fmListLoaded = 1;
        if (m_fmListReceived == 0) {
            CSPHAMFMTunerStub *stub = this;
            loadFMStations(stub->fmStations, data);
            stub->notifyChanged(0xc0000002);
            printStationList();
        }
    } else if ((key == PERSISTENCY_MW_LIST && version == CInterfaceVersion(1, 0) && m_mwListLoaded == 0) != 0) {
        trace.info(sLoadMWStationList);
        dumpStream(data);
        m_mwListLoaded = 1;
        if (m_mwListReceived == 0) {
            CSPHAMFMTunerStub *stub = this;
            loadFrequencies(stub->mwStations, data);
            printStationList(WAVEBAND_MW);
            stub->notifyChanged(0xc0000008);
        }
    } else if ((key == PERSISTENCY_LW_LIST && version == CInterfaceVersion(1, 0) && m_lwListLoaded == 0) != 0) {
        trace.info(sLoadLWStationList);
        dumpStream(data);
        m_lwListLoaded = 1;
        if (m_lwListReceived == 0) {
            CSPHAMFMTunerStub *stub = this;
            loadFrequencies(stub->lwStations, data);
            printStationList(WAVEBAND_LW);
            stub->notifyChanged(0xc0000009);
        }
    }
}
