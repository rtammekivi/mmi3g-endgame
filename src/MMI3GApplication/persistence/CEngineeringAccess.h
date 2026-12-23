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
    void remove(int index) __asm__("FUN_089256b0");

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
    void respondFailure(SEngineeringRequest request, int result) __asm__("FUN_08953db8");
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

    const int &sent() const { return m_sent; }
    const int &received() const { return m_received; }

    int m_0[25];
    int m_value;
    int m_status;
    int m_sentStatus;
    int m_receivedStatus;
    int m_sent;
    int m_received;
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
    CEngineeringAccessSerialIfTest(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessSerialIfTest();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_089231b8");
    virtual void requestReadInt(const long long &key) __asm__("FUN_089233b4");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_08923608");
    void processStatistics(const SEngineeringEvent &event) __asm__("FUN_08923730");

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
    CEngineeringAccessFscs(CSPHPersistenceStub *stub);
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

struct SVideoSource {
    unsigned char m_source;
    unsigned char m_active;
};

class CVideoSourceList {
public:
    const SVideoSource &at(int index) const __asm__("FUN_08926610");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    SVideoSource *m_data;
    SVideoSource m_default;
};

class CVideoInputTest {
public:
    const int &error() const { return m_error; }
    const int &signalStatus() const { return m_signalStatus; }
    const int &color() const { return m_color; }
    const int &frequency() const { return m_frequency; }

    int m_0[43];
    int m_error;
    int m_b0;
    int m_signalStatus;
    int m_color;
    int m_frequency;
};

class CEngineeringAccessVideo : public CEngineeringAccess, public CEngineeringListener {
public:
    CEngineeringAccessVideo(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessVideo();
    virtual void processEvent(const SEngineeringEvent &event) __asm__("FUN_089269bc");
    void selectedSource(const CVideoSourceList &sources, int &selected) __asm__("FUN_08926644");

    CVideoInputTest *m_inputTest;
    int m_78;
};

class CBluetoothSettingsListener : public CEngineeringListener {
public:
    CBluetoothSettingsListener();
    virtual ~CBluetoothSettingsListener();
};

class CBluetoothClientListener : public CEngineeringListener {
public:
    CBluetoothClientListener();
    virtual ~CBluetoothClientListener();
};

class CBluetoothSettings {
public:
    int storeActive(CBluetoothSettingsListener *listener, int active) __asm__("FUN_09139a5c");
    void deleteLinkKeys(const int &devices) __asm__("FUN_091399d0");
    int activateHandsfree(CBluetoothSettingsListener *listener, bool inactive) __asm__("FUN_09139980");
    int connectHandset(CBluetoothSettingsListener *listener) __asm__("FUN_091398a8");
};

struct SBluetoothPassKey {
    SBluetoothPassKey(const SBluetoothPassKey &other);
    ~SBluetoothPassKey();

    int m_0[3];
    CHBString m_passKey;
};

class CBluetoothClient {
public:
    int setMode(CBluetoothClientListener *listener, const int &mode) __asm__("FUN_09136290");
    const SBluetoothPassKey &passKey() const { return m_passKey; }

    int m_0[51];
    SBluetoothPassKey m_passKey;
    int m_dc[19];
    int m_passKeyStatus;
};

class CEngineeringAccessBluetooth : public CEngineeringAccess,
                                    public CBluetoothSettingsListener,
                                    public CBluetoothClientListener {
public:
    CEngineeringAccessBluetooth(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessBluetooth();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_0892f914");
    virtual void requestReadString(const long long &key) __asm__("FUN_0892fe98");
    CHBString profileName(const int &profile) __asm__("FUN_0892fc38");

    int m_84[4];
    CBluetoothSettings *m_settings;
    CBluetoothClient *m_client;
    int m_9c[2];
    int m_pending;
};

class CClusterDisplay {
public:
    void activateAmFm(int on) __asm__("FUN_091294dc");
    void activateCdc(int on) __asm__("FUN_09129510");
    void activateDvdc(int on) __asm__("FUN_09129544");
};

struct SDriveInfo {
    int m_0;
    CHBString m_id;
    CHBString m_vendor;
    CHBString m_product;
    CHBString m_firmware;
    CHBString m_serial;
    int m_slots;
    CHBString m_date;
    CHBString m_time;
    CHBString m_version;
    int m_type;
};

struct SDriveStatus {
    int m_0[10];
    int m_info;
};

class CDriveManager {
public:
    const SDriveInfo &info() const { return m_info; }
    const SDriveStatus &status() const { return m_status; }
    bool isInfoValid() const { return m_status.m_info == 2; }

    int m_0[25];
    SDriveInfo m_info;
    int m_90[11];
    SDriveStatus m_status;
};

class CDriveControl {
public:
    const int &status() const { return m_status; }
    void requestTemperature() __asm__("FUN_0844a32c");

    int m_0[27];
    int m_status;
    int m_70[19];
    int m_state;
};

class CEngineeringAccessMme : public CEngineeringAccess, public CEngineeringListener {
public:
    CEngineeringAccessMme(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessMme();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892e5a0");
    virtual void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_0892e72c");
    virtual void requestReadString(const long long &key) __asm__("FUN_0892e87c");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_0892f1a4");
    CHBString driveTypeText(const int &type) __asm__("FUN_0892e6ac");
    void processDriveControl(const SEngineeringEvent &event) __asm__("FUN_0892f084");
    CHBString driveStateText(const int &state) __asm__("FUN_0892efe8");

    int m_74[4];
    CDriveManager *m_driveManager;
    CDriveControl *m_driveControl;
    CClusterDisplay *m_cluster;
};

struct SDabStation {
    const int &mode() const { return m_mode; }

    unsigned short m_id;
    unsigned short m_ensemble;
    int m_4[2];
    CHBString m_name;
    int m_mode;
    int m_14[2];
};

class CDabFrequencyList {
public:
    const int &at(int index) const __asm__("FUN_0892c880");
    const int &size() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct SDabSelection;

class CDabClient {
public:
    void selectEnsemble(const int &mode, int first, int second, int third, int fourth, unsigned char index) __asm__("FUN_0916a574");
    void setUpdateMode(const int &mode) __asm__("FUN_0916a5f0");
    void selectFrequency(const int &mode, int first, int second, int frequency, SDabSelection &selection) __asm__("FUN_0916a628");
    void setLinking(int on) __asm__("FUN_0916a72c");
    void setBandMode(const int &mode) __asm__("FUN_0916a764");
    static CDabClient *getProxy(const char *name) __asm__("FUN_0916a458");
    const unsigned short &ensembleId() const { return m_ensembleId; }
    const unsigned char &countryCode() const { return m_countryCode; }
    const CHBString &ensembleName() const { return m_ensembleName; }
    const SDabStation &service() const { return m_service; }
    const unsigned &frequency() const { return m_frequency; }
    const CDabFrequencyList &frequencies() const { return m_frequencies; }
    const int &linking() const { return m_linking; }
    const int &bandMode() const { return m_bandMode; }
    const int &followMode() const { return m_followMode; }
    const int &deviceType() const { return m_deviceType; }
    const int &ensembleStatus() const { return m_ensembleStatus; }
    const int &serviceStatus() const { return m_serviceStatus; }
    const int &frequencyStatus() const { return m_frequencyStatus; }
    const int &frequenciesStatus() const { return m_frequenciesStatus; }
    const int &linkingStatus() const { return m_linkingStatus; }
    const int &bandModeStatus() const { return m_bandModeStatus; }
    const int &followModeStatus() const { return m_followModeStatus; }
    const int &deviceStatus() const { return m_deviceStatus; }
    const int &updateStatus() const { return m_updateStatus; }
    const int &updateState() const { return m_updateState; }

    int m_0[25];
    unsigned short m_ensembleId;
    unsigned char m_countryCode;
    char m_67[9];
    CHBString m_ensembleName;
    SDabStation m_service;
    int m_90[9];
    unsigned m_frequency;
    int m_b8[45];
    CDabFrequencyList m_frequencies;
    int m_17c[7];
    int m_linking;
    int m_bandMode;
    int m_1a0[3];
    int m_followMode;
    int m_1b0[11];
    int m_deviceType;
    int m_1e0;
    int m_ensembleStatus;
    int m_serviceStatus;
    int m_1ec;
    int m_frequencyStatus;
    int m_1f4[4];
    int m_frequenciesStatus;
    int m_208[3];
    int m_linkingStatus;
    int m_bandModeStatus;
    int m_21c;
    int m_followModeStatus;
    int m_224;
    int m_deviceStatus;
    int m_22c[5];
    int m_updateStatus;
    int m_244[3];
    int m_updateState;
};

class CDabTuner {
public:
    static CDabTuner *getProxy(const char *name) __asm__("FUN_0916ebcc");
    void requestSeek(const int &direction) __asm__("FUN_0916ecbc");
    void setMonitoring(int on) __asm__("FUN_0916ed38");
    void setServiceMask(unsigned short mask) __asm__("FUN_0916ef88");
    void setReceptionParameter(int parameter, int value) __asm__("FUN_0916ed70");
    void setLinkingParameter(int parameter, int value) __asm__("FUN_0916edb4");
    void setAnnouncements(int on) __asm__("FUN_0916edf8");
    void setFollowMode(const int &mode) __asm__("FUN_0916ee30");
    void setThreshold(const int &threshold, int value) __asm__("FUN_0916ee68");
    void setSwitching(int on) __asm__("FUN_0916eea8");
    void setMonitorMode(unsigned char mode) __asm__("FUN_0916eee0");
    const int &seekState() const { return m_seekState; }
    const unsigned char &quality() const { return m_quality; }
    const unsigned char &v80() const { return m_80; }
    const unsigned char &v81() const { return m_81; }
    const int &monitoring() const { return m_monitoring; }
    const unsigned char &v88() const { return m_88; }
    const unsigned char &v89() const { return m_89; }
    const unsigned char &v8a() const { return m_8a; }
    const unsigned char &v8b() const { return m_8b; }
    const unsigned char &v8c() const { return m_8c; }
    const unsigned short &v8e() const { return m_8e; }
    const unsigned short &v90() const { return m_90; }
    const unsigned short &v92() const { return m_92; }
    const unsigned char &v94() const { return m_94; }
    const unsigned char &v95() const { return m_95; }
    const unsigned char &v96() const { return m_96; }
    const unsigned char &v97() const { return m_97; }
    const unsigned char &v98() const { return m_98; }
    const unsigned char &v99() const { return m_99; }
    const unsigned char &v9a() const { return m_9a; }
    const int &synchronised() const { return m_synchronised; }
    const int &muted() const { return m_muted; }
    const int &valid() const { return m_valid; }
    const int &vc0() const { return m_c0; }
    const int &vc4() const { return m_c4; }
    const int &vc8() const { return m_c8; }
    const unsigned char &vcc() const { return m_cc; }
    const unsigned char &vcd() const { return m_cd; }
    const unsigned char &vce() const { return m_ce; }
    const unsigned char &vcf() const { return m_cf; }
    const int &vd0() const { return m_d0; }
    const unsigned char &v13c() const { return m_13c; }
    const unsigned short &mask() const { return m_mask; }
    const int &maskStatus() const { return m_maskStatus; }
    const int &v174() const { return m_174; }
    const int &synchronisedStatus() const { return m_synchronisedStatus; }
    const int &mutedStatus() const { return m_mutedStatus; }
    const int &v180() const { return m_180; }
    const int &validStatus() const { return m_validStatus; }
    const int &v188() const { return m_188; }
    const int &v18c() const { return m_18c; }
    const int &v190() const { return m_190; }
    const int &v198() const { return m_198; }
    const int &v19c() const { return m_19c; }
    const int &monitoringStatus() const { return m_monitoringStatus; }
    const int &v1a4() const { return m_1a4; }
    const int &v1ac() const { return m_1ac; }
    const int &v1b0() const { return m_1b0; }
    const int &v1c0() const { return m_1c0; }

    int m_0[25];
    int m_seekState;
    char m_68[7];
    unsigned char m_quality;
    int m_70[4];
    unsigned char m_80;
    unsigned char m_81;
    char m_82[2];
    int m_monitoring;
    unsigned char m_88;
    unsigned char m_89;
    unsigned char m_8a;
    unsigned char m_8b;
    unsigned char m_8c;
    char m_8d;
    unsigned short m_8e;
    unsigned short m_90;
    unsigned short m_92;
    unsigned char m_94;
    unsigned char m_95;
    unsigned char m_96;
    unsigned char m_97;
    unsigned char m_98;
    unsigned char m_99;
    unsigned char m_9a;
    char m_9b[25];
    int m_synchronised;
    int m_muted;
    int m_valid;
    int m_c0;
    int m_c4;
    int m_c8;
    unsigned char m_cc;
    unsigned char m_cd;
    unsigned char m_ce;
    unsigned char m_cf;
    int m_d0;
    int m_d4[26];
    unsigned char m_13c;
    char m_13d[15];
    unsigned short m_mask;
    char m_14e[34];
    int m_maskStatus;
    int m_174;
    int m_synchronisedStatus;
    int m_mutedStatus;
    int m_180;
    int m_validStatus;
    int m_188;
    int m_18c;
    int m_190;
    int m_194;
    int m_198;
    int m_19c;
    int m_monitoringStatus;
    int m_1a4;
    int m_1a8;
    int m_1ac;
    int m_1b0;
    int m_1b4[3];
    int m_1c0;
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
    virtual void requestReadString(const long long &key) __asm__("FUN_0892c1a8");
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892c8b8");
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_0892ce1c");

    int serviceEnabled(int key) __asm__("FUN_0892bf80");
    int setServiceEnabled(int key, int on) __asm__("FUN_0892c728");

    CDabClient *m_client;
    CDabTuner *m_tuner;
    int m_ensembleSelected;
    int m_indexSelected;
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
    const int &type() const { return m_type; }
    const CHBString &stationName() const { return m_stationName; }
    const unsigned short &activeMask() const { return m_activeMask; }

    int m_0[25];
    unsigned short m_64;
    unsigned short m_activeMask;
    int m_type;
    CHBString m_stationName;
    int m_70;
    int m_maskStatus;
    int m_typeStatus;
    int m_stationStatus;
};

class CEngineeringAccessTunerAnnouncement : public CEngineeringAccess, public CTunerAnnouncementListener {
public:
    CEngineeringAccessTunerAnnouncement(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessTunerAnnouncement();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_0891f58c");
    virtual void requestReadString(const long long &key) __asm__("FUN_0891fb68");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_0891feac");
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


struct SMlDevice {
    int m_id;
    CHBString m_name;
};

class CMlDeviceList {
public:
    CMlDeviceList(const CMlDeviceList &other);
    ~CMlDeviceList();
    const SMlDevice &at(int index) const __asm__("FUN_08924048");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    SMlDevice *m_data;
    SMlDevice m_default;
};

class CMlDeviceInfo {
public:
    static CMlDeviceInfo *getProxy(const char *name) __asm__("FUN_09081c18");
    int requestDevice(CEngineeringListener *listener, const CHBString &name) __asm__("FUN_09081d08");
    const CMlDeviceList &devices() const { return m_devices; }

    int m_0[30];
    CMlDeviceList m_devices;
    int m_8c;
    int m_devicesStatus;
};

class CEngineeringAccessSd : public CEngineeringAccess, public CMlDeviceListener {
public:
    CEngineeringAccessSd(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessSd();
    virtual void setNotification() __asm__("FUN_08923b84");
    virtual void processEvent(const SEngineeringEvent &event);

    bool searchDevice(const CMlDeviceList &devices, int slot) __asm__("FUN_089242f4");
    void searchDeviceInfo(const CMlDeviceList &devices) __asm__("FUN_08924080");
    virtual void requestReadString(const long long &key) __asm__("FUN_089244e0");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_08924744");
    void convertDevices(const CMlDeviceList &devices, CPersistenceData &data) __asm__("FUN_0892440c");

    CMlDeviceInfo *m_deviceInfo;
    long long m_deviceId;
};

struct SSdarsChannel {
    char m_number;
    char m_category;
    CHBString m_name;
    CHBString m_artist;
    const int &subscribed() const { return m_subscribed; }
    int m_subscribed;
    char m_10;
};

class CSdarsChannelList {
public:
    const SSdarsChannel &at(int index) const __asm__("FUN_0892b644");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    SSdarsChannel *m_data;
    SSdarsChannel m_default;
};

struct SSdarsService {
    char m_number;
    CHBString m_name;
    int m_8;
};

class CSdarsServiceList {
public:
    const SSdarsService &at(int index) const __asm__("FUN_0892b60c");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    SSdarsService *m_data;
    SSdarsService m_default;
};

class CSdarsTuner {
public:
    const int &receiverType() const { return m_receiverType; }
    const CHBString &radioId() const { return m_radioId; }
    const CHBString &version() const { return m_version; }
    const int &muteState() const { return m_muteState; }
    const int &antennaState() const { return m_antennaState; }
    const int &channelListState() const { return m_channelListState; }
    const bool &isAc() const { return m_ac; }
    const int &trafficSubscription() const { return m_trafficSubscription; }
    const int &trafficState() const { return m_trafficState; }
    const int &weatherSubscription() const { return m_weatherSubscription; }
    const int &weatherState() const { return m_weatherState; }
    const int &signalSatellite() const { return m_signalSatellite; }
    const int &signalTerrestrial() const { return m_signalTerrestrial; }
    const int &signalOverall() const { return m_signalOverall; }
    const SSdarsChannel &channel() const { return m_channel; }
    const CSdarsChannelList &channels() const { return m_channels; }
    const CSdarsServiceList &services() const { return m_services; }
    const bool &is118() const { return m_118; }
    const CHBString &moduleVersion0() const { return m_moduleVersion0; }
    const CHBString &moduleVersion1() const { return m_moduleVersion1; }
    const CHBString &moduleVersion2() const { return m_moduleVersion2; }
    const CHBString &moduleVersion3() const { return m_moduleVersion3; }
    const CHBString &moduleVersion4() const { return m_moduleVersion4; }
    const CHBString &moduleVersion5() const { return m_moduleVersion5; }
    const CHBString &moduleVersion6() const { return m_moduleVersion6; }
    const int &deviceType() const { return m_deviceType; }
    const int &receiverStatus() const { return m_receiverStatus; }
    const int &radioIdStatus() const { return m_radioIdStatus; }
    const int &antennaStatus() const { return m_antennaStatus; }
    const int &channelsStatus() const { return m_channelsStatus; }
    const int &servicesStatus() const { return m_servicesStatus; }
    const int &status154() const { return m_154; }
    const int &deviceStatus() const { return m_deviceStatus; }
    const int &signalStatus() const { return m_signalStatus; }
    const int &status164() const { return m_164; }
    const int &versionStatus() const { return m_versionStatus; }

    int m_0[25];
    int m_receiverType;
    CHBString m_radioId;
    CHBString m_version;
    int m_70[12];
    int m_muteState;
    int m_antennaState;
    int m_channelListState;
    bool m_ac;
    char m_ad[3];
    int m_trafficSubscription;
    int m_trafficState;
    int m_weatherSubscription;
    int m_weatherState;
    int m_signalSatellite;
    int m_signalTerrestrial;
    int m_signalOverall;
    SSdarsChannel m_channel;
    CSdarsChannelList m_channels;
    CSdarsServiceList m_services;
    bool m_118;
    char m_119[3];
    CHBString m_moduleVersion0;
    CHBString m_moduleVersion1;
    CHBString m_moduleVersion2;
    CHBString m_moduleVersion3;
    CHBString m_moduleVersion4;
    CHBString m_moduleVersion5;
    CHBString m_moduleVersion6;
    int m_deviceType;
    int m_receiverStatus;
    int m_radioIdStatus;
    int m_144;
    int m_antennaStatus;
    int m_channelsStatus;
    int m_servicesStatus;
    int m_154;
    int m_deviceStatus;
    int m_signalStatus;
    int m_160;
    int m_164;
    int m_versionStatus;
};

struct SSdarsPreset {
    char m_number;
    char m_band;
    char m_channel;
    char m_category;
    char m_4;
    CHBString m_name;
};

class CSdarsPresetList {
public:
    const SSdarsPreset &at(int index) const __asm__("FUN_0892b67c");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    SSdarsPreset *m_data;
    SSdarsPreset m_default;
};

class CSdarsPresets {
public:
    const CSdarsPresetList &presets() const { return m_presets; }
    const int &status() const { return m_status; }

    int m_0[29];
    CSdarsPresetList m_presets;
    int m_8c[3];
    int m_status;
};

void formatSignalQuality(int quality, CHBString &text) __asm__("FUN_0907ad68");

class CEngineeringAccessSdars : public CEngineeringAccess, public CEngineeringListener {
public:
    CEngineeringAccessSdars(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessSdars();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892aecc");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_0892b6b4");
    virtual void requestReadString(const long long &key) __asm__("FUN_0892b074");

    int m_74[4];
    CSdarsTuner *m_tuner;
    CSdarsPresets *m_presets;
};

class CMediaPlayerListener {
public:
    CMediaPlayerListener();
    virtual ~CMediaPlayerListener();
    virtual void processMediaPlayerEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CKeyPanelListener {
public:
    CKeyPanelListener();
    virtual ~CKeyPanelListener();
    virtual void processKeyPanelEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CMmePlaybackListener {
public:
    CMmePlaybackListener();
    virtual ~CMmePlaybackListener();
    virtual void processMmePlaybackEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CMmeDeviceListener {
public:
    CMmeDeviceListener();
    virtual ~CMmeDeviceListener();
    virtual void processMmeDeviceEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CDvdDriveListener {
public:
    CDvdDriveListener();
    virtual ~CDvdDriveListener();
    virtual void processDriveEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CDvdZoneListener {
public:
    CDvdZoneListener();
    virtual ~CDvdZoneListener();
    virtual void processDvdZoneEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CDvdPlayerListener {
public:
    CDvdPlayerListener();
    virtual ~CDvdPlayerListener();
    virtual void processPlayerEvent(const SEngineeringEvent &event);

    int m_4[3];
};

struct CMediaIdentifier {
    CMediaIdentifier();
    ~CMediaIdentifier();
    CMediaIdentifier &operator=(const CMediaIdentifier &other) __asm__("FUN_091825cc");
    long long m_id;
    int m_8;
};

class CMediaTypeList {
public:
    CMediaTypeList();
    ~CMediaTypeList();
    CMediaTypeList &operator=(const CMediaTypeList &other) __asm__("FUN_08928458");
    void clear() __asm__("FUN_08928714");

private:
    int m_0[11];
};

class CMediaDeviceList {
public:
    CMediaDeviceList();
    ~CMediaDeviceList();
    CMediaDeviceList &operator=(const CMediaDeviceList &other) __asm__("FUN_08928358");
    long long activeDevice() __asm__("FUN_0892824c");
    void clear() __asm__("FUN_08928590");

private:
    int m_0[9];
};

struct SPlaybackMode {
    int m_device;
    int m_repeat;
    int m_random;
};

class CPlaybackModeList {
public:
    const int &size() const { return m_count; }
    const SPlaybackMode &at(int index) const __asm__("FUN_0878560c");

private:
    int m_count;
    int m_4[6];
};

class CMediaPlayer {
public:
    static CMediaPlayer *getProxy(const char *name) __asm__("FUN_0918547c");
    static void releaseProxy(const char *name) __asm__("FUN_091854a8");

    int m_0[28];
    int m_playbackState;
    CMediaIdentifier m_activeMedia;
    int m_80[20];
    CMediaTypeList m_mediaTypes;
    CMediaDeviceList m_devices;
    int m_120[21];
    CPlaybackModeList m_playbackModes;
    int m_playbackDevice;
    int m_194[23];
    int m_playbackStateStatus;
    int m_1f4;
    int m_activeMediaStatus;
    int m_mediaTypesStatus;
    int m_200[4];
    int m_devicesStatus;
    int m_214[8];
    int m_playbackModesStatus;
    int m_playbackDeviceStatus;
    const int &getPlaybackState(int &status) const
    {
        status = m_playbackStateStatus;
        return m_playbackState;
    }
    const int &getPlaybackDevice(int &status) const
    {
        status = m_playbackDeviceStatus;
        return m_playbackDevice;
    }
    const CPlaybackModeList &getPlaybackModeList(int &status) const
    {
        status = m_playbackModesStatus;
        return m_playbackModes;
    }
    const CMediaDeviceList &getDeviceList(int &status) const
    {
        status = m_devicesStatus;
        return m_devices;
    }
    const CMediaIdentifier &getActiveMedia(int &status) const
    {
        status = m_activeMediaStatus;
        return m_activeMedia;
    }
    const CMediaTypeList &getMediaTypes(int &status) const
    {
        status = m_mediaTypesStatus;
        return m_mediaTypes;
    }
};

struct SKeyState {
    int m_source;
    int m_code;
    int m_state;
};

class CKeyPanel {
public:
    static CKeyPanel *getProxy(const char *name) __asm__("FUN_0870814c");
    static void releaseProxy(const char *name) __asm__("FUN_08708178");

    int m_0[25];
    SKeyState m_key;
    int m_70[3];
    int m_keyStatus;
    const SKeyState &getKeyState(int &status) const
    {
        status = m_keyStatus;
        return m_key;
    }
};

class CMmePlayback {
public:
    static CMmePlayback *getProxy(const char *name) __asm__("FUN_08461f58");
    static void releaseProxy(const char *name) __asm__("FUN_08461f84");

    int m_0[50];
    CHBString m_videoCodec;
    int m_cc[4];
    CHBString m_audioCodec;
    int m_e0[24];
    int m_videoCodecStatus;
    int m_144[2];
    int m_audioCodecStatus;
    const CHBString &getAudioCodec(int &status) const
    {
        status = m_audioCodecStatus;
        return m_audioCodec;
    }
    const CHBString &getVideoCodec(int &status) const
    {
        status = m_videoCodecStatus;
        return m_videoCodec;
    }
};

class CMmeDevice {
public:
    static CMmeDevice *getProxy(const char *name) __asm__("FUN_08465ab4");
    static void releaseProxy(const char *name) __asm__("FUN_08465ae0");

    int m_0[37];
    int m_regionCode;
    int m_98[3];
    int m_regionCodeStatus;
    const int &getSystemRegionCode(int &status) const
    {
        status = m_regionCodeStatus;
        return m_regionCode;
    }
};

struct CParentalCountry {
    CParentalCountry(const CParentalCountry &other);
    int m_0;
};

struct SParentalMode {
    int m_level;
    CParentalCountry m_country;
};

class CDvdZone {
public:
    static CDvdZone *getProxy(const char *name) __asm__("FUN_08458ec4");
    static void releaseProxy(const char *name) __asm__("FUN_08458ef0");

    int m_0[60];
    SParentalMode m_parentalMode;
    int m_f8[2];
    int m_discRegionCode;
    int m_104[8];
    int m_parentalModeStatus;
    int m_128[3];
    int m_discRegionCodeStatus;
    const SParentalMode &getParentalMode(int &status) const
    {
        status = m_parentalModeStatus;
        return m_parentalMode;
    }
    const int &getDiscRegionCode(int &status) const
    {
        status = m_discRegionCodeStatus;
        return m_discRegionCode;
    }
};

class CDvdTestListener {
public:
    CDvdTestListener();
    virtual ~CDvdTestListener();
    virtual void processTestEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CDvdTestClient {
public:
    static CDvdTestClient *getProxy(const char *name) __asm__("FUN_0908025c");
    static void releaseProxy(const char *name) __asm__("FUN_09080288");
    int start(CDvdTestListener *listener, unsigned short mode) __asm__("FUN_0908034c");
    int stop(CDvdTestListener *listener) __asm__("FUN_090803a4");

    int m_0[25];
    unsigned short m_progress;
    int m_minDataRate;
    int m_maxDataRate;
    int m_averageDataRate;
    unsigned short m_defectiveBlocks;
    unsigned short m_readBlocks;
    int m_currentDataRate;
    unsigned short m_status;
    int m_progressStatus;
    int m_minDataRateStatus;
    int m_maxDataRateStatus;
    int m_averageDataRateStatus;
    int m_defectiveBlocksStatus;
    int m_readBlocksStatus;
    int m_currentDataRateStatus;
    int m_statusStatus;
    const unsigned short &getProgress(int &status) const
    {
        status = m_progressStatus;
        return m_progress;
    }
    const int &getMinDataRate(int &status) const
    {
        status = m_minDataRateStatus;
        return m_minDataRate;
    }
    const int &getMaxDataRate(int &status) const
    {
        status = m_maxDataRateStatus;
        return m_maxDataRate;
    }
    const int &getAverageDataRate(int &status) const
    {
        status = m_averageDataRateStatus;
        return m_averageDataRate;
    }
    const unsigned short &getDefectiveBlocks(int &status) const
    {
        status = m_defectiveBlocksStatus;
        return m_defectiveBlocks;
    }
    const unsigned short &getReadBlocks(int &status) const
    {
        status = m_readBlocksStatus;
        return m_readBlocks;
    }
    const int &getCurrentDataRate(int &status) const
    {
        status = m_currentDataRateStatus;
        return m_currentDataRate;
    }
    const unsigned short &getStatus(int &status) const
    {
        status = m_statusStatus;
        return m_status;
    }
};

struct SPickupInformation {
    const int &discType() const { return m_discType; }

    int m_0;
    int m_4;
    int m_discType;
};

struct SDriveState {
    int m_0;
    int m_state;
    int m_temperature;
};

class CSlotStatusList {
public:
    CSlotStatusList(const CSlotStatusList &other);
    ~CSlotStatusList();
    int &at(int index) __asm__("FUN_083c9e78");
    const int &at(int index) const __asm__("FUN_083cf190");

private:
    int m_0[4];
};

class CDvdDrive {
public:
    static CDvdDrive *getProxy(const char *name) __asm__("FUN_0844cbe8");
    static void releaseProxy(const char *name) __asm__("FUN_0844cc14");
    const int &driveError() const { return m_driveError; }
    const int &loaderState() const { return m_loaderState; }

    void eject(int slot, int mode, int force) __asm__("FUN_0844cd40");

public:
    int m_0[36];
    SPickupInformation m_pickup;
    CSlotStatusList m_slots;
    SDriveState m_driveState;
    int m_b8;
    int m_loaderState;
    int m_c0[7];
    int m_driveStateStatus;
    int m_pickupStatus;
    int m_e4;
    int m_slotsStatus;
    int m_ec[7];
    int m_driveError;
    const SPickupInformation &getPickupInformation(int &status) const
    {
        status = m_pickupStatus;
        return m_pickup;
    }
    const CSlotStatusList &getSlotInformation(int &status) const
    {
        status = m_slotsStatus;
        return m_slots;
    }
    const SDriveState &getDriveState(int &status) const
    {
        status = m_driveStateStatus;
        return m_driveState;
    }
};

class CDvdPlayer {
public:
    static CDvdPlayer *getProxy(const char *name) __asm__("FUN_09188c70");
    static void releaseProxy(const char *name) __asm__("FUN_09188c9c");
    void setRegionCode(unsigned char region, int stored) __asm__("FUN_09188d78");
    void deleteRegionCounter(int on) __asm__("FUN_09188db8");
    void resetMaxTemperature() __asm__("FUN_09188dec");

    int m_0[25];
    int m_regionChangesLeft;
    int m_maxTemperature;
    int m_6c;
    int m_regionChangesStatus;
    int m_maxTemperatureStatus;
    const int &getRegionChangesLeft(int &status) const
    {
        status = m_regionChangesStatus;
        return m_regionChangesLeft;
    }
    const int &getMaxDriveTemperature(int &status) const
    {
        status = m_maxTemperatureStatus;
        return m_maxTemperature;
    }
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
    CEngineeringAccessMost(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessMost();
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892a884");
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_0892a488");
    void processAllocation(const SEngineeringEvent &event) __asm__("FUN_0892a2f8");
    void convertRegistry(const CMostRegistry &registry, int &value) __asm__("FUN_0892a6b8");
    void convertTable(const CMostAllocationTable &table, int &channels) __asm__("FUN_0892a24c");

    CMostRegistryClient *m_registryClient;
    CMostAllocationClient *m_allocationClient;
};

class CHmiDiagnosisListener {
public:
    CHmiDiagnosisListener();
    virtual ~CHmiDiagnosisListener();
    virtual void processDiagnosisEvent(const SEngineeringEvent &event);

    int m_4[3];
};

class CHmiDiagnosis {
public:
    void resetPassword() __asm__("FUN_09177ebc");
    void deleteParentalLevel() __asm__("FUN_09177ee4");
    static CHmiDiagnosis *getProxy(const char *name) __asm__("FUN_0917792c");
    static void releaseProxy(const char *name) __asm__("FUN_09177958");
    int requestMenuTimeout(CHmiDiagnosisListener *listener) __asm__("FUN_09177d54");
    int requestTrafficProgram(CHmiDiagnosisListener *listener) __asm__("FUN_09177ba8");
    int requestEngineeringMenu(CHmiDiagnosisListener *listener) __asm__("FUN_09177e2c");
    int requestLanguagePopup(CHmiDiagnosisListener *listener) __asm__("FUN_09177c80");
    int requestLanguageSynchronisation(CHmiDiagnosisListener *listener) __asm__("FUN_09177e74");
    void setPopupLock(const int &locked) __asm__("FUN_09177a70");
    void setMenuTimeout(int timeout) __asm__("FUN_09177cc8");
    int storeMenuTimeout(CHmiDiagnosisListener *listener, int timeout) __asm__("FUN_09177d00");
    void setTrafficProgram(const unsigned &state) __asm__("FUN_09177b18");
    int storeTrafficProgram(CHmiDiagnosisListener *listener, const unsigned &state) __asm__("FUN_09177b50");
    void setEngineeringMenu(const unsigned &state) __asm__("FUN_09177d9c");
    int storeEngineeringMenu(CHmiDiagnosisListener *listener, const unsigned &state) __asm__("FUN_09177dd4");
    void setLanguagePopup(const unsigned &state) __asm__("FUN_09177bf0");
    int storeLanguagePopup(CHmiDiagnosisListener *listener, const unsigned &state) __asm__("FUN_09177c28");
    void setScreen(const unsigned &screen) __asm__("FUN_09177a3c");
    void setBrightness(int brightness) __asm__("FUN_09177a08");
    void setKey(unsigned char key) __asm__("FUN_09177ae0");
    void setSkin(const unsigned &skin) __asm__("FUN_09177aa8");
    const signed char &errorCode() const { return m_errorCode; }
    const int &trafficProgram() const { return m_trafficProgram; }
    const int &languagePopup() const { return m_languagePopup; }
    const int &menuTimeout() const { return m_menuTimeout; }
    const int &engineeringMenu() const { return m_engineeringMenu; }
    const unsigned char &languageResult() const { return m_languageResult; }

    int m_0[25];
    int m_trafficProgramStatus;
    int m_languagePopupStatus;
    int m_languageStatus;
    int m_menuTimeoutStatus;
    int m_engineeringMenuStatus;
    int m_storeStatus;
    signed char m_errorCode;
    int m_trafficProgram;
    int m_languagePopup;
    int m_menuTimeout;
    int m_engineeringMenu;
    unsigned char m_languageResult;
};

class CEngineeringAccessDvd : public CHBDebugClient, public CEngineeringAccess, public CMediaPlayerListener, public CKeyPanelListener, public CMmePlaybackListener, public CMmeDeviceListener, public CDvdDriveListener, public CDvdZoneListener, public CDvdPlayerListener, public CDvdTestListener, public CHmiDiagnosisListener {
public:
    CEngineeringAccessDvd(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessDvd();
    virtual void setNotification() __asm__("FUN_08926d80");
    virtual void clearNotification() __asm__("FUN_089272ac");
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08927834");
    virtual void requestReadInt(const long long &key) __asm__("FUN_0892875c");
    virtual void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_08927c90");
    virtual void processMediaPlayerEvent(const SEngineeringEvent &event) __asm__("FUN_08927dac");
    virtual void processKeyPanelEvent(const SEngineeringEvent &event) __asm__("FUN_08927dcc");
    virtual void processMmePlaybackEvent(const SEngineeringEvent &event) __asm__("FUN_08927dec");
    virtual void processMmeDeviceEvent(const SEngineeringEvent &event) __asm__("FUN_08927e0c");
    virtual void processDriveEvent(const SEngineeringEvent &event) __asm__("FUN_08927e2c");
    virtual void processDvdZoneEvent(const SEngineeringEvent &event) __asm__("FUN_08927f8c");
    virtual void processPlayerEvent(const SEngineeringEvent &event) __asm__("FUN_08927fac");
    virtual void processTestEvent(const SEngineeringEvent &event) __asm__("FUN_08927fcc");
    virtual void processDiagnosisEvent(const SEngineeringEvent &event) __asm__("FUN_089280bc");

    CMediaPlayer *m_mediaPlayer;
    CKeyPanel *m_keyPanel;
    CMmePlayback *m_playback;
    CMmeDevice *m_mmeDevice;
    CDvdDrive *m_drive;
    CDvdZone *m_dvdZone;
    CDvdPlayer *m_player;
    CDvdTestClient *m_testClient;
    CHmiDiagnosis *m_client;
    unsigned char m_flags;
    int m_130;
};

class CHmiState {
public:
    void attach(unsigned event, CEngineeringListener *listener) __asm__("FUN_09175630");
    const int &trafficProgram() const { return m_trafficProgram; }
    const int &engineeringMenu() const { return m_engineeringMenu; }
    const int &languagePopup() const { return m_languagePopup; }
    const int &menuTimeout() const { return m_menuTimeout; }
    const int &popupLock() const { return m_popupLock; }
    const unsigned char &languages() const { return m_languages; }
    const int &trafficProgramStatus() const { return m_trafficProgramStatus; }
    const int &engineeringMenuStatus() const { return m_engineeringMenuStatus; }
    const int &languagePopupStatus() const { return m_languagePopupStatus; }
    const int &menuTimeoutStatus() const { return m_menuTimeoutStatus; }
    const int &popupLockStatus() const { return m_popupLockStatus; }
    const int &languagesStatus() const { return m_languagesStatus; }

    int m_0[28];
    int m_trafficProgram;
    int m_engineeringMenu;
    int m_languagePopup;
    int m_menuTimeout;
    int m_popupLock;
    int m_84[7];
    unsigned char m_languages;
    int m_a4[6];
    int m_trafficProgramStatus;
    int m_engineeringMenuStatus;
    int m_languagePopupStatus;
    int m_menuTimeoutStatus;
    int m_popupLockStatus;
    int m_d0;
    int m_languagesStatus;
};

class CEngineeringAccessHmi : public CEngineeringAccess, public CEngineeringListener, public CHmiDiagnosisListener {
public:
    CEngineeringAccessHmi(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessHmi();
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08920c9c");
    void processDiagnosis(const SEngineeringEvent &event) __asm__("FUN_08922218");

    virtual void requestReadInt(const long long &key) __asm__("FUN_08921ea8");
    void processMethod(const SEngineeringEvent &event) __asm__("FUN_08920fa4");
    void convertLanguagePopup(const int &popup, int &value) __asm__("FUN_08920f58");

    CHmiState *m_state;
    CHmiDiagnosis *m_diagnosis;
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
    CEngineeringAccessCradle(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessCradle();
    virtual void requestReadInt(const long long &key) __asm__("FUN_08929c0c");

    CCradleClient *m_client;
};

#endif
