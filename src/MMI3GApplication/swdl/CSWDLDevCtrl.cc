/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlRequestGuardC1ERK9CHBString=0x0862383c _ZN17CSwdlRequestGuardD1Ev=0x08623850 sscanf=0x0804b4d8 strcpy=0x08048cd0 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiTrace __asm__("d_09ce3378");
extern const CHBTraceInfo tiRequestSetDlServer __asm__("d_09ce32d0");
extern const CHBTraceInfo tiRequestSetDownloadMode __asm__("d_09ce3360");
extern const CHBTraceInfo tiResumeDownload __asm__("d_09ce327c");
extern const CHBTraceInfo tiMostNetworkState __asm__("d_09ce321c");
extern const CHBTraceInfo tiBoloMode __asm__("d_09ce32b8");

extern const char sSWDLREBOOTIsIssuedViaSI[] __asm__("s_095a8f28");
extern const char sSWDLREBOOTIsIssuedViaSI2[] __asm__("s_095a8f4c");
extern const char sText0[] __asm__("s_095a9218");
extern const char sCSwdlDevCtrlCpp[] __asm__("s_095a8e20");
extern const char sUnsigned[] __asm__("s_095a9264");
extern const char sRequestSetDlServer[] __asm__("s_095a9430");
extern const char sRequestSetDownloadMode[] __asm__("s_095a8e7c");
extern const char sRequestSetSWDLMode[] __asm__("s_095a8e94");
extern const char sSkippedRequestSetSWDLModeUserSwdl[] __asm__("s_095a8eb0");
extern const char sNotInit[] __asm__("s_095a9444");
extern const char sUnknown[] __asm__("s_095a9450");
extern const char sResumeDownloadPhase[] __asm__("s_095a9e38");
extern const char s1[] __asm__("s_095a99f8");
extern const char sMostNetworkStateNOTREADY[] __asm__("s_095a91e0");
extern const char sMostNetworkState[] __asm__("s_095a9204");
extern const char sBolomodeIsActive[] __asm__("s_095a9014");
extern const char sBolomodeIsNOTActive[] __asm__("s_095a9028");
extern const char sCloseEquals[] __asm__("s_095a97fc");
extern const char sTODO[] __asm__("s_095a950c");

extern "C" int sscanf(const char *s, const char *fmt, ...);
extern "C" char *strcpy(char *to, const char *from);
extern const CSwdlDeviceName dvdName __asm__("d_09ce4d08");
extern const CSwdlDeviceName usbName __asm__("d_09ce4e1c");
extern const CSwdlDeviceName sdName __asm__("d_09ce4c08");
int hbPrintf(const char *fmt, ...) __asm__("FUN_08048fc4");
void hbSleep(int ms) __asm__("FUN_08080784");
bool parseDeviceId(void *, const CHBString &name, unsigned &value) __asm__("FUN_08625854");

void CSWDLDevCtrl::requestReboot(const int &reason)
{
    CHBTrace trace(&tiTrace);
    CSPSwdlDevCtrlDebug::traceReboot(reason);
    for (int i = 0; i < 5; i++) {
        trace.warning(sSWDLREBOOTIsIssuedViaSI);
        hbPrintf(sSWDLREBOOTIsIssuedViaSI2);
    }
    hbSleep(2000);
    CSPHOnOffClient::requestReboot(reason ? 1 : 5);
}

void CSWDLDevCtrl::retryReadMetaInfo(bool retry)
{
    if (retry && m_retries < 15 && m_phase > 1) {
        m_retries++;
        m_retryTimer.start(1000, 1);
    } else {
        m_retries = 0;
        setDmState(10);
    }
}

void CSWDLDevCtrl::notifyPersistence(bool enable)
{
    if (enable) {
        CSPHPersistenceClient::notify(0x80000003, 1);
        CSPHPersistenceClient::notify(0x80000005, 1);
        CSPHPersistenceClient::notify(0x80000001, 1);
    } else {
        CSPHPersistenceClient::notify(0x80000003, 0);
        CSPHPersistenceClient::notify(0x80000005, 0);
        CSPHPersistenceClient::notify(0x80000001, 0);
    }
}

void CSWDLDevCtrl::readMetaInfo()
{
    setDmState(9);
    if (!dataContainer->startReadMetaInfo())
        retryReadMetaInfo(false);
}

void CSWDLDevCtrl::fileSystemReady(bool ready)
{
    if (ready) {
        m_retries = 0;
        if (m_phase > 1)
            m_reader.setPath(CSwdlString(sText0));
        readMetaInfo();
    } else {
        retryReadMetaInfo(false);
    }
}

bool parseDeviceId(void *, const CHBString &name, unsigned &value)
{
    if (name.length() != 4)
        hbAssert(3000, sCSwdlDevCtrlCpp);
    char text[8];
    strcpy(text, name.c_str());
    value = 0;
    return sscanf(text + !(text[0] >= '0' && text[0] <= '9'), sUnsigned, &value) == 1;
}

void CSWDLDevCtrl::reportActiveDevices()
{
    int units = 0;
    if (!dataContainer->displayUnitIndex(1).isEmpty())
        units |= 1;
    if (!dataContainer->displayUnitIndex(2).isEmpty())
        units |= 2;
    if (!dataContainer->displayUnitIndex(4).isEmpty())
        units |= 4;
    dataContainer->setDisplayUnits(units);
}

void CSWDLDevCtrl::downloadStarted()
{
    if (m_phase > 1) {
        setDownloadState(4, false);
        CSPSwdlDevCtrlDebug::setDownloadMode(1);
        CSPSwdlDevCtrlDebug::setDownloadRunning(1);
    } else {
        CSPSwdlDevCtrlDebug::setDownloadMode(0);
    }
}

void CSWDLDevCtrl::processDownloadEvent(const CSwdlVersionEvent &event)
{
    switch (event.m_event.state()) {
    case 5:
        setDownloadState(2, false);
        break;
    case 6:
        setDownloadState(7, false);
        break;
    case 7:
        CSPSwdlDevCtrlDebug::setDownloadMode(1);
        break;
    case 8:
        CSPSwdlDevCtrlDebug::setDownloadMode(0);
        break;
    }
}

void CSWDLDevCtrl::requestSetDlServer(const CHBString &server)
{
    CHBTrace trace(&tiRequestSetDlServer);
    CSwdlRequestGuard guard(sRequestSetDlServer);
    CSPHSWDownloadStubDebug::requestSetDlServer(server);
    m_useServer = 1;
    m_importedFile = 1;
    m_reader.setSource(1);
    setDownloadState(2, false);
    CSPSwdlDevCtrlDebug::setDownloadMode(1);
    CSPSwdlDevCtrlDebug::setDownloadRunning(0);
    m_reader.setServer(server);
}

void CSWDLDevCtrl::requestSetDownloadMode(const int &mode)
{
    CHBTrace trace(&tiRequestSetDownloadMode);
    CSwdlRequestGuard guard(sRequestSetDownloadMode);
    CSPSwdlDevCtrlDebug::traceSetDownloadMode(mode);
    if (mode == 0 || !dataContainer->isUserSwdl()) {
        trace.info(sRequestSetSWDLMode, mode);
        CSPHOnOffClient::requestSetSWDLMode(mode);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sSkippedRequestSetSWDLModeUserSwdl, mode, dataContainer->isUserSwdl());
    }
    CSPSwdlDevCtrlDebug::setDownloadMode(mode);
}

CHBString CSWDLDevCtrl::deviceName(int device)
{
    if (device == 0)
        return CHBString(sNotInit);
    if (device == 1)
        return dataContainer->variant()->deviceName().toString();
    if (device == 2)
        return dataContainer->serverName().string();
    if (device == 3)
        return dataContainer->bluetoothName().string();
    if (device == 4)
        return dvdName.toString();
    if (device == 5)
        return usbName.toString();
    if (device == 6)
        return sdName.toString();
    hbAssert(3122, sCSwdlDevCtrlCpp);
    CHBString text;
    text.format(sUnknown, device);
    return text;
}

void CSWDLDevCtrl::resumeDownload()
{
    CHBTrace trace(&tiResumeDownload);
    trace.info(sResumeDownloadPhase, m_phase);
    dataContainer->reset(0);
    responseUpdateDlError(CHBString(s1), 0, 0, CHBString(sText0), 0);
    finishDownload();
}

void CSWDLDevCtrl::onMostNetworkState(const int &state, const int &validity)
{
    CHBTrace trace(&tiMostNetworkState);
    if (validity == 2) {
        if (state == 0) {
            trace.info(sMostNetworkStateNOTREADY, state);
            m_mostTimer.stop();
            dataContainer->setMostState(0);
            m_received |= 1 << RECEIVED_MOST_STATE;
            CSPHMostClient::notify(0xc0000000, 0);
        } else {
            trace.info(sMostNetworkState, state);
        }
    }
}

void CSWDLDevCtrl::onBoloMode(const int &mode, const int &validity)
{
    CHBTrace trace(&tiBoloMode);
    if (validity == 2) {
        if (mode) {
            trace.info(sBolomodeIsActive);
            m_mostTimer.stop();
            dataContainer->setMostState(0);
            m_received |= 1 << RECEIVED_MOST_STATE;
            CSPHMostClient::notify(0xc0000000, 0);
        } else {
            trace.info(sBolomodeIsNOTActive);
        }
        dataContainer->setBoloMode(mode);
        m_received |= 1 << RECEIVED_BOLO_MODE;
        CSPHOnOffClient::notify(0xc0000008, 0);
        notifyPersistence(true);
        m_startupTimer.start(2000, -1);
        requestSystemInfo();
    }
}

void CSWDLDevCtrl::selectConfiguredFiles()
{
    CHBString pattern;
    if (m_phase == 4)
        pattern = sCloseEquals;
    else
        pattern = sTODO;
    for (unsigned short i = 0; i < m_lines.count(); i++) {
        CHBString &line = m_lines[i];
        if (line.at(0) == '[') {
            CHBStringIterator found = line.find(pattern);
            if (found != line.end())
                setSelectionForFile(line);
        }
    }
}
