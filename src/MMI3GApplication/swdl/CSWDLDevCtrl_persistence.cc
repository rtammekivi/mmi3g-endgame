/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiLoadClients __asm__("d_09ce32c4");
extern const CHBTraceInfo tiPersistenceString __asm__("d_09ce31f8");
extern const CSwdlString dvdClientName __asm__("d_09ce4e1c");

extern const char sIgnoreTel[] __asm__("s_095a9078");
extern const char sIT[] __asm__("s_095a9084");
extern const char sIgnoreBths[] __asm__("s_095a9088");
extern const char sBTHS[] __asm__("s_095a9094");
extern const char sIgnoreGps[] __asm__("s_095a909c");
extern const char sMuGPS[] __asm__("s_095a90a8");
extern const char sIgnoreIoc[] __asm__("s_095a90b0");
extern const char sMuIOC[] __asm__("s_095a90bc");
extern const char sIgnoreInic[] __asm__("s_095a90c4");
extern const char sMuINIC[] __asm__("s_095a90d0");
extern const char sIgnoreDu[] __asm__("s_095a90d8");
extern const char sDU9[] __asm__("s_095a90e4");
extern const char sDUA[] __asm__("s_095a90e8");
extern const char sIgnoreMainU[] __asm__("s_095a90ec");
extern const char sMU93[] __asm__("s_095a90f8");
extern const char sMU94[] __asm__("s_095a9100");
extern const char sIgnoreDvd[] __asm__("s_095a9108");
extern const char sDVDDriverExistsSWDLDVDClientIsLoaded[] __asm__("s_095a9114");
extern const char sDVDDriverDoesNotExistNoSWDLDVDClientLoaded[] __asm__("s_095a9144");
extern const char sStoppingTimerAndNotificationOnPersistence[] __asm__("s_095a917c");
extern const char sDUFrontSwVersion[] __asm__("s_095a9268");
extern const char sDUFrontSwVersionIsIgnoredRetry[] __asm__("s_095a9284");
extern const char sDULeftSwVersion[] __asm__("s_095a92b0");
extern const char sDULeftSwVersionIsIgnoredRetry[] __asm__("s_095a92cc");
extern const char sDURightSwVersion[] __asm__("s_095a92f8");
extern const char sDURightSwVersionIsIgnoredRetry[] __asm__("s_095a9314");
extern const char sText10e[] __asm__("s_095a9340");
extern const char sDUFrontNotConnected[] __asm__("s_095a9348");
extern const char sDUFrontConnectedHwIndex[] __asm__("s_095a9360");
extern const char sText9d[] __asm__("s_095a9384");
extern const char sDULeftNotConnected[] __asm__("s_095a9388");
extern const char sDULeftConnectedHwIndex[] __asm__("s_095a93a0");
extern const char sDURightNotConnected[] __asm__("s_095a93c0");
extern const char sDURightConnectedHwIndex[] __asm__("s_095a93d8");
extern const char sDUGotAllNeededInfo2[] __asm__("s_095a93fc");

extern "C" int sscanf(const char *s, const char *format, ...);

static inline bool isReceived(unsigned received, int bit)
{
    return (received >> bit) & 1;
}

void CSWDLDevCtrl::loadClients()
{
    CHBTrace trace(&tiLoadClients);
    if (checkLoadClient(CSwdlString(sIgnoreTel), 1, CSwdlString(sIT))) {
        m_telephoneClient.load();
        m_loadedClients |= 1;
    }
    if (checkLoadClient(CSwdlString(sIgnoreBths), 128, CSwdlString(sBTHS))) {
        loadBluetoothClient();
        m_loadedClients |= 128;
    }
    if (isReceived(m_received, RECEIVED_DISPLAY_UNITS)) {
        if (checkLoadClient(CSwdlString(sIgnoreGps), 32, CSwdlString(sMuGPS))) {
            m_gpsClient.load();
            m_loadedClients |= 32;
        }
        if (isReceived(m_received, RECEIVED_HARDWARE_INFO)) {
            if (checkLoadClient(CSwdlString(sIgnoreIoc), 8, CSwdlString(sMuIOC))) {
                m_iocClient.load();
                m_loadedClients |= 8;
            }
        }
        if (isReceived(m_received, RECEIVED_MOST_STATE)) {
            if (checkLoadClient(CSwdlString(sIgnoreInic), 2, CSwdlString(sMuINIC))) {
                m_inicClient.load();
                m_loadedClients |= 2;
            }
        }
        if (isReceived(m_received, RECEIVED_CONNECTIONS)) {
            if ((checkLoadClient(CSwdlString(sIgnoreDu), 16, CSwdlString(sDU9)) ||
                 checkLoadClient(CSwdlString(sIgnoreDu), 16, CSwdlString(sDUA))) != 0) {
                m_displayUnitClient.load();
                m_loadedClients |= 16;
            }
        }
        if ((checkLoadClient(CSwdlString(sIgnoreMainU), 4, CSwdlString(sMU93)) ||
             checkLoadClient(CSwdlString(sIgnoreMainU), 4, CSwdlString(sMU94))) != 0) {
            m_mainUnitClient.load();
            m_loadedClients |= 4;
        }
        if (checkLoadClient(CSwdlString(sIgnoreDvd), 64, dvdClientName)) {
            if (dataContainer->hasDvdDriver()) {
                m_dvdClient.load();
                m_loadedClients |= 64;
                trace.info(sDVDDriverExistsSWDLDVDClientIsLoaded);
            } else {
                trace.info(sDVDDriverDoesNotExistNoSWDLDVDClientLoaded);
            }
        }
        if (m_phase > 1 && !m_importStarted) {
            m_reconnects = 1;
            m_retryTimer.start(1000, 1);
        }
    }
    if (isReceived(m_received, RECEIVED_DISPLAY_UNITS) && isReceived(m_received, RECEIVED_HARDWARE_INFO) &&
        isReceived(m_received, RECEIVED_BOLO_MODE)) {
        if (dataContainer->isBoloModeActive() ||
            (isReceived(m_received, RECEIVED_CONNECTIONS) && isReceived(m_received, RECEIVED_MOST_STATE) &&
             isReceived(m_received, RECEIVED_REGION))) {
            trace.info(sStoppingTimerAndNotificationOnPersistence);
            notifyPersistence(false);
            m_startupTimer.stop();
        }
    }
}

void CSWDLDevCtrl::onPersistenceString(int instance, long long key, const CHBString &value, const int &error)
{
    CHBTrace trace(&tiPersistenceString);
    CHBString text = value.left(4);
    if (instance == 3 && error == 0) {
        if (key == 0x103f1) {
            int version = 0;
            if (parseVersion(text, version)) {
                if (trace.isEnabled(64))
                    trace.debug(sDUFrontSwVersion, version, text.c_str());
                dataContainer->setDisplayUnitVersion(version, 1);
                m_displayUnits.m_value &= ~4;
            } else {
                trace.warning(sDUFrontSwVersionIsIgnoredRetry, text.c_str());
            }
        } else if (key == 0x103f3) {
            int version = 0;
            if (parseVersion(text, version)) {
                if (trace.isEnabled(64))
                    trace.debug(sDULeftSwVersion, version, text.c_str());
                dataContainer->setDisplayUnitVersion(version, 2);
                m_displayUnits.m_value &= ~32;
            } else {
                trace.warning(sDULeftSwVersionIsIgnoredRetry, text.c_str());
            }
        } else if (key == 0x103f2) {
            int version = 0;
            if (parseVersion(text, version)) {
                if (trace.isEnabled(64))
                    trace.debug(sDURightSwVersion, version, text.c_str());
                dataContainer->setDisplayUnitVersion(version, 4);
                m_displayUnits.m_value &= ~256;
            } else {
                trace.warning(sDURightSwVersionIsIgnoredRetry, text.c_str());
            }
        } else if (key == 0x10400) {
            m_displayUnits.m_flags.m_frontConnected = false;
            m_displayUnits.m_flags.m_1 = false;
            if (value == sText10e) {
                trace.info(sDUFrontNotConnected);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sDUFrontConnectedHwIndex, value.c_str());
                m_displayUnits.m_value |= 5;
                dataContainer->setDisplayUnitIndex(CSwdlString(value.left(4)), 1);
                int hardware = 0;
                sscanf(value.mid(2).c_str(), sText9d, &hardware);
                dataContainer->setDisplayUnitHardware(hardware, 1);
                reportActiveDevices();
            }
            connectToDisplayUnits();
        } else if (key == 0x10402) {
            m_displayUnits.m_flags.m_leftConnected = false;
            m_displayUnits.m_flags.m_4 = false;
            if (value == sText10e) {
                trace.info(sDULeftNotConnected);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sDULeftConnectedHwIndex, value.c_str());
                m_displayUnits.m_value |= 40;
                dataContainer->setDisplayUnitIndex(CSwdlString(value.left(4)), 2);
                int hardware = 0;
                sscanf(value.mid(2).c_str(), sText9d, &hardware);
                dataContainer->setDisplayUnitHardware(hardware, 2);
                reportActiveDevices();
            }
            connectToDisplayUnits();
        } else if (key == 0x10401) {
            m_displayUnits.m_flags.m_rightConnected = false;
            m_displayUnits.m_flags.m_7 = false;
            if (value == sText10e) {
                trace.info(sDURightNotConnected);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sDURightConnectedHwIndex, value.c_str());
                m_displayUnits.m_value |= 320;
                dataContainer->setDisplayUnitIndex(CSwdlString(value.left(4)), 4);
                int hardware = 0;
                sscanf(value.mid(2).c_str(), sText9d, &hardware);
                dataContainer->setDisplayUnitHardware(hardware, 4);
                reportActiveDevices();
            }
            connectToDisplayUnits();
        }
        if (dataContainer->connectedDisplayUnits() && m_displayUnits.m_value == 0) {
            trace.info(sDUGotAllNeededInfo2);
            m_received |= 1 << RECEIVED_CONNECTIONS;
            loadClients();
        }
    }
}
