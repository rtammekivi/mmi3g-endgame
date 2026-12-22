#ifndef CENGINEERINGACCESS_H
#define CENGINEERINGACCESS_H

#pragma interface

#include "CPersistencePresCtrl.h"

struct SEngineeringRequest {
    long long m_key;
    int m_type;
};

class CEngineeringRequestList {
public:
    void append(const long long &token, const SEngineeringRequest &request) __asm__("FUN_08921e70");
    int find(const long long &token) __asm__("FUN_08921b6c");
    SEngineeringRequest &at(int index) __asm__("FUN_089219bc");
    void remove(int first, int last) __asm__("FUN_08922194");

    int m_0[10];
};

class CEngineeringAccess {
public:
    CEngineeringAccess();
    CEngineeringAccess(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccess();
    virtual void clearNotification();
    virtual void requestWriteInt(const long long &key, const int &value);
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestWriteString(const long long &key, const CHBString &text);
    virtual void requestReadString(const long long &key);
    virtual void requestWriteArray(const long long &key, const CPersistenceIntArray &data);
    virtual void requestReadArray(const long long &key);
    void respondReadInt(const long long &key) __asm__("FUN_089535f0");
    void respondError(long long token) __asm__("FUN_08953fe0");
    void respondDisconnected(long long token) __asm__("FUN_08954068");
    void respondTimeout(long long token) __asm__("FUN_0895407c");
    void respondOffline(long long token) __asm__("FUN_08953f58");
    void respondReadString(const long long &key) __asm__("FUN_089536f4");

    CSPHPersistenceStub *m_stub;
    CEngineeringRequestList m_requests;
    SEngineeringRequest m_request;
    int m_value;
    int m_result;
    long long m_token;
    int m_intResult;
    int m_50[5];
};

struct SEngineeringEvent {
    int m_0[5];
    int m_proxy;
    int m_type;
    unsigned m_code;
};

static inline long long eventToken(int proxy, const unsigned &code)
{
    return ((long long)proxy << 32) + code;
}

class CEngineeringListener {
public:
    CEngineeringListener();
    virtual ~CEngineeringListener();
    virtual void processEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CSerialTestState {
public:
    const int &value() const { return m_value; }
    const int &status() const { return m_status; }

    int m_0[25];
    int m_value;
    int m_status;
};

class CSerialTest : public CSerialTestState {
public:
    void start() __asm__("FUN_085f3678");
    void stop() __asm__("FUN_085f36a0");
    int requestResult(CEngineeringListener *listener) __asm__("FUN_085f36c8");
    void reset() __asm__("FUN_085f3710");
    void startIpodVersion() __asm__("FUN_085f3738");
    void startIpod() __asm__("FUN_085f3760");
};

class CEngineeringAccessSerialIfTest : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessSerialIfTest();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_089231b8");
    virtual void requestReadInt(const long long &key) __asm__("FUN_089233b4");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_08923608");

    CSerialTest *m_etc;
    CSerialTest *m_vics;
    CSerialTest *m_ipod;
};

class CFscsKey {
public:
    CFscsKey(const CFscsKey &other);
    ~CFscsKey();
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CFscsClient {
public:
    void resetHistory() __asm__("FUN_0872c130");
    int requestKey(CEngineeringListener *listener) __asm__("FUN_0872c158");
    int requestEntry(CEngineeringListener *listener, int index) __asm__("FUN_0872c1a0");

    const int &state() const { return m_state; }
    const int &stateStatus() const { return m_stateStatus; }

    int m_0[30];
    CPersistenceIntArray m_installed;
    CPersistenceIntArray m_rejected;
    int m_state;
    int m_9c[26];
    int m_installedStatus;
    int m_rejectedStatus;
    int m_10c[2];
    int m_stateStatus;
    int m_118[24];
    int m_keyStatus;
    int m_17c;
    int m_entryStatus;
    int m_184[36];
    CFscsKey m_key;
    int m_keyValid;
    int m_228;
    int m_entryState;
};

class CEngineeringAccessFscs : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessFscs();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08922694");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_08922938");
    void convert(const CPersistenceIntArray &entries, CPersistenceData &data) __asm__("FUN_089228a8");
    void processClient(const SEngineeringEvent &event) __asm__("FUN_08922b28");
    virtual void requestReadInt(const long long &key) __asm__("FUN_08922760");

    CFscsClient *m_client;
    int m_status;
    int m_index;
};

class CUsbDeviceListener : public CEngineeringListener {
public:
    CUsbDeviceListener();
    virtual ~CUsbDeviceListener();
};

class CUsbControlListener {
public:
    CUsbControlListener();
    virtual ~CUsbControlListener();
    virtual void processControlEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CUsbDevice {
public:
    CUsbDevice();
    void set(unsigned char port, unsigned char number)
    {
        m_port = port;
        m_number = number;
    }

    unsigned char m_port;
    unsigned char m_1;
    unsigned char m_number;
};

class CUsbDeviceInfo {
public:
    static CUsbDeviceInfo *getProxy(const char *name) __asm__("FUN_090826d4");
    void attach(unsigned event, CEngineeringListener *listener) __asm__("FUN_09082748");
    void request() __asm__("FUN_090827c4");
};

class CUsbDeviceControl {
public:
    static CUsbDeviceControl *getProxy(const char *name) __asm__("FUN_089bdbdc");
    void attach(unsigned event, CUsbControlListener *listener) __asm__("FUN_089bdcb0");
    const int &state() const { return m_state; }
    const int &status() const { return m_status; }

    int m_0[49];
    int m_state;
    int m_c8[3];
    int m_status;
};

class CEngineeringAccessUsb : public CEngineeringAccess, public CUsbDeviceListener, public CUsbControlListener {
public:
    CEngineeringAccessUsb(CSPHPersistenceStub *stub);
    virtual void processEvent(const SEngineeringEvent &event) __asm__("FUN_089260bc");
    virtual void processControlEvent(const SEngineeringEvent &event);
    void processDeviceInfo(const SEngineeringEvent &event) __asm__("FUN_089256c8");
    virtual ~CEngineeringAccessUsb();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892555c");
    virtual void requestReadString(const long long &key) __asm__("FUN_089252d4");
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08925028");

    void setHostState(int status, int state)
    {
        m_intResult = 1;
        if (status == 2) {
            if (state == 1)
                m_intResult = 2;
        }
    }

    CUsbDeviceInfo *m_deviceInfo;
    CUsbDeviceControl *m_deviceControl;
    CUsbDevice m_device;
    CUsbDevice m_previousDevice;
};

class CClusterDisplay {
public:
    void activateAmFm(int on) __asm__("FUN_091294dc");
    void activateCdc(int on) __asm__("FUN_09129510");
    void activateDvdc(int on) __asm__("FUN_09129544");
};

class CDriveControl {
public:
    const int &status() const { return m_status; }

    int m_0[27];
    int m_status;
    int m_70[19];
    int m_state;
};

class CEngineeringAccessMme : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessMme();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892e5a0");
    virtual void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_0892e72c");

    void processDriveControl(const SEngineeringEvent &event) __asm__("FUN_0892f084");
    CHBString driveStateText(const int &state) __asm__("FUN_0892efe8");

    int m_74[5];
    CDriveControl *m_driveControl;
    CClusterDisplay *m_cluster;
};

class CDabClient {
public:
    static CDabClient *getProxy(const char *name) __asm__("FUN_0916a458");
};

class CDabTuner {
public:
    static CDabTuner *getProxy(const char *name) __asm__("FUN_0916ebcc");
    void requestSeek(const int &direction) __asm__("FUN_0916ecbc");
    void setMonitoring(int on) __asm__("FUN_0916ed38");
    void setServiceMask(unsigned short mask) __asm__("FUN_0916ef88");
    const int &maskStatus() const { return m_maskStatus; }
    const unsigned short &mask() const { return m_mask; }

    int m_0[83];
    unsigned short m_mask;
    int m_150[8];
    int m_maskStatus;
};

class CDabListener : public CEngineeringListener {
public:
    CDabListener();
    virtual ~CDabListener();
};

class CDabTunerListener {
public:
    CDabTunerListener();
    virtual ~CDabTunerListener();
    virtual void processTunerEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CEngineeringAccessDab : public CEngineeringAccess, public CDabListener, public CDabTunerListener {
public:
    CEngineeringAccessDab(CSPHPersistenceStub *stub);
    virtual void setNotification() __asm__("FUN_0892bb04");
    virtual void processEvent(const SEngineeringEvent &event);
    virtual void processTunerEvent(const SEngineeringEvent &event);
    virtual ~CEngineeringAccessDab();
    virtual void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_0892c03c");

    int serviceEnabled(int key) __asm__("FUN_0892bf80");
    int setServiceEnabled(int key, int on) __asm__("FUN_0892c728");

    CDabClient *m_client;
    CDabTuner *m_tuner;
    int m_8c;
    int m_90;
    short m_service;
    unsigned short m_serviceMask;
};

class CTunerAnnouncementListener : public CEngineeringListener {
public:
    CTunerAnnouncementListener();
    virtual ~CTunerAnnouncementListener();
};

class CTunerAnnouncement {
public:
    static CTunerAnnouncement *getProxy(const char *name) __asm__("FUN_091bdb2c");
    void setMask(unsigned short mask) __asm__("FUN_091bdc48");
};

class CEngineeringAccessTunerAnnouncement : public CEngineeringAccess, public CTunerAnnouncementListener {
public:
    CEngineeringAccessTunerAnnouncement(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessTunerAnnouncement();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_0891f58c");
    virtual void requestReadInt(const long long &key) __asm__("FUN_0891f88c");
    virtual void setNotification() __asm__("FUN_0891f374");
    virtual void processEvent(const SEngineeringEvent &event);

    CTunerAnnouncement *m_tuner;
    unsigned short m_mask;
};

class CMlDeviceListener : public CEngineeringListener {
public:
    CMlDeviceListener();
    virtual ~CMlDeviceListener();
};

class CMlDeviceInfo {
public:
    static CMlDeviceInfo *getProxy(const char *name) __asm__("FUN_09081c18");
};

class CEngineeringAccessSd : public CEngineeringAccess, public CMlDeviceListener {
public:
    CEngineeringAccessSd(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessSd();
    virtual void setNotification() __asm__("FUN_08923b84");
    virtual void processEvent(const SEngineeringEvent &event);

    CMlDeviceInfo *m_deviceInfo;
    long long m_deviceId;
};

class CSdarsTuner {
public:
    const int &antennaStatus() const { return m_antennaStatus; }
    const int &status154() const { return m_154; }
    const int &status164() const { return m_164; }
    const bool &isCc() const { return m_cc; }
    const bool &isCd() const { return m_cd; }
    const bool &isDc() const { return m_dc; }
    const bool &is118() const { return m_118; }
    const bool &isAc() const { return m_ac; }

    int m_0[43];
    bool m_ac;
    char m_ad[31];
    bool m_cc;
    bool m_cd;
    char m_ce[14];
    bool m_dc;
    char m_dd[59];
    bool m_118;
    char m_119[47];
    int m_antennaStatus;
    int m_14c[2];
    int m_154;
    int m_158[3];
    int m_164;
};

class CEngineeringAccessSdars : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessSdars();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892aecc");

    int m_74[4];
    CSdarsTuner *m_tuner;
};

class CDvdClient {
public:
    void resetPassword() __asm__("FUN_09177ebc");
    void deleteParentalLevel() __asm__("FUN_09177ee4");
};

class CDvdTestListener {
public:
    virtual ~CDvdTestListener();

    int m_4[3];
};

class CDvdTestClient {
public:
    int start(CDvdTestListener *listener, unsigned short mode) __asm__("FUN_0908034c");
    int stop(CDvdTestListener *listener) __asm__("FUN_090803a4");
};

class CDvdDrive {
public:
    const int &driveError() const { return m_driveError; }
    const int &loaderState() const { return m_loaderState; }

public:
    int m_0[47];
    int m_loaderState;
    int m_c0[18];
    int m_driveError;
};

class CDvdPlayer {
public:
    void setRegionCode(unsigned char region, int stored) __asm__("FUN_09188d78");
    void deleteRegionCounter(int on) __asm__("FUN_09188db8");
    void resetMaxTemperature() __asm__("FUN_09188dec");
};

class CEngineeringDvdListener {
public:
    virtual ~CEngineeringDvdListener();

    int m_4[4];
};

class CEngineeringAccessDvd : public CEngineeringDvdListener, public CEngineeringAccess {
public:
    virtual ~CEngineeringAccessDvd();
    void writeString(const long long &key, const CHBString &text) __asm__("FUN_08927c90");

    void processEvent(const SEngineeringEvent &event) __asm__("FUN_08927e2c");
    void writeInt(const long long &key, const int &value) __asm__("FUN_08927834");

    int m_78[28];
    CDvdTestListener m_testListener;
    int m_f8[8];
    CDvdDrive *m_drive;
    int m_11c;
    CDvdPlayer *m_player;
    CDvdTestClient *m_testClient;
    CDvdClient *m_client;
    unsigned char m_flags;
};

struct SMostRegistryEntry {
    unsigned short m_0;
    unsigned short m_block;
    unsigned short m_address;
};

class CMostRegistry {
public:
    const SMostRegistryEntry &at(int index) const __asm__("FUN_08063eb0");
    const int &size() const { return m_count; }

    CMostRegistry(const CMostRegistry &other);
    ~CMostRegistry();

    int m_count;
    int m_4[7];
};

class CMostRegistryClient {
public:
    CMostRegistry registry() const { return m_registry; }
    const int &status() const { return m_status; }

    int m_0[83];
    CMostRegistry m_registry;
    int m_16c[24];
    int m_status;
};

class CMostAllocationTable {
public:
    CMostAllocationTable(const CMostAllocationTable &other);
    ~CMostAllocationTable();

    int m_0[6];
};

class CMostAllocationListener {
public:
    virtual ~CMostAllocationListener();
    virtual void processAllocationEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CMostAllocationClient {
public:
    const int &status() const { return m_status; }
    CMostAllocationTable table() const { return m_table; }
    const CMostAllocationTable &tableWith(int &status) const { status = m_status; return m_table; }
    int requestAllocationTable(CMostAllocationListener *listener, int first, int second) __asm__("FUN_08de7d90");

    int m_0[32];
    int m_status;
    int m_84[19];
    CMostAllocationTable m_table;
};

class CEngineeringAccessMost : public CEngineeringAccess, public CEngineeringListener, public CMostAllocationListener {
public:
    virtual ~CEngineeringAccessMost();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892a884");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_0892a488");
    void processAllocation(const SEngineeringEvent &event) __asm__("FUN_0892a2f8");
    void convertRegistry(const CMostRegistry &registry, int &value) __asm__("FUN_0892a6b8");
    void convertTable(const CMostAllocationTable &table, int &channels) __asm__("FUN_0892a24c");

    CMostRegistryClient *m_registryClient;
    CMostAllocationClient *m_allocationClient;
};

class CEngineeringAccessHmi : public CEngineeringAccess {
public:
    virtual ~CEngineeringAccessHmi();
    void processDiagnosis(const SEngineeringEvent &event) __asm__("FUN_08922218");
};

class CCradleClient {
public:
    const int &phoneState() const { return m_phoneState; }
    const int &phoneStatus() const { return m_phoneStatus; }
    const int &cradleState() const { return m_cradleState; }
    const int &cradleStatus() const { return m_cradleStatus; }
    const int &antennaState() const { return m_antennaState; }
    const int &antennaStatus() const { return m_antennaStatus; }
    const int &buttonState() const { return m_buttonState; }
    const int &buttonStatus() const { return m_buttonStatus; }

    int m_0[25];
    int m_phoneState;
    int m_cradleState;
    int m_antennaState;
    int m_buttonState;
    int m_74[5];
    int m_phoneStatus;
    int m_cradleStatus;
    int m_antennaStatus;
    int m_buttonStatus;
};

class CEngineeringAccessCradle : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessCradle();
    virtual void requestReadInt(const long long &key) __asm__("FUN_08929c0c");

    CCradleClient *m_client;
};

#endif
