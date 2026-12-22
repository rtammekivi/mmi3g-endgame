/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiDisplayUnits __asm__("d_09ce31d4");
extern const CHBTraceInfo tiSystemInfo __asm__("d_09ce31c8");
extern const CHBTraceInfo tiRegionCode __asm__("d_09ce31ec");
extern const CHBTraceInfo tiCheckLoadClient __asm__("d_09ce3354");
extern const CHBTraceInfo tiSaveConfiguration __asm__("d_09ce330c");
extern const CHBTraceInfo tiWaitForDevices __asm__("d_09ce3234");
extern const CHBTraceInfo tiReadUpdateFile __asm__("d_09ce3210");
extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");
extern unsigned clientMask __asm__("d_09a38434");

extern const char sEtcVersionMainUnitVersionTxt[] __asm__("s_095a8ee4");
extern const char sVersion[] __asm__("s_095a8f08");
extern const char sEquals[] __asm__("s_095a8f10");
extern const char sBackslash[] __asm__("s_095a8f70");
extern const char sOpen[] __asm__("s_095a8f74");
extern const char sClose[] __asm__("s_095a8f78");
extern const char sNeedMuIocBoloMode[] __asm__("s_095a8f7c");
extern const char sTrue[] __asm__("s_095a8f90");
extern const char sConnectToDUFront[] __asm__("s_095a8f98");
extern const char sConnectToDULeft[] __asm__("s_095a8fac");
extern const char sConnectToDURight[] __asm__("s_095a8fc0");
extern const char sCSWDLDevCtrlHBREGIONCODE[] __asm__("s_095a8fd4");
extern const char sRegion[] __asm__("s_095a8ff0");
extern const char sCSwdlDevCtrlCpp[] __asm__("s_095a8e20");
extern const char sUnknownRegionCode[] __asm__("s_095a8ffc");
extern const char sHBpersistenceSWDL[] __asm__("s_095a9040");
extern const char sCheckLoadClient[] __asm__("s_095a9058");
extern const char sTODO[] __asm__("s_095a950c");
extern const char sRequestSaveCurrentConfigRejectedSWDLIsRunnin[] __asm__("s_095a9f04");
extern const char sImportFailed[] __asm__("s_095a98c0");
extern const char sErrorImportFailedSWDLWillStop[] __asm__("s_095a98d4");
extern const char sText0[] __asm__("s_095a9218");
extern const char sPleaseWait[] __asm__("s_095a98fc");
extern const char sSWDLWillContinueSoon[] __asm__("s_095a9908");
extern const char sReconnectToNecessaryDevicesFailed[] __asm__("s_095a9924");
extern const char sErrorReconnectToDevicesFailedSWDLWillStop[] __asm__("s_095a9950");
extern const char sSlash[] __asm__("s_095a8e78");
extern const char sUpdateTxtIsEmpty[] __asm__("s_095a9b94");
extern const char sErrorUpdateTxtIsEmptySWDLWillStop[] __asm__("s_095a9bac");
extern const char sUseDSIv2True[] __asm__("s_095a9bd8");

static inline bool isMissing(unsigned received, int bit)
{
    return !((received >> bit) & 1);
}

struct CSwdlMessageBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();

    int m_4[4];
};

struct CSwdlMessageData {
    void set(int attribute, const int &value)
    {
        int flag;
        m_attribute = attribute;
        if (value)
            flag = 1;
        else
            flag = 0;
        m_value = flag;
    }

    int m_0;
    int m_attribute;
    int m_value;
};

struct CSwdlSaveMessage : CSwdlMessageBase, CSwdlMessageData {
};

CSwdlSaveMessage *createSaveMessage() __asm__("FUN_0862c7e0");
CSwdlString readMainUnitVersion() __asm__("FUN_08623cd8");

CSwdlString readMainUnitVersion()
{
    CSwdlString version;
    CSwdlInputFile file;
    if (file.open(CSwdlString(sEtcVersionMainUnitVersionTxt), 0, 1)) {
        CSwdlString line;
        while (file.readLine(line)) {
            int pos = -1;
            if ((line.contains(CSwdlString(sVersion), 0) && (pos = line.indexOf(CSwdlString(sEquals), 0)) != -1) != 0) {
                version = line.mid(pos + 1);
                version = version.trimmed();
                break;
            }
        }
    }
    return version;
}

int CSWDLDevCtrl::needsBoloMode(const CHBString &device)
{
    CHBStringIterator end = device.find(CHBString(sBackslash));
    CHBString name = device.left(end);
    CASWDLIniFile *file = dataContainer->metaInfoFile();
    CSwdlString value = file->value(CSwdlString(sOpen) + CSwdlString(name.c_str()) + CSwdlString(sClose),
                                    CSwdlString(sNeedMuIocBoloMode));
    return value == sTrue;
}

void CSWDLDevCtrl::connectToDisplayUnits()
{
    CHBTrace trace(&tiDisplayUnits);
    if (m_displayUnits.m_value == 0xffff)
        m_displayUnits.m_value = 3730;
    if (m_displayUnits.m_flags.m_frontConnected) {
        trace.info(sConnectToDUFront);
        CSPHPersistenceClient::requestReadBuffer(3, 0x10400);
    } else if (m_displayUnits.m_flags.m_leftConnected) {
        trace.info(sConnectToDULeft);
        CSPHPersistenceClient::requestReadBuffer(3, 0x10402);
    } else if (m_displayUnits.m_flags.m_rightConnected) {
        trace.info(sConnectToDURight);
        CSPHPersistenceClient::requestReadBuffer(3, 0x10401);
    }
}

void CSWDLDevCtrl::requestSystemInfo()
{
    CHBTrace trace(&tiSystemInfo);
    if (isMissing(m_received, RECEIVED_DISPLAY_UNITS))
        CSPHPersistenceClient::requestReadString(3, 18);
    if (isMissing(m_received, RECEIVED_HARDWARE_INFO)) {
        CSPHPersistenceClient::requestReadString(3, 16);
        CSPHPersistenceClient::requestReadString(3, 17);
    }
    if (isMissing(m_received, RECEIVED_CONNECTIONS)) {
        connectToDisplayUnits();
        CSwdlDisplayUnitMask units;
        units.m_value = dataContainer->connectedDisplayUnits();
        if (units.m_value) {
            if (units.m_present.m_front) {
                if (m_displayUnits.m_flags.m_frontVersion)
                    CSPHPersistenceClient::requestReadString(3, 0x10007);
                if (m_displayUnits.m_flags.m_frontIndex)
                    CSPHPersistenceClient::requestReadBuffer(3, 0x103f1);
            }
            if (units.m_present.m_left) {
                if (m_displayUnits.m_flags.m_leftVersion)
                    CSPHPersistenceClient::requestReadString(3, 0x10009);
                if (m_displayUnits.m_flags.m_leftIndex)
                    CSPHPersistenceClient::requestReadBuffer(3, 0x103f3);
            }
            if (units.m_present.m_right) {
                if (m_displayUnits.m_flags.m_rightVersion)
                    CSPHPersistenceClient::requestReadString(3, 0x10008);
                if (m_displayUnits.m_flags.m_rightIndex)
                    CSPHPersistenceClient::requestReadBuffer(3, 0x103f2);
            }
        }
    }
    if (isMissing(m_received, RECEIVED_MOST_STATE)) {
        if (!m_mostTimer.isRunning())
            m_mostTimer.start(30000, 1);
        CSPHPersistenceClient::requestReadString(3, 32);
    }
    if (isMissing(m_received, RECEIVED_REGION)) {
        trace.info(sCSWDLDevCtrlHBREGIONCODE);
        CSPHPersistenceClient::requestReadInt(3, 0x11000f);
    }
}

void CSWDLDevCtrl::onRegionCode(int instance, long long key, int region, const int &error)
{
    CHBTrace trace(&tiRegionCode);
    int valid = instance == 3 && error == 0 && key == 0x11000f;
    if (valid) {
        trace.info(sRegion, region);
        int code;
        bool known = true;
        if (region == 0) {
            code = 1;
        } else if (region == 1) {
            code = 8;
        } else if (region == 2) {
            code = 2;
        } else if (region == 3) {
            code = 4;
        } else if (region == 4) {
            code = 3;
        } else if (region == 5) {
            code = 7;
        } else {
            hbAssert(1837, sCSwdlDevCtrlCpp);
            trace.error(sUnknownRegionCode, region);
            known = false;
        }
        if (known) {
            m_received |= 1 << RECEIVED_REGION;
            dataContainer->variant()->setRegion(code);
            m_regionTimer.start(120000, 1);
        }
    }
}

int CSWDLDevCtrl::checkLoadClient(const CSwdlString &file, unsigned client, const CSwdlString &name)
{
    CHBTrace trace(&tiCheckLoadClient);
    CSwdlInputFile disabled;
    int notLoaded = (m_loadedClients & client) == 0;
    int isDisabled = disabled.exists(CSwdlString(sHBpersistenceSWDL) + file, 0);
    int supported = isClientSupported(name);
    int enabled = clientMask == 0xffff || client == (clientMask & client);
    if (trace.isEnabled(64))
        trace.debug(sCheckLoadClient, name.c_str(), notLoaded, isDisabled, supported, enabled);
    int result = 0;
    if (notLoaded) {
        if (!isDisabled) {
            if (supported) {
                if (enabled)
                    result = 1;
            }
        }
    }
    return result;
}

int CSWDLDevCtrl::isDevicePending()
{
    for (unsigned short i = 0; i < m_lines.count(); i++) {
        const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
        if (line.at(0) == '[') {
            CHBStringIterator end = line.find(CHBString(sTODO));
            if (end != line.end()) {
                CHBString section = line.left(end);
                if (needsBoloMode(section.mid(section.length() - 1)))
                    return 1;
            }
        }
    }
    return 0;
}

int CSWDLDevCtrl::isBoloDevicePending()
{
    for (unsigned short i = 0; i < m_lines.count(); i++) {
        const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
        if (line.at(0) == '[') {
            CHBStringIterator end = line.find(CHBString(sTODO));
            if (end != line.end()) {
                CHBString section = line.left(end);
                int pending = needsBoloMode(section.mid(section.length() - 1)) ^ 1;
                if (pending)
                    return 1;
            }
        }
    }
    return 0;
}

void CSWDLDevCtrl::requestSaveCurrentConfiguration(const int &medium)
{
    CHBTrace trace(&tiSaveConfiguration);
    CSPSwdlDevCtrlDebug::requestSaveCurrentConfiguration(medium);
    if (dataContainer->downloadMode() == 2 || dataContainer->downloadMode() == 3) {
        CSwdlString text(sRequestSaveCurrentConfigRejectedSWDLIsRunnin);
        trace.error(text.c_str());
        dataContainer->setLastError(text);
        CSPSwdlDevCtrlDebug::responseSaveCurrentConfiguration(0);
    } else {
        int result = dataContainer->saveCurrentConfiguration(medium);
        CSPSwdlDevCtrlDebug::responseSaveCurrentConfiguration(result);
        CSwdlSaveMessage *message = createSaveMessage();
        message->set(38, result);
        message->send();
    }
}

void CSWDLDevCtrl::waitForDevices()
{
    CHBTrace trace(&tiWaitForDevices);
    if (areDevicesConnected() && m_reconnects > 1) {
        m_importStarted = 1;
        m_retryTimer.stop();
        m_reconnects = 0;
        if (!m_reader.import(m_lines)) {
            trace.error(sImportFailed);
            reportError(sErrorImportFailedSWDLWillStop);
        } else {
            m_errorText = sText0;
            m_reader.start(m_reader.path(), 0);
        }
    } else {
        responseUpdateDlError(sPleaseWait, 0, 255, sSWDLWillContinueSoon, 0);
        m_reconnects++;
        if (m_reconnects > 1) {
            if (m_reconnects <= 109) {
                m_retryTimer.start(500, 1);
            } else {
                trace.error(sReconnectToNecessaryDevicesFailed);
                reportError(sErrorReconnectToDevicesFailedSWDLWillStop);
            }
        }
    }
}

void CSWDLDevCtrl::readUpdateFile()
{
    CHBTrace trace(&tiReadUpdateFile);
    m_lines.clear();
    m_lines.squeeze();
    CSwdlInputFile file;
    if (file.open(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName), 1, 1)) {
        CSwdlString line;
        while (file.readLine(line))
            m_lines.append(line.string());
        file.close();
        if (m_lines.count() == 0) {
            trace.error(sUpdateTxtIsEmpty);
            reportError(sErrorUpdateTxtIsEmptySWDLWillStop);
        }
        bool useOldInterface = false;
        for (int i = 0; i < m_lines.count(); i++) {
            if (m_lines[i] == sUseDSIv2True) {
                useOldInterface = true;
                break;
            }
        }
        if (useOldInterface) {
            m_lines.clear();
            m_lines.squeeze();
            m_importedFile = 0;
            m_reader.setSource(0);
            return;
        }
        m_importedFile = 1;
        m_reader.setSource(1);
        if (m_phase <= 1)
            setDmState(1);
    }
}

int CSWDLDevCtrl::determinePhase()
{
    CSwdlInputFile file;
    if (file.exists(CSwdlString((swdlDirectory + CHBString(sSlash) + updateFileName).c_str()), 0)) {
        createPresentationControls();
        readUpdateFile();
        if (!m_importedFile)
            return 1;
        if (isBoloDevicePending())
            return 2;
        if (isDevicePending())
            return 3;
        return 4;
    }
    m_timer4ec.start(15000, 1);
    return 1;
}
