#ifndef CENGINEERINGACCESSPROXIES_H
#define CENGINEERINGACCESSPROXIES_H

#pragma interface

enum {
    ENG_EVENT_REQUEST_OK = 0x200,
    ENG_EVENT_REQUEST_INVALID,
    ENG_EVENT_ATTRIBUTE_OK,
    ENG_EVENT_ATTRIBUTE_INVALID,
    ENG_EVENT_ERROR,
    ENG_EVENT_BUSY
};

class CEngineeringNotificationEvent {
public:
    unsigned currentId() const { return *(const volatile unsigned *)&m_id; }

    char m_pad0[20];
    int m_proxy;
    int m_type;
    unsigned m_id;
};

template <> CHBList<long>::CHBList();
template <> CHBList<long>::~CHBList();
template <> CHBList<long> &CHBList<long>::operator=(const CHBList<long> &other) __asm__("FUN_0832d5f8");
template <> void CHBList<long>::resize(int n, const long &fill) __asm__("FUN_0806de7c");
template <> CHBList<int>::CHBList();
template <> CHBList<int>::~CHBList();
template <> CHBList<int>::CHBList(const CHBList<int> &list);
template <> void CHBList<int>::append(const int &value) __asm__("FUN_0806bec8");
template <> int &CHBList<int>::operator[](int index) __asm__("FUN_0806baf8");

class CDiagnoseSpeechNotificationEvent;

class CDiagnoseSpeechListener {
public:
    CDiagnoseSpeechListener();
    virtual ~CDiagnoseSpeechListener();
    virtual void processEvent(const CDiagnoseSpeechNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CDiagnoseSpeechProxy {
public:
    static CDiagnoseSpeechProxy *createProxy(const char *name) __asm__("FUN_09084f4c");
    static void releaseProxy(const char *name) __asm__("FUN_09084fa8");
    void requestNotification(unsigned id, CDiagnoseSpeechListener *listener) __asm__("FUN_09085008");
    void removeNotification(CDiagnoseSpeechListener *listener) __asm__("FUN_09085030");
    void removeNotification(unsigned id, CDiagnoseSpeechListener *listener) __asm__("FUN_0908501c");
    int requestStartMonitoring(CDiagnoseSpeechListener *listener, const CHBList<int> &channels, const CHBString &name) __asm__("FUN_0908543c");
    int requestStopMonitoring(CDiagnoseSpeechListener *listener, const CHBList<int> &channels, const CHBString &name) __asm__("FUN_090853c4");

    const CHBString &getDialogVersion(int &state) const { state = m_dialogVersionState; return m_dialogVersion; }

    int getConfidenceState() const { return m_confidenceState; }
    const int &getConfidence(int &state) const { state = m_confidenceState; return m_confidence; }
    const CHBList<CHBString> &getMicLevels(int &state) const { state = m_micLevelsState; return m_micLevels; }
    unsigned short getRadioEnrollments(int &state) const { state = m_radioEnrollmentsState; return m_radioEnrollments; }
    unsigned short getCdEnrollments(int &state) const { state = m_cdEnrollmentsState; return m_cdEnrollments; }
    unsigned short getAddressBookEnrollments(int &state) const { state = m_addressBookEnrollmentsState; return m_addressBookEnrollments; }

    int isRuleValid() const { return m_ruleState == 2; }
    int isWordValid() const { return m_wordState == 2; }
    int areUnknownWordsValid() const { return m_unknownWordsState == 2; }
    int isDialogVersionValid() const { return m_dialogVersionState == 2; }
    int isLanguageValid() const { return m_languageState == 2; }
    int isLanguageListValid() const { return m_languageListState == 2; }
    int areMicLevelsValid() const { return m_micLevelsState == 2; }
    int isGsfStringValid() const { return m_gsfStringState == 2; }
    const CHBString &getRule(int &state) const { state = m_ruleState; return m_rule; }
    const CHBString &getWord(int &state) const { state = m_wordState; return m_word; }
    const CHBList<CHBString> &getUnknownWords(int &state) const { state = m_unknownWordsState; return m_unknownWords; }
    const CHBString &getLanguage(int &state) const { state = m_languageState; return m_language; }
    const CHBList<CHBString> &getLanguageList(int &state) const { state = m_languageListState; return m_languageList; }
    const CHBString &getGsfString(int &state) const { state = m_gsfStringState; return m_gsfString; }

    char m_pad0[100];
    CHBString m_rule;
    CHBString m_word;
    int m_confidence;
    CHBList<CHBString> m_unknownWords;
    char m_pad128[4];
    CHBString m_dialogVersion;
    CHBString m_language;
    CHBList<CHBString> m_languageList;
    CHBString m_gsfString;
    CHBList<CHBString> m_micLevels;
    unsigned short m_radioEnrollments;
    unsigned short m_cdEnrollments;
    unsigned short m_addressBookEnrollments;
    char m_pad182[2];
    int m_ruleState;
    int m_wordState;
    int m_confidenceState;
    int m_unknownWordsState;
    int m_dialogVersionState;
    int m_languageState;
    int m_languageListState;
    int m_gsfStringState;
    int m_micLevelsState;
    int m_radioEnrollmentsState;
    int m_cdEnrollmentsState;
    int m_addressBookEnrollmentsState;
    char m_pad232[20];
    int m_monitoringError;
};

class CHBLogDevRemoteAccessNotificationEvent;

class CHBLogDevRemoteAccessListener {
public:
    CHBLogDevRemoteAccessListener();
    virtual ~CHBLogDevRemoteAccessListener();
    virtual void processEvent(const CHBLogDevRemoteAccessNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CHBMOSTServiceBrokerNotificationEvent;

class CHBMOSTServiceBrokerListener {
public:
    CHBMOSTServiceBrokerListener();
    virtual ~CHBMOSTServiceBrokerListener();
    virtual void processEvent(const CHBMOSTServiceBrokerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CMostDevice {
    unsigned short m_0;
    unsigned short m_fblock;
    unsigned short m_deviceId;
};

template <> CHBList<CMostDevice>::CHBList();
template <> CHBList<CMostDevice>::~CHBList();
template <> const CMostDevice &CHBList<CMostDevice>::operator[](int index) const __asm__("FUN_08063eb0");

class CHBMOSTServiceBrokerProxy {
public:
    static CHBMOSTServiceBrokerProxy *createProxy(const char *name) __asm__("FUN_08089fc0");
    static void releaseProxy(const char *name) __asm__("FUN_0808a01c");
    void requestNotification(unsigned id, CHBMOSTServiceBrokerListener *listener) __asm__("FUN_0808a094");
    void removeNotification(CHBMOSTServiceBrokerListener *listener) __asm__("FUN_0808a0bc");
    const CHBList<CMostDevice> &getDevices(int &state) const { state = m_devicesState; return m_devices; }

private:
    char m_pad0[332];
    CHBList<CMostDevice> m_devices;
    char m_pad352[108];
    int m_devicesState;
};

class CHddMgrIntNotificationEvent {
public:
    unsigned id() const { return m_id; }

private:
    int m_data[7];
    unsigned m_id;
};

class CHddTemperature {
public:
    CHddTemperature(const CHddTemperature &other);
    ~CHddTemperature();

    int m_temperature;
    int m_gradient;
};

class CHddDiagnostics {
public:
    CHddDiagnostics(const CHddDiagnostics &other);
    ~CHddDiagnostics();

    int m_data[72];
    int m_maxTemperature;
};

class CHddIdentification {
public:
    CHddIdentification(const CHddIdentification &other);
    ~CHddIdentification();

    CHBString m_model;
    CHBString m_serialNumber;
    CHBString m_firmwareRevision;
};

class CHBByteBuffer {
public:
    CHBByteBuffer(const CHBByteBuffer &other);
    virtual ~CHBByteBuffer();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int copyTo(void *buffer, unsigned count) const;
    unsigned char *data() const __asm__("FUN_0807d964");
    unsigned count() const { return m_count; }
    int size() const { return m_size; }

private:
    int m_data[3];
    unsigned m_count;
    int m_20;
    int m_size;
};

enum {
    HDD_DATA_OK = 2
};


class CHddMgrIntListener {
public:
    CHddMgrIntListener();
    virtual ~CHddMgrIntListener();
    virtual void processEvent(const CHddMgrIntNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CHddMgrIntProxy {
public:
    static CHddMgrIntProxy *createProxy(const char *name) __asm__("FUN_0852bc30");
    static void releaseProxy(const char *name) __asm__("FUN_0852bcb8");
    void requestNotification(unsigned id, CHddMgrIntListener *listener) __asm__("FUN_0852bd30");
    void removeNotification(CHddMgrIntListener *listener) __asm__("FUN_0852bd58");
    int requestSmartParameters(CHddMgrIntListener *listener) __asm__("FUN_0852bec4");
    int requestIdentification(CHddMgrIntListener *listener) __asm__("FUN_0852bf0c");
    int requestSelfTest(CHddMgrIntListener *listener, int mode) __asm__("FUN_0852bf54");
    int requestHddIdentification(CHddMgrIntListener *listener) __asm__("FUN_0852be24");
    int requestDeviceDiagnostic(CHddMgrIntListener *listener, const int &test) __asm__("FUN_0852be6c");
    int requestSmartStatus(CHddMgrIntListener *listener) __asm__("FUN_0852bfa8");

    const int &getPresence(int &state) const { state = m_states[0]; return m_presence; }
    const CHddTemperature &getTemperature(int &state) const { state = m_states[1]; return m_temperature; }
    const CHddDiagnostics &getDiagnostics(int &state) const { state = m_states[4]; return m_diagnostics; }
    const int &getAtaCommandState(int &state) const { state = m_states[5]; return m_ataCommandState; }
    const CHddIdentification &getIdentification(int &state) const { state = m_states[12]; return m_identification; }
    const int &getSmartStatus(int &state) const { state = m_responses.m_smartStatus; return m_smartStatus; }
    const CHBByteBuffer &getSmartValues(int &state) const { state = m_responses.m_smartValues; return m_smartValues; }
    const CHBByteBuffer &getSmartThresholds(int &state) const { state = m_responses.m_smartThresholds; return m_smartThresholds; }
    const CHBByteBuffer &getSmartLogSector(int &state) const { state = m_responses.m_smartLogSector; return m_smartLogSector; }
    const int &getDeviceErrorCode(int &state) const { state = m_responses.m_deviceErrorCode; return m_deviceErrorCode; }
    const int &getRequestStatus(int &state) const { state = m_responses.m_requestStatus; return m_requestStatus; }

private:
    struct Responses {
        int m_data;
        int m_smartStatus;
        int m_smartValues;
        int m_smartThresholds;
        int m_smartLogSector;
        int m_deviceErrorCode;
        int m_24[3];
        int m_requestStatus;
        int m_40;
    };

    int m_data[26];
    int m_presence;
    int m_108[2];
    CHddTemperature m_temperature;
    CHddDiagnostics m_diagnostics;
    int m_ataCommandState;
    int m_420[6];
    int m_states[13];
    int m_496[3];
    Responses m_responses;
    int m_requestStatus;
    int m_556[13];
    CHddIdentification m_identification;
    int m_620[11];
    CHBByteBuffer m_smartValues;
    CHBByteBuffer m_smartThresholds;
    CHBByteBuffer m_smartLogSector;
    int m_smartStatus;
    int m_deviceErrorCode;
};

class CSCradleDiagnoseNotificationEvent;

class CSCradleDiagnoseListener {
public:
    CSCradleDiagnoseListener();
    virtual ~CSCradleDiagnoseListener();
    virtual void processEvent(const CSCradleDiagnoseNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CCradleTemperatures {
public:
    CCradleTemperatures(const CCradleTemperatures &other);
    ~CCradleTemperatures();

    int m_current;
    int m_minimum;
    int m_maximum;
};

class CSCradleDiagnoseProxy {
public:
    static CSCradleDiagnoseProxy *createProxy(const char *name) __asm__("FUN_0919a5c8");
    static void releaseProxy(const char *name) __asm__("FUN_0919a624");
    void requestNotification(unsigned id, CSCradleDiagnoseListener *listener) __asm__("FUN_0919a684");
    void removeNotification(CSCradleDiagnoseListener *listener) __asm__("FUN_0919a6ac");
    void requestSetGsmPersistent(const int &on) __asm__("FUN_0919a764");
    const CCradleTemperatures &getTemperatures(int &state) const { state = m_temperaturesState; return m_temperatures; }

private:
    char m_pad0[116];
    CCradleTemperatures m_temperatures;
    char m_pad128[24];
    int m_temperaturesState;
};

enum {
    BT_PROFILE_NONE = 0,
    BT_PROFILE_2 = 2,
    BT_PROFILE_4 = 4,
    BT_PROFILE_HANDSET = 16,
    BT_PROFILE_AUDIO_SOURCE = 0x400,
    BT_PROFILE_AUDIO_SINK = 0x800,
    BT_PROFILE_100000 = 0x100000
};

enum {
    BT_PROFILE_CONNECTED = 2,
    BT_DEVICE_CONNECTED = 3
};

class CBtAddress {
public:
    CHBString toString() const __asm__("FUN_08f6e854");

private:
    int m_data[5];
};

struct CBtSignalStrength {
    int m_0;
    short m_strength;
    CBtAddress m_address;
};

struct CBtBondedProfile {
    CHBString m_address;
    int m_profile;
    int m_state;
    int m_12;
    int m_16;
};

struct CBtDevice {
    CHBString m_name;
    CHBString m_address;
    int m_8;
    int m_12;
    int m_state;
    int m_20;
};

struct CBtStackVersions {
    CHBString m_stackSoftware;
    CHBString m_transceiverSoftware;
    CHBString m_transceiverHardware;
};

template <> CHBList<CBtSignalStrength>::CHBList(const CHBList<CBtSignalStrength> &other);
template <> CHBList<CBtSignalStrength>::~CHBList();
template <> CBtSignalStrength &CHBList<CBtSignalStrength>::operator[](int index) __asm__("FUN_08930478");
template <> CHBList<CBtBondedProfile>::CHBList(const CHBList<CBtBondedProfile> &other);
template <> CHBList<CBtBondedProfile>::~CHBList();
template <> CBtBondedProfile &CHBList<CBtBondedProfile>::operator[](int index) __asm__("FUN_087f8df0");
template <> CHBList<CBtDevice>::CHBList(const CHBList<CBtDevice> &other);
template <> CHBList<CBtDevice>::~CHBList();
template <> const CBtDevice &CHBList<CBtDevice>::operator[](int index) const __asm__("FUN_089304b0");
template <> CBtDevice &CHBList<CBtDevice>::operator[](int index) __asm__("FUN_087f87b4");

class CSGBluetoothNotificationEvent : public CEngineeringNotificationEvent {
};

class CSGBluetoothListener {
public:
    CSGBluetoothListener();
    virtual ~CSGBluetoothListener();
    virtual void processEvent(const CSGBluetoothNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGBluetoothProxy {
public:
    static CSGBluetoothProxy *createProxy(const char *name) __asm__("FUN_08fb28f4");
    static void releaseProxy(const char *name) __asm__("FUN_08fb2920");
    void requestNotification(unsigned id, CSGBluetoothListener *listener) __asm__("FUN_08fb2980");
    void removeNotification(CSGBluetoothListener *listener) __asm__("FUN_08fb2994");
    int requestConnectionsStatus(CSGBluetoothListener *listener) __asm__("FUN_08fb3304");
    const CBtStackVersions &getStackVersions(int &state) const { state = m_states.m_stackVersions; return m_stackVersions; }
    bool hasStackVersions() const { return m_states.m_stackVersions == 2; }
    const CHBList<CBtSignalStrength> &getSignalStrengths(int &state) const { state = m_signalStrengthsState; return m_signalStrengths; }

private:
    struct States {
        int m_0[12];
        int m_stackVersions;
    };

    char m_pad0[180];
    CBtStackVersions m_stackVersions;
    char m_pad192[60];
    States m_states;
    char m_pad304[84];
    int m_signalStrengthsState;
    char m_pad392[272];
    CHBList<CBtSignalStrength> m_signalStrengths;
};

class CSGDTCPParamLoaderNotificationEvent;

class CSGDTCPParamLoaderListener {
public:
    CSGDTCPParamLoaderListener();
    virtual ~CSGDTCPParamLoaderListener();
    virtual void processEvent(const CSGDTCPParamLoaderNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGDTCPParamLoaderProxy {
public:
    static CSGDTCPParamLoaderProxy *createProxy(const char *name) __asm__("FUN_08524880");
    static void releaseProxy(const char *name) __asm__("FUN_085248ac");
    void requestNotification(unsigned id, CSGDTCPParamLoaderListener *listener) __asm__("FUN_0852490c");
    void removeNotification(CSGDTCPParamLoaderListener *listener) __asm__("FUN_08524920");
    const int &getKeys(int &state) const { state = m_keysState; return m_keys; }

private:
    char m_pad0[100];
    int m_keys;
    int m_keysState;
};

class CSGDriveControlNotificationEvent;

class CSGDriveControlListener {
public:
    CSGDriveControlListener();
    virtual ~CSGDriveControlListener();
    virtual void processEvent(const CSGDriveControlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CDriveInformation {
public:
    CDriveInformation(const CDriveInformation &information);
    virtual ~CDriveInformation();

    char m_pad4[32];
    CHBString m_version;
    int m_40;
};

class CSGDriveControlProxy {
public:
    static CSGDriveControlProxy *createProxy(const char *name) __asm__("FUN_0844cbe8");
    static void releaseProxy(const char *name) __asm__("FUN_0844cc14");
    void requestNotification(unsigned id, CSGDriveControlListener *listener) __asm__("FUN_0844cc74");
    void removeNotification(CSGDriveControlListener *listener) __asm__("FUN_0844cc9c");
    void removeNotification(unsigned id, CSGDriveControlListener *listener) __asm__("FUN_0844cc88");

    const CDriveInformation &getDriveInformation(int &state) const { state = m_driveInformationState; return m_driveInformation; }

private:
    char m_pad0[100];
    CDriveInformation m_driveInformation;
    char m_pad144[84];
    int m_driveInformationState;
};

class CSGNavNotificationEvent;

class CSGNavListener {
public:
    CSGNavListener();
    virtual ~CSGNavListener();
    virtual void processEvent(const CSGNavNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CNaviCoordinates {
public:
    int getLongitude() const __asm__("FUN_080c0766");
    int getLatitude() const __asm__("FUN_080c0776");
    void convertLongitude(int longitude, int &degree, int &minute, int &second, int &fraction, int &direction) const __asm__("FUN_083406f4");
    void convertLatitude(int latitude, int &degree, int &minute, int &second, int &fraction, int &direction) const __asm__("FUN_083407bc");

private:
    int m_longitude;
    int m_latitude;
};

class CNaviSatellitePosition {
public:
    CNaviSatellitePosition(const CNaviSatellitePosition &other);
    ~CNaviSatellitePosition();
    int getAngle() const __asm__("FUN_0833c83e");
    const CNaviCoordinates &getCoordinates() const __asm__("FUN_080f905e");
    int getFlags() const { return m_flags; }

private:
    CNaviCoordinates m_coordinates;
    int m_angle;
    int m_12;
    int m_flags;
};

class CSGNavProxy {
public:
    static CSGNavProxy *createProxy(const char *name) __asm__("FUN_08105b50");
    static void releaseProxy(const char *name) __asm__("FUN_08105bd8");
    void removeNotification(CSGNavListener *listener) __asm__("FUN_08105c78");
    int requestLineCommand(CSGNavListener *listener, const CHBString &command) __asm__("FUN_08105fb0");
    void requestNotification(unsigned id, CSGNavListener *listener) __asm__("FUN_08105c50");
    const CNaviSatellitePosition &getSatellitePosition(int &state) const { state = m_satellitePositionState; return m_satellitePosition; }

private:
    char m_pad0[4224];
    CNaviSatellitePosition m_satellitePosition;
    char m_pad4244[596];
    int m_satellitePositionState;
};

class CSGOnOffNotificationEvent;

class CSGOnOffListener {
public:
    CSGOnOffListener();
    virtual ~CSGOnOffListener();
    virtual void processEvent(const CSGOnOffNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGOnOffProxy {
public:
    static CSGOnOffProxy *createProxy(const char *name) __asm__("FUN_0876b654");
    static void releaseProxy(const char *name) __asm__("FUN_0876b6b0");
    void requestNotification(unsigned id, CSGOnOffListener *listener) __asm__("FUN_0876b728");
    void removeNotification(CSGOnOffListener *listener) __asm__("FUN_0876b750");
    void requestDownload() __asm__("FUN_0876b820");
    void requestReset() __asm__("FUN_0876b848");
    void requestSetMMIState(const int &state) __asm__("FUN_0876b8d0");
    const int &getApplicationState(int &state) const { state = m_applicationStateState; return m_applicationState; }
    const int &getVariant(int &state) const { state = m_variantState; return m_variant; }
    const int &getWakeupReason(int &state) const { state = m_wakeupReasonState; return m_wakeupReason; }
    const int &getSystemState(int &state) const { state = m_systemStateState; return m_systemState; }

private:
    char m_pad0[116];
    int m_variant;
    int m_applicationState;
    char m_pad124[8];
    int m_wakeupReason;
    int m_systemState;
    char m_pad140[32];
    int m_variantState;
    int m_applicationStateState;
    char m_pad180[12];
    int m_wakeupReasonState;
    int m_systemStateState;
};

class CSGTelephonyNotificationEvent;

class CSGTelephonyListener {
public:
    CSGTelephonyListener();
    virtual ~CSGTelephonyListener();
    virtual void processEvent(const CSGTelephonyNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGTelephonyProxy {
public:
    static CSGTelephonyProxy *createProxy(const char *name) __asm__("FUN_0846f874");
    static void releaseProxy(const char *name) __asm__("FUN_0846f8d0");
    void requestNotification(unsigned id, CSGTelephonyListener *listener) __asm__("FUN_0846f948");
    void removeNotification(CSGTelephonyListener *listener) __asm__("FUN_0846f970");
    const CHBString &getSimId(int &state) const { state = m_simIdState; return m_simId; }

private:
    char m_pad0[568];
    CHBString m_simId;
    char m_pad572[132];
    int m_simIdState;
};

class CSGTelephonyDevicePhoneNotificationEvent;

class CSGTelephonyDevicePhoneListener {
public:
    CSGTelephonyDevicePhoneListener();
    virtual ~CSGTelephonyDevicePhoneListener();
    virtual void processEvent(const CSGTelephonyDevicePhoneNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGTelephonyDevicePhoneProxy {
public:
    static CSGTelephonyDevicePhoneProxy *createProxy(const char *name) __asm__("FUN_084d78c8");
    static void releaseProxy(const char *name) __asm__("FUN_084d7924");
    void requestNotification(unsigned id, CSGTelephonyDevicePhoneListener *listener) __asm__("FUN_084d799c");
    void removeNotification(CSGTelephonyDevicePhoneListener *listener) __asm__("FUN_084d79c4");
    int temperatureStateState() const { return m_temperatureStateState; }
    const int &getTemperatureState(int &state) const { state = m_temperatureStateState; return m_temperatureState; }

private:
    char m_pad0[152];
    int m_temperatureState;
    char m_pad156[244];
    int m_temperatureStateState;
};

class CSGTmcCmdCtrlNotificationEvent;

class CSGTmcCmdCtrlListener {
public:
    CSGTmcCmdCtrlListener();
    virtual ~CSGTmcCmdCtrlListener();
    virtual void processEvent(const CSGTmcCmdCtrlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGTmcCmdCtrlProxy {
public:
    static CSGTmcCmdCtrlProxy *createProxy(const char *name) __asm__("FUN_080f2ac8");
    static void releaseProxy(const char *name) __asm__("FUN_080f2b24");
    void requestNotification(unsigned id, CSGTmcCmdCtrlListener *listener) __asm__("FUN_080f2b84");
    void removeNotification(CSGTmcCmdCtrlListener *listener) __asm__("FUN_080f2bac");
    const int &getTunerState(int &state) const { state = m_tunerStateState; return m_tunerState; }

private:
    char m_pad0[148];
    int m_tunerState;
    char m_pad152[32];
    int m_tunerStateState;
};

class CSGVersionInfoClientNotificationEvent;

class CSGVersionInfoClientListener {
public:
    CSGVersionInfoClientListener();
    virtual ~CSGVersionInfoClientListener();
    virtual void processEvent(const CSGVersionInfoClientNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CPhoneVersion {
    CHBString m_name;
    CHBString m_version;
    int m_type;
};

template <> CHBList<CPhoneVersion>::CHBList(const CHBList<CPhoneVersion> &list);
template <> CHBList<CPhoneVersion>::~CHBList();
template <> CPhoneVersion &CHBList<CPhoneVersion>::operator[](int index) __asm__("FUN_089403f0");

class CSGVersionInfoClientProxy {
public:
    static CSGVersionInfoClientProxy *createProxy(const char *name) __asm__("FUN_08fb9e30");
    static void releaseProxy(const char *name) __asm__("FUN_08fb9e8c");
    void requestNotification(unsigned id, CSGVersionInfoClientListener *listener) __asm__("FUN_08fb9f04");
    void removeNotification(CSGVersionInfoClientListener *listener) __asm__("FUN_08fb9f2c");
    void removeNotification(unsigned id, CSGVersionInfoClientListener *listener) __asm__("FUN_08fb9f18");
    int requestVersions(CSGVersionInfoClientListener *listener) __asm__("FUN_08fb9f94");

    const CHBList<CPhoneVersion> &getPhoneVersions(int &state) const { state = m_phoneVersionsState; return m_phoneVersions; }

private:
    char m_pad0[100];
    int m_phoneVersionsState;
    CHBList<CPhoneVersion> m_phoneVersions;
};

class CSNCTMCTunerNotificationEvent;

class CSNCTMCTunerListener {
public:
    CSNCTMCTunerListener();
    virtual ~CSNCTMCTunerListener();
    virtual void processEvent(const CSNCTMCTunerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CTmcTunerStation {
    int m_0[2];
    unsigned short m_identification;
    CHBString m_name;
    int m_16;
    CHBByteBuffer m_data;
};

template <> CHBList<CTmcTunerStation>::CHBList();
template <> CHBList<CTmcTunerStation>::~CHBList();
template <> CTmcTunerStation &CHBList<CTmcTunerStation>::operator[](int index) __asm__("FUN_081b4a40");

class CSNCTMCTunerProxy {
public:
    static CSNCTMCTunerProxy *createProxy(const char *name) __asm__("FUN_08e4a550");
    static void releaseProxy(const char *name) __asm__("FUN_08e4a57c");
    void requestNotification(unsigned id, CSNCTMCTunerListener *listener) __asm__("FUN_08e4a5dc");
    void removeNotification(CSNCTMCTunerListener *listener) __asm__("FUN_08e4a604");
    CHBList<CTmcTunerStation> &getStations(int &state) { state = m_stationsState; return m_stations; }

private:
    char m_pad0[144];
    CHBList<CTmcTunerStation> m_stations;
    char m_pad204[40];
    int m_stationsState;
};

class CSPAudioManagementNotificationEvent;

class CSPAudioManagementListener {
public:
    CSPAudioManagementListener();
    virtual ~CSPAudioManagementListener();
    virtual void processEvent(const CSPAudioManagementNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPAudioManagementProxy {
public:
    static CSPAudioManagementProxy *createProxy(const char *name) __asm__("FUN_08395324");
    static void releaseProxy(const char *name) __asm__("FUN_08395350");
    void requestNotification(unsigned id, CSPAudioManagementListener *listener) __asm__("FUN_083953b0");
    void removeNotification(CSPAudioManagementListener *listener) __asm__("FUN_083953d8");
    void removeNotification(unsigned id, CSPAudioManagementListener *listener) __asm__("FUN_083953c4");
    int requestTableVersion(CSPAudioManagementListener *listener) __asm__("FUN_0839584c");
    void requestSetVolume(const int &source, const int &sink, const int &type, short value) __asm__("FUN_08395440");
    void requestVolume(const int &source, const int &sink, const int &type) __asm__("FUN_08395498");
    struct VolumeSetting {
        int source;
        int sink;
        int type;
        short value;
    };

    const CHBString &getTableVersion(int &state) const { state = m_tableVersionState; return m_tableVersion; }
    const CHBString &getTableDate(int &state) const { state = m_tableDateState; return m_tableDate; }
    const CHBString &getTableState(int &state) const { state = m_tableStateState; return m_tableState; }
    const CHBString &getTableAuthor(int &state) const { state = m_tableAuthorState; return m_tableAuthor; }
    const CHBString &getTableImportDate(int &state) const { state = m_tableImportDateState; return m_tableImportDate; }
    int volumeSettingState() const { return m_volumeSettingState; }
    const VolumeSetting &getVolumeSetting(int &state) const { state = m_volumeSettingState; return m_volumeSetting; }

private:
    char m_pad0[100];
    VolumeSetting m_volumeSetting;
    char m_pad116[192];
    int m_volumeSettingState;
    char m_pad312[84];
    int m_tableVersionState;
    int m_tableDateState;
    int m_tableStateState;
    int m_tableAuthorState;
    int m_tableImportDateState;
    char m_pad416[24];
    CHBString m_tableVersion;
    CHBString m_tableDate;
    CHBString m_tableState;
    CHBString m_tableAuthor;
    CHBString m_tableImportDate;
};

class CSPDiagHddNotificationEvent;

class CSPDiagHddListener {
public:
    CSPDiagHddListener();
    virtual ~CSPDiagHddListener();
    virtual void processEvent(const CSPDiagHddNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPDiagHddProxy {
public:
    static CSPDiagHddProxy *createProxy(const char *name) __asm__("FUN_09080c34");
    static void releaseProxy(const char *name) __asm__("FUN_09080c60");
    void removeNotification(CSPDiagHddListener *listener) __asm__("FUN_09080ca8");
};

class CSPHAMEngineeringNotificationEvent;

class CSPHAMEngineeringListener {
public:
    CSPHAMEngineeringListener();
    virtual ~CSPHAMEngineeringListener();
    virtual void processEvent(const CSPHAMEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHAMEngineeringProxy {
public:
    static CSPHAMEngineeringProxy *createProxy(const char *name) __asm__("FUN_0912935c");
    static void releaseProxy(const char *name) __asm__("FUN_091293b8");
    void requestNotification(unsigned id, CSPHAMEngineeringListener *listener) __asm__("FUN_09129418");
    void removeNotification(CSPHAMEngineeringListener *listener) __asm__("FUN_09129440");
    void requestSetTheftProtection(int on) __asm__("FUN_09129578");
    void requestSetMuteBehaviour(const int &mode) __asm__("FUN_091294a8");
    const unsigned char &getLoweringReason(int &state) const { state = m_loweringReasonState; return m_loweringReason; }
    const int &getMuteBehaviour(int &state) const { state = m_muteBehaviourState; return m_muteBehaviour; }
    const int &getProcessControl(int &state) const { state = m_processControlState; return m_processControl; }
    const unsigned short &getAudioChannel(int &state) const { state = m_audioChannelState; return m_audioChannel; }

private:
    char m_pad0[100];
    unsigned char m_loweringReason;
    int m_muteBehaviour;
    int m_processControl;
    unsigned short m_audioChannel;
    char m_pad114[22];
    int m_loweringReasonState;
    int m_muteBehaviourState;
    int m_processControlState;
    int m_audioChannelState;
};

class CSPHAMFMTunerNotificationEvent;

class CSPHAMFMTunerListener {
public:
    CSPHAMFMTunerListener();
    virtual ~CSPHAMFMTunerListener();
    virtual void processEvent(const CSPHAMFMTunerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CAmFmStationRecord {
    CHBString m_name;
    unsigned m_frequency;
    unsigned short m_id;
    unsigned char m_flags;
    unsigned char m_programmeType;
    int m_band;
};
template <> const CAmFmStationRecord &CHBList<CAmFmStationRecord>::operator[](int index) const __asm__("FUN_087e03a8");

struct CAmFmTunerInfo {
    int m_band;
    unsigned m_minimum;
    unsigned m_maximum;
    unsigned m_step;
};

template <> CHBList<CAmFmTunerInfo>::CHBList();
template <> CHBList<CAmFmTunerInfo>::~CHBList();
template <> const CAmFmTunerInfo &CHBList<CAmFmTunerInfo>::operator[](int index) const __asm__("FUN_087dfa9c");

class CAmFmStationIds {
public:
    CAmFmStationIds();
    CAmFmStationIds &operator=(const CAmFmStationIds &other) __asm__("FUN_09075076");

    unsigned m_ids[4];
};

struct CAmFmStation {
    int m_trafficProgramme;
    int m_trafficAnnouncement;
    unsigned char m_programmeTypeMask;
    unsigned char m_programmeNumber;
    unsigned char m_quality;
    CHBString m_name;
    CHBString m_longName;
    CHBString m_radioText;
    CHBString m_programmeType;
};

struct CAmFmHdStation {
    unsigned char m_subchannel;
    int m_availableSubchannels;
    CHBString m_name;
    CHBString m_slogan;
    CHBString m_message;
    CHBString m_title;
    CHBString m_artist;
    CHBString m_album;
    CHBString m_genre;
    CHBString m_comment;
    CHBString m_commercial;
};

class CSPHAMFMTunerProxy {
public:
    static CSPHAMFMTunerProxy *createProxy(const char *name) __asm__("FUN_0912bc3c");
    static void releaseProxy(const char *name) __asm__("FUN_0912bc68");
    void requestNotification(unsigned id, CSPHAMFMTunerListener *listener) __asm__("FUN_0912bcc8");
    void removeNotification(CSPHAMFMTunerListener *listener) __asm__("FUN_0912bcf0");
    void selectBand(const int &band) __asm__("FUN_0912bd58");
    void setFrequency(unsigned frequency, int mode) __asm__("FUN_0912bdc0");
    void seek(const int &direction) __asm__("FUN_0912be04");
    void requestStationType(int frequency, const int &type, int mode) __asm__("FUN_0912bf54");
    void requestStation(const int &station) __asm__("FUN_0912bfa0");
    const CHBList<CAmFmTunerInfo> &getTuners(int &state) const { state = m_tunersState; return m_tuners; }
    const CAmFmStationRecord &getTunedStation(int &state) const { state = m_tunedStationState; return m_tunedStation; }
    const CHBList<CAmFmStationRecord> &getStations(int &state) const { state = m_stationsState; return m_stations; }
    const int &getStationNumber(int &state) const { state = m_stationNumberState; return m_stationNumber; }
    const CAmFmStation &getStation(int &state) const { state = m_stationState; return m_station; }
    const CAmFmHdStation &getHdStation(int &state) const { state = m_hdStationState; return m_hdStation; }

private:
    char m_pad0[100];
    CAmFmStationRecord m_tunedStation;
    CHBList<CAmFmStationRecord> m_stations;
    char m_pad144[32];
    CHBList<CAmFmTunerInfo> m_tuners;
    char m_pad204[28];
    int m_stationNumber;
    CAmFmStation m_station;
    CAmFmHdStation m_hdStation;
    char m_pad308[16];
    int m_tunedStationState;
    char m_pad328[4];
    int m_stationsState;
    char m_pad336[12];
    int m_tunersState;
    char m_pad352[12];
    int m_stationNumberState;
    int m_stationState;
    int m_hdStationState;
};

class CSPHAMFMTunerEngineeringNotificationEvent;

class CSPHAMFMTunerEngineeringListener {
public:
    CSPHAMFMTunerEngineeringListener();
    virtual ~CSPHAMFMTunerEngineeringListener();
    virtual void processEvent(const CSPHAMFMTunerEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};


struct CAmFmHdStatus {
    unsigned char m_status;
    int m_acquired;
    int m_digitalAudio;
    int m_sisAcquired;
    int m_blending;
    unsigned char m_signalToNoise;
    unsigned char m_audioQuality;
    unsigned char m_blendControl;
    unsigned short m_errorRate;
};

struct CAmFmHdCounters {
    unsigned short m_frames;
    unsigned short m_errors;
    unsigned char m_mode;
    unsigned short m_symbols;
    unsigned char m_level;
};

struct CAmFmTuningSteps {
    unsigned char m_modes[3];
    unsigned m_frequencies[3];
};

struct CAmFmReception {
    unsigned short m_blockErrors;
    unsigned short m_syncErrors;
    unsigned short m_bitErrors;
    unsigned char m_deviation;
    unsigned char m_multipath;
    unsigned char m_noise[4];
    unsigned char m_quality[5];
    int m_stereo;
    int m_mono;
    int m_softMute;
    int m_highCut;
    int m_blend;
};

struct CAmFmSignal {
    unsigned m_level;
    unsigned m_secondLevel;
    unsigned char m_quality;
    unsigned char m_multipath;
    unsigned char m_secondQuality;
    unsigned char m_secondMultipath;
};

struct CAmFmModeStatus {
    unsigned m_frequency;
    unsigned short m_programme;
    unsigned char m_mode;
    unsigned char m_antenna;
    unsigned char m_tuner;
    unsigned char m_registers[4];
    int m_flags[7];
};

struct CAmFmRegisters {
    unsigned m_address;
    unsigned char m_control[3];
    unsigned char m_status[4];
};

struct CAmFmRdsBlocks {
    unsigned short m_programme;
    unsigned short m_alternative;
    unsigned m_blocks;
    unsigned short m_secondProgramme;
    unsigned short m_secondAlternative;
    unsigned m_secondBlocks;
    unsigned short m_groups[4];
    unsigned m_groupBlocks;
};

struct CAmFmAlternativeNames {
    CHBString m_name;
    unsigned short m_codes[4];
};

struct CAmFmHdChannel {
    unsigned char m_blocks;
    unsigned char m_errors;
    unsigned m_rate;
};

class CAmFmHdErrorRates {
public:
    CAmFmHdErrorRates(const CAmFmHdErrorRates &other);

    CAmFmHdChannel m_pidsBlocks;
    CAmFmHdChannel m_pidsBits;
    CAmFmHdChannel m_p3;
    CAmFmHdChannel m_p2;
    CAmFmHdChannel m_p1;
};

class CSPHAMFMTunerEngineeringProxy {
public:
    static CSPHAMFMTunerEngineeringProxy *createProxy(const char *name) __asm__("FUN_0912f3c4");
    static void releaseProxy(const char *name) __asm__("FUN_0912f3f0");
    void requestNotification(unsigned id, CSPHAMFMTunerEngineeringListener *listener) __asm__("FUN_0912f438");
    void removeNotification(CSPHAMFMTunerEngineeringListener *listener) __asm__("FUN_0912f44c");
    void requestCommand(const int &command) __asm__("FUN_0912f4b4");
    void requestScan(const int &direction) __asm__("FUN_0912f59c");
    void requestReset() __asm__("FUN_0912f708");
    void requestSetMode(unsigned char mode) __asm__("FUN_0912f4e8");
    void requestSetDiversity(const int &diversity) __asm__("FUN_0912f520");
    void requestSetFrequency(int frequency, int tuner) __asm__("FUN_0912f558");
    void requestSelectStation(const CAmFmStationIds &station) __asm__("FUN_0912f68c");
    void requestSetLinking(bool on) __asm__("FUN_0912f6d0");
    void requestSetHdRadio(bool on) __asm__("FUN_0912f730");
    const int &getAntennaMode(int &state) const { state = m_states[6]; return m_antennaMode; }
    const int &getTunerMode(int &state) const { state = m_states[7]; return m_tunerMode; }
    const CHBString &getAlternativeName(int &state) const { state = m_states[5]; return m_alternativeNames.m_name; }
    const CAmFmAlternativeNames &getAlternativeNames(int &state) const { state = m_states[5]; return m_alternativeNames; }
    const CAmFmRegisters &getRegisters(int &state) const { state = m_states[2]; return m_registers; }
    const CAmFmRdsBlocks &getRdsBlocks(int &state) const { state = m_states[3]; return m_rdsBlocks; }
    const CAmFmHdErrorRates &getHdErrorRates(int &state) const { state = m_states[14]; return m_hdErrorRates; }
    const int &getProgrammeType(int &state) const { state = m_states[9]; return m_programmeType; }
    const CAmFmHdStatus &getHdStatus(int &state) const { state = m_states[12]; return m_hdStatus; }
    const CAmFmSignal &getSignal(int &state) const { state = m_states[0]; return m_signal; }
    const CAmFmModeStatus &getModeStatus(int &state) const { state = m_states[1]; return m_modeStatus; }
    const CAmFmReception &getReception(int &state) const { state = m_states[4]; return m_reception; }
    const CAmFmTuningSteps &getTuningSteps(int &state) const { state = m_states[8]; return m_tuningSteps; }
    const CAmFmStationIds &getStationIds(int &state) const { state = m_states[10]; return m_stationIds; }
    const CAmFmHdCounters &getHdCounters(int &state) const { state = m_states[15]; return m_hdCounters; }
    const int &getHdRadio(int &state) const { state = m_states[16]; return m_hdRadio; }
    const int &getLinking(int &state) const { state = m_states[17]; return m_linking; }

private:
    char m_pad0[100];
    int m_antennaMode;
    CAmFmSignal m_signal;
    CAmFmModeStatus m_modeStatus;
    CAmFmRegisters m_registers;
    CAmFmRdsBlocks m_rdsBlocks;
    CAmFmReception m_reception;
    CAmFmAlternativeNames m_alternativeNames;
    char m_pad252[4];
    int m_tunerMode;
    CAmFmTuningSteps m_tuningSteps;
    int m_programmeType;
    char m_pad280[20];
    CAmFmStationIds m_stationIds;
    char m_pad316[4];
    CAmFmHdStatus m_hdStatus;
    char m_pad348[4];
    CAmFmHdErrorRates m_hdErrorRates;
    CAmFmHdCounters m_hdCounters;
    int m_hdRadio;
    int m_linking;
    char m_pad412[20];
    int m_states[18];
};

class CSPHAudioManagementNotificationEvent;

class CSPHAudioManagementListener {
public:
    CSPHAudioManagementListener();
    virtual ~CSPHAudioManagementListener();
    virtual void processEvent(const CSPHAudioManagementNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHAudioManagementProxy {
public:
    static CSPHAudioManagementProxy *createProxy(const char *name) __asm__("FUN_09131d3c");
    static void releaseProxy(const char *name) __asm__("FUN_09131d68");
    void requestNotification(unsigned id, CSPHAudioManagementListener *listener) __asm__("FUN_09131dc8");
    void removeNotification(CSPHAudioManagementListener *listener) __asm__("FUN_09131df0");
    void fadeToConnection(const int &source) __asm__("FUN_09131ec0");
    void requestActiveEntertainmentConnection(const int &source) __asm__("FUN_09131e58");
    void requestResponseActiveEntertainmentConnection(const int &sink) __asm__("FUN_09131f28");
    const int &getActiveEntertainmentConnection(int &state) const { state = m_connectionState; return m_connection; }

private:
    char m_pad0[108];
    int m_connectionState;
    char m_pad112[8];
    int m_connection;
};

class CSPHBluetoothNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHBluetoothListener {
public:
    CSPHBluetoothListener();
    virtual ~CSPHBluetoothListener();
    virtual void processEvent(const CSPHBluetoothNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHBluetoothProxy {
public:
    static CSPHBluetoothProxy *createProxy(const char *name) __asm__("FUN_09135d60");
    static void releaseProxy(const char *name) __asm__("FUN_09135dbc");
    void requestNotification(unsigned id, CSPHBluetoothListener *listener) __asm__("FUN_09135e34");
    void removeNotification(CSPHBluetoothListener *listener) __asm__("FUN_09135e5c");
    const int &getAccessibleMode(int &state) const { state = m_states[6]; return m_accessibleMode; }
    const int &getBluetoothState(int &state) const { state = m_states[8]; return m_bluetoothState; }
    const CHBList<CBtBondedProfile> &getBondedProfiles(int &state) const { state = m_states[9]; return m_bondedProfiles; }
    const CHBList<CBtDevice> &getDevices(int &state) const { state = m_states[10]; return m_devices; }

private:
    char m_pad0[100];
    int m_accessibleMode;
    int m_bluetoothState;
    char m_pad108[28];
    CHBList<CBtBondedProfile> m_bondedProfiles;
    CHBList<CBtDevice> m_devices;
    char m_pad204[48];
    int m_states[11];
};

class CSPHBluetoothPrioManagementNotificationEvent;

class CSPHBluetoothPrioManagementListener {
public:
    CSPHBluetoothPrioManagementListener();
    virtual ~CSPHBluetoothPrioManagementListener();
    virtual void processEvent(const CSPHBluetoothPrioManagementNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CBtSimState {
    int m_inserted;
};
template <> CHBList<CBtSimState>::CHBList(const CHBList<CBtSimState> &other);
template <> CHBList<CBtSimState>::~CHBList();
template <> CBtSimState &CHBList<CBtSimState>::operator[](int index) __asm__("FUN_0880f090");

class CSPHBluetoothPrioManagementProxy {
public:
    static CSPHBluetoothPrioManagementProxy *createProxy(const char *name) __asm__("FUN_0913bc44");
    static void releaseProxy(const char *name) __asm__("FUN_0913bca0");
    void requestNotification(unsigned id, CSPHBluetoothPrioManagementListener *listener) __asm__("FUN_0913bd18");
    void removeNotification(CSPHBluetoothPrioManagementListener *listener) __asm__("FUN_0913bd40");
    const int &getActiveProfile(int &state) const { state = m_activeProfileState; return m_activeProfile; }
    const CHBList<CBtSimState> &getSimStates(int &state) const { state = m_simStatesState; return m_simStates; }

private:
    char m_pad0[100];
    int m_activeProfile;
    char m_pad104[8];
    CHBList<CBtSimState> m_simStates;
    char m_pad128[4];
    int m_activeProfileState;
    char m_pad136[8];
    int m_simStatesState;
};

class CSPHBtPresCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHBtPresCtrlListener {
public:
    CSPHBtPresCtrlListener();
    virtual ~CSPHBtPresCtrlListener();
    virtual void processEvent(const CSPHBtPresCtrlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHBtPresCtrlProxy {
public:
    static CSPHBtPresCtrlProxy *createProxy(const char *name) __asm__("FUN_09139758");
    static void releaseProxy(const char *name) __asm__("FUN_091397b4");
    void requestNotification(unsigned id, CSPHBtPresCtrlListener *listener) __asm__("FUN_0913982c");
    void removeNotification(CSPHBtPresCtrlListener *listener) __asm__("FUN_09139840");
    int requestCradleHandsetCount(CSPHBtPresCtrlListener *listener) __asm__("FUN_091398f0");
    int requestConnectedHandsets(CSPHBtPresCtrlListener *listener) __asm__("FUN_09139938");
    const int &getHandsfreeDisabled(int &state) const { state = m_handsfreeDisabledState; return m_handsfreeDisabled; }
    const unsigned char &getCount(int &state) const { state = m_countState; return m_count; }
    const int &getSwitchResult(int &state) const { state = m_switchResultState; return m_switchResult; }

private:
    char m_pad0[100];
    int m_handsfreeDisabled;
    char m_pad104[8];
    int m_handsfreeDisabledState;
    char m_pad116[8];
    int m_countState;
    char m_pad128[16];
    int m_switchResultState;
    char m_pad148[12];
    unsigned char m_count;
    char m_pad161[19];
    int m_switchResult;
};

class CSPHBthsHmiCtrlNotificationEvent;

class CSPHBthsHmiCtrlListener {
public:
    CSPHBthsHmiCtrlListener();
    virtual ~CSPHBthsHmiCtrlListener();
    virtual void processEvent(const CSPHBthsHmiCtrlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CBthsInfo {
public:
    CBthsInfo(const CBthsInfo &other);
    ~CBthsInfo();

    CHBString m_serialNumber;
    CHBString m_systemName;
    CHBString m_hardwareVersion;
    CHBString m_hardwareNumber;
    CHBString m_softwareVersion;
    CHBString m_sparePartNumber;
    CHBString m_handsetName;
};

class CSPHBthsHmiCtrlProxy {
public:
    static CSPHBthsHmiCtrlProxy *createProxy(const char *name) __asm__("FUN_09140684");
    static void releaseProxy(const char *name) __asm__("FUN_091406b0");
    void requestNotification(unsigned id, CSPHBthsHmiCtrlListener *listener) __asm__("FUN_09140710");
    void removeNotification(CSPHBthsHmiCtrlListener *listener) __asm__("FUN_09140738");
    void removeNotification(unsigned id, CSPHBthsHmiCtrlListener *listener) __asm__("FUN_09140724");

    const CBthsInfo &getBthsInfo(int &state) const { state = m_bthsInfoState; return m_bthsInfo; }

private:
    char m_pad0[104];
    CBthsInfo m_bthsInfo;
    char m_pad132[12];
    int m_bthsInfoState;
};

class CSPHDataDisplayNotificationEvent;

class CSPHDataDisplayListener {
public:
    CSPHDataDisplayListener();
    virtual ~CSPHDataDisplayListener();
    virtual void processEvent(const CSPHDataDisplayNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CCombiVersion {
public:
    CCombiVersion(const CCombiVersion &version);
    ~CCombiVersion();

    int m_manufacturer;
    signed char m_year;
    signed char m_week;
    CHBString m_partNumber;
    int m_country;
    int m_variant;
    int m_language;
    signed char m_softwareMinor;
    signed char m_softwareMajor;
    signed char m_hardwareMajor;
    signed char m_hardwareMinor;
    int m_memory;
};

class CSPHDataDisplayProxy {
public:
    static CSPHDataDisplayProxy *createProxy(const char *name) __asm__("FUN_09172044");
    static void releaseProxy(const char *name) __asm__("FUN_09172070");
    void requestNotification(unsigned id, CSPHDataDisplayListener *listener) __asm__("FUN_091720d0");
    void removeNotification(CSPHDataDisplayListener *listener) __asm__("FUN_091720f8");
    void removeNotification(unsigned id, CSPHDataDisplayListener *listener) __asm__("FUN_091720e4");

    const CCombiVersion &getCombiVersion(int &state) const { state = m_combiVersionState; return m_combiVersion; }

private:
    char m_pad0[104];
    CCombiVersion m_combiVersion;
    char m_pad136[32];
    int m_combiVersionState;
};

class CSPHDtcCollectorProxy {
public:
    static CSPHDtcCollectorProxy *createProxy(const char *name) __asm__("FUN_0917d09c");
    static void releaseProxy(const char *name) __asm__("FUN_0917d0c8");
    static int reset(const char *name) __asm__("FUN_0917d080");
};

class CSPHMapEngineeringNotificationEvent;

class CSPHMapEngineeringListener {
public:
    CSPHMapEngineeringListener();
    virtual ~CSPHMapEngineeringListener();
    virtual void processEvent(const CSPHMapEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHMapEngineeringProxy {
public:
    static CSPHMapEngineeringProxy *createProxy(const char *name) __asm__("FUN_090606f4");
    static void releaseProxy(const char *name) __asm__("FUN_09060720");
    void removeNotification(CSPHMapEngineeringListener *listener) __asm__("FUN_0906077c");
    void requestSetFrameRate(unsigned short frameRate) __asm__("FUN_090607e4");
    void requestSetFrameTime(unsigned short frameTime) __asm__("FUN_0906081c");
    void requestSetZoomLevel(unsigned short level) __asm__("FUN_09060854");
    void requestSetTileCount(unsigned short count) __asm__("FUN_0906088c");
    void requestSetDetailLevel(unsigned short level) __asm__("FUN_090608c4");
    void requestSetOverlay(bool visible) __asm__("FUN_090608fc");
    void requestNotification(unsigned id, CSPHMapEngineeringListener *listener) __asm__("FUN_09060768");
    const unsigned short &getFrameRate(int &state) const { state = m_frameRateState; return m_frameRate; }
    const unsigned short &getFrameTime(int &state) const { state = m_frameTimeState; return m_frameTime; }
    const unsigned short &getFirstSpeed(int &state) const { state = m_firstSpeedState; return m_firstSpeed; }
    const unsigned short &getSecondSpeed(int &state) const { state = m_secondSpeedState; return m_secondSpeed; }
    const unsigned short &getThirdSpeed(int &state) const { state = m_thirdSpeedState; return m_thirdSpeed; }
    const int &getCustomScroll(int &state) const { state = m_customScrollState; return m_customScroll; }

private:
    char m_pad0[100];
    unsigned short m_frameRate;
    unsigned short m_frameTime;
    unsigned short m_firstSpeed;
    unsigned short m_secondSpeed;
    unsigned short m_thirdSpeed;
    int m_customScroll;
    int m_frameRateState;
    int m_frameTimeState;
    int m_firstSpeedState;
    int m_secondSpeedState;
    int m_thirdSpeedState;
    int m_customScrollState;
};

class CSPHMediaRecorderDiagnosisNotificationEvent;

class CSPHMediaRecorderDiagnosisListener {
public:
    CSPHMediaRecorderDiagnosisListener();
    virtual ~CSPHMediaRecorderDiagnosisListener();
    virtual void processEvent(const CSPHMediaRecorderDiagnosisNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHMediaRecorderDiagnosisProxy {
public:
    static CSPHMediaRecorderDiagnosisProxy *createProxy(const char *name) __asm__("FUN_091936e0");
    static void releaseProxy(const char *name) __asm__("FUN_0919370c");
    void requestNotification(unsigned id, CSPHMediaRecorderDiagnosisListener *listener) __asm__("FUN_09193754");
    void removeNotification(CSPHMediaRecorderDiagnosisListener *listener) __asm__("FUN_09193768");
    const int &getRecorder(int &state) const { state = m_recorderState; return m_recorder; }
    const int &getStereoRecording(int &state) const { state = m_stereoRecordingState; return m_stereoRecording; }

private:
    char m_pad0[100];
    int m_recorder;
    int m_stereoRecording;
    char m_pad108[4];
    int m_recorderState;
    int m_stereoRecordingState;
};

class CSPHNavDiagInfoNotificationEvent;

class CSPHNavDiagInfoListener {
public:
    CSPHNavDiagInfoListener();
    virtual ~CSPHNavDiagInfoListener();
    virtual void processEvent(const CSPHNavDiagInfoNotificationEvent &event) = 0;

private:
    int m_data[3];
};

template <> CHBList<signed char>::CHBList(const CHBList<signed char> &other);
template <> CHBList<signed char>::~CHBList();
template <> signed char &CHBList<signed char>::operator[](int index) __asm__("FUN_08085ef4");

struct CDatabaseInfo {
    int m_mediaSlot;
    CHBList<signed char> m_information;
};

class CSPHNavDiagInfoProxy {
public:
    static CSPHNavDiagInfoProxy *createProxy(const char *name) __asm__("FUN_090692e0");
    static void releaseProxy(const char *name) __asm__("FUN_0906930c");
    void removeNotification(CSPHNavDiagInfoListener *listener) __asm__("FUN_09069368");
    void requestNotification(unsigned id, CSPHNavDiagInfoListener *listener) __asm__("FUN_09069354");
    void requestDatabaseInformation(const int &mediaSlot) __asm__("FUN_090693d0");
    void requestConsumerData() __asm__("FUN_09069404");
    const int &getActiveDatabase(int &state) const { state = m_activeDatabaseState; return m_activeDatabase; }
    const CDatabaseInfo &getDatabaseInfo() const { return m_databaseInfo; }
    const int &getResult() const { return m_result; }

private:
    char m_pad0[100];
    int m_activeDatabase;
    int m_activeDatabaseState;
    char m_pad108[12];
    CDatabaseInfo m_databaseInfo;
    int m_result;
};

class CSPHNavigationNotificationEvent;

class CSPHNavigationListener {
public:
    CSPHNavigationListener();
    virtual ~CSPHNavigationListener();
    virtual void processEvent(const CSPHNavigationNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CNaviDestination {
    int m_longitude;
    int m_latitude;
    CHBString m_name;
};

struct CNaviManeuver {
    int m_distance;
    unsigned char m_direction;
    unsigned char m_type;
};

struct CNaviPosition {
    int m_longitude;
    int m_latitude;
    int m_heading;
    int m_speed;
    int m_reliability;
};

template <> CHBList<CNaviDestination>::CHBList();
template <> CHBList<CNaviDestination>::~CHBList();
template <> const CNaviDestination &CHBList<CNaviDestination>::operator[](int index) const __asm__("FUN_081311ac");
template <> CHBList<CNaviManeuver>::CHBList();
template <> CHBList<CNaviManeuver>::~CHBList();
template <> const CNaviManeuver &CHBList<CNaviManeuver>::operator[](int index) const __asm__("FUN_085cd428");

class CSPHNavigationProxy {
public:
    static CSPHNavigationProxy *createProxy(const char *name) __asm__("FUN_08711068");
    static void releaseProxy(const char *name) __asm__("FUN_08711094");
    void removeNotification(CSPHNavigationListener *listener) __asm__("FUN_0871111c");
    void requestNotification(unsigned id, CSPHNavigationListener *listener) __asm__("FUN_087110f4");
    const CHBList<CNaviDestination> &getLastDestinations(int &state) const { state = m_lastDestinationsState; return m_lastDestinations; }
    const CHBList<CNaviDestination> &getRecentRoutes(int &state) const { state = m_recentRoutesState; return m_recentRoutes; }
    const CHBList<CNaviManeuver> &getManeuvers(int &state) const { state = m_maneuversState; return m_maneuvers; }
    const CNaviPosition &getPosition(int &state) const { state = m_positionState; return m_position; }
    const int &getDatabaseAvailable(int &state) const { state = m_databaseAvailableState; return m_databaseAvailable; }
    const int &getDemoMode(int &state) const { state = m_demoModeState; return m_demoMode; }
    const int &getMetricSystem(int &state) const { state = m_metricSystemState; return m_metricSystem; }
    const int &getGuidanceActive(int &state) const { state = m_guidanceActiveState; return m_guidanceActive; }
    const int &getAirDistance(int &state) const { state = m_airDistanceState; return m_airDistance; }
    const CHBString &getCurrentStreet(int &state) const { state = m_currentStreetState; return m_currentStreet; }
    const unsigned char &getDirection(int &state) const { state = m_directionState; return m_direction; }
    const int &getDistance(int &state) const { state = m_distanceState; return m_distance; }
    const int &getTravelTime(int &state) const { state = m_travelTimeState; return m_travelTime; }
    const CHBString &getNextStreet(int &state) const { state = m_nextStreetState; return m_nextStreet; }
    const int &getRoadCalculation(int &state) const { state = m_roadCalculationState; return m_roadCalculation; }
    const int &getAltitude(int &state) const { state = m_altitudeState; return m_altitude; }
    const CHBString &getVersionInfo(int &state) const { state = m_versionInfoState; return m_versionInfo; }
    const int &getReadyToWork(int &state) const { state = m_readyToWorkState; return m_readyToWork; }
    const CHBString &getLanguage(int &state) const { state = m_languageState; return m_language; }

private:
    char m_pad0[108];
    int m_databaseAvailable;
    int m_demoMode;
    char m_pad116[8];
    int m_metricSystem;
    CHBList<CNaviDestination> m_lastDestinations;
    CHBList<CNaviDestination> m_recentRoutes;
    char m_pad176[4];
    int m_guidanceActive;
    int m_airDistance;
    char m_pad188[148];
    CHBString m_currentStreet;
    unsigned char m_direction;
    int m_distance;
    char m_pad348[68];
    int m_travelTime;
    CHBString m_nextStreet;
    char m_pad424[208];
    CHBList<CNaviManeuver> m_maneuvers;
    char m_pad652[4];
    CNaviPosition m_position;
    char m_pad676[108];
    int m_roadCalculation;
    char m_pad788[16];
    int m_altitude;
    CHBString m_versionInfo;
    char m_pad812[676];
    int m_readyToWork;
    char m_pad1492[32];
    CHBString m_language;
    char m_pad1528[108];
    int m_guidanceActiveState;
    char m_pad1640[4];
    int m_nextStreetState;
    int m_currentStreetState;
    int m_recentRoutesState;
    char m_pad1656[4];
    int m_directionState;
    int m_airDistanceState;
    char m_pad1668[8];
    int m_travelTimeState;
    int m_distanceState;
    char m_pad1684[8];
    int m_demoModeState;
    int m_databaseAvailableState;
    char m_pad1700[8];
    int m_metricSystemState;
    char m_pad1712[12];
    int m_lastDestinationsState;
    int m_positionState;
    int m_maneuversState;
    char m_pad1736[4];
    int m_roadCalculationState;
    char m_pad1744[4];
    int m_altitudeState;
    char m_pad1752[4];
    int m_versionInfoState;
    char m_pad1760[76];
    int m_readyToWorkState;
    char m_pad1840[8];
    int m_languageState;
};

class CSPHOnOffNotificationEvent;

class CSPHOnOffListener {
public:
    CSPHOnOffListener();
    virtual ~CSPHOnOffListener();
    virtual void processEvent(const CSPHOnOffNotificationEvent &event) = 0;

private:
    int m_data[3];
};

template <> CHBList<unsigned char>::CHBList();
template <> CHBList<unsigned char>::~CHBList();
template <> const unsigned char &CHBList<unsigned char>::operator[](int index) const __asm__("FUN_0832be04");

class CClockTime {
public:
    CClockTime();
    void get(CClockTime &time, int zone) const __asm__("FUN_08c7c7c4");

    struct {
        unsigned char m_hours;
        unsigned char m_minutes;
        unsigned char m_seconds;
    } m_clock;
    int m_milliseconds;
};

class CSystemUptime {
public:
    CSystemUptime(const CSystemUptime &uptime);
    ~CSystemUptime();
    void get(CClockTime &time) const __asm__("FUN_0876d158");

    int m_0;
    int m_minutes;
    CClockTime m_time;
};

class CSPHOnOffProxy {
public:
    static CSPHOnOffProxy *createProxy(const char *name) __asm__("FUN_087687ec");
    static void releaseProxy(const char *name) __asm__("FUN_08768848");
    void requestNotification(unsigned id, CSPHOnOffListener *listener) __asm__("FUN_087688c0");
    void removeNotification(CSPHOnOffListener *listener) __asm__("FUN_087688e8");
    void requestUptime() __asm__("FUN_08768950");
    void requestResetTimer(const int &mode) __asm__("FUN_08768978");
    void requestSetPersistent(int on) __asm__("FUN_087689ac");
    const CHBList<unsigned char> &getBluetoothAddress(int &state) const { state = m_bluetoothAddressState; return m_bluetoothAddress; }
    const CHBList<unsigned char> &getWlanAddress(int &state) const { state = m_wlanAddressState; return m_wlanAddress; }
    const int &getPersistent(int &state) const { state = m_persistentState; return m_persistent; }
    const CSystemUptime &getUptime(int &state) const { state = m_uptimeState; return m_uptime; }
    const CSystemUptime &getStartTime(int &state) const { state = m_startTimeState; return m_startTime; }

private:
    char m_pad0[100];
    CSystemUptime m_uptime;
    CSystemUptime m_startTime;
    char m_pad132[4];
    CHBList<unsigned char> m_bluetoothAddress;
    CHBList<unsigned char> m_wlanAddress;
    int m_persistent;
    char m_pad172[4];
    int m_startTimeState;
    int m_uptimeState;
    char m_pad184[4];
    int m_bluetoothAddressState;
    int m_wlanAddressState;
    int m_persistentState;
};

class CSPHPersistenceNotificationEvent;

class CSPHPersistenceListener {
public:
    CSPHPersistenceListener();
    virtual ~CSPHPersistenceListener();
    virtual void processEvent(const CSPHPersistenceNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHPersistenceProxy {
public:
    static CSPHPersistenceProxy *createProxy(const char *name) __asm__("FUN_0871951c");
    static void releaseProxy(const char *name) __asm__("FUN_08719578");
    void requestNotification(unsigned id, CSPHPersistenceListener *listener) __asm__("FUN_087195f0");
    void removeNotification(CSPHPersistenceListener *listener) __asm__("FUN_08719618");
    void requestReadBuffer(int nameSpace, const long long key) __asm__("FUN_08719718");
    void requestReadArray(int nameSpace, const long long key) __asm__("FUN_08719804");
    const EngKey &getKey() const { return m_key; }
    const CHBList<char> &getData() const { return m_data; }
    const int &getNameSpace(int &state) const { state = m_nameSpaceState; return m_nameSpace; }
    const EngKey &getKey(int &state) const { state = m_keyState; return m_key; }
    const CHBList<char> &getData(int &state) const { state = m_dataState; return m_data; }
    const CHBList<long> &getArray(int &state) const { state = m_arrayState; return m_array; }

private:
    char m_pad0[112];
    int m_dataState;
    char m_pad116[4];
    int m_arrayState;
    char m_pad124[4];
    int m_nameSpaceState;
    int m_keyState;
    char m_pad136[12];
    int m_nameSpace;
    EngKey m_key;
    char m_pad160[8];
    CHBList<char> m_data;
    char m_pad184[4];
    CHBList<long> m_array;
};

class CSPHSelfDiagnosisTriggerNotificationEvent;

class CSPHSelfDiagnosisTriggerListener {
public:
    CSPHSelfDiagnosisTriggerListener();
    virtual ~CSPHSelfDiagnosisTriggerListener();
    virtual void processEvent(const CSPHSelfDiagnosisTriggerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHSelfDiagnosisTriggerProxy {
public:
    static CSPHSelfDiagnosisTriggerProxy *createProxy(const char *name) __asm__("FUN_091a4e34");
    static void releaseProxy(const char *name) __asm__("FUN_091a4e60");
    void requestNotification(unsigned id, CSPHSelfDiagnosisTriggerListener *listener) __asm__("FUN_091a4ea8");
    void removeNotification(CSPHSelfDiagnosisTriggerListener *listener) __asm__("FUN_091a4ebc");
    void requestSetTelephony(const int &mode) __asm__("FUN_091a4f24");
    void requestSetTuner(const int &mode) __asm__("FUN_091a4f58");
    const int &getTuner(int &state) const { state = m_tunerState; return m_tuner; }
    const int &getTelephony(int &state) const { state = m_telephonyState; return m_telephony; }

private:
    char m_pad0[100];
    int m_telephony;
    int m_tuner;
    int m_telephonyState;
    int m_tunerState;
};

class CSPHSoundNotificationEvent;

class CSPHSoundListener {
public:
    CSPHSoundListener();
    virtual ~CSPHSoundListener();
    virtual void processEvent(const CSPHSoundNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSoundPosition {
public:
    CSoundPosition(const CSoundPosition &other) __asm__("FUN_091a9fac");
    ~CSoundPosition() __asm__("FUN_091a9fc0");

    int m_0;
    short m_value;
};

class CSoundVolumeLimit {
public:
    CSoundVolumeLimit(const CSoundVolumeLimit &other) __asm__("FUN_091aa2a8");
    ~CSoundVolumeLimit() __asm__("FUN_091aa2bc");

    short m_minimum;
    short m_maximum;
};

class CSPHSoundProxy {
public:
    static CSPHSoundProxy *createProxy(const char *name) __asm__("FUN_091ace38");
    static void releaseProxy(const char *name) __asm__("FUN_091ace64");
    void requestNotification(unsigned id, CSPHSoundListener *listener) __asm__("FUN_091acec4");
    void removeNotification(CSPHSoundListener *listener) __asm__("FUN_091aceec");
    void requestVolumeSettings(const int &kind, short value) __asm__("FUN_091acf54");
    void requestSetFader(const int &kind, short value) __asm__("FUN_091ad254");
    void requestSetBalance(const int &kind, short value) __asm__("FUN_091ad354");
    void requestSetGainOffset(const int &source, short value) __asm__("FUN_091ad6a8");
    void requestGainOffset(const int &source) __asm__("FUN_091ad6ec");
    void requestVolume(const int &kind) __asm__("FUN_091acf98");
    const CSoundVolumeLimit &getVolumeLimit(int &state) const { state = m_volumeLimitState; return m_volumeLimit; }
    const int &getMutePin(int &state) const { state = m_mutePinState; return m_mutePin; }
    void requestSoundPosition(const int &kind) __asm__("FUN_091ad7b0");
    const CSoundPosition &getSoundPosition(int &state) const { state = m_soundPositionState; return m_soundPosition; }
    struct GainOffset {
        int source;
        short value;
    };

    int gainOffsetState() const { return m_gainOffsetState; }
    const GainOffset &getGainOffset(int &state) const { state = m_gainOffsetState; return m_gainOffset; }

private:
    char m_pad0[112];
    CSoundPosition m_soundPosition;
    char m_pad120[72];
    GainOffset m_gainOffset;
    CSoundVolumeLimit m_volumeLimit;
    char m_pad204[28];
    int m_mutePin;
    char m_pad236[80];
    int m_soundPositionState;
    char m_pad320[40];
    int m_gainOffsetState;
    char m_pad364[8];
    int m_volumeLimitState;
    char m_pad376[20];
    int m_mutePinState;
};

class CSPHSplashscreenCtrlNotificationEvent;

class CSPHSplashscreenCtrlListener {
public:
    CSPHSplashscreenCtrlListener();
    virtual ~CSPHSplashscreenCtrlListener();
    virtual void processEvent(const CSPHSplashscreenCtrlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHSplashscreenCtrlProxy {
public:
    static CSPHSplashscreenCtrlProxy *createProxy(const char *name) __asm__("FUN_088d3c88");
    static void releaseProxy(const char *name) __asm__("FUN_088d3cb4");
    void requestNotification(unsigned id, CSPHSplashscreenCtrlListener *listener) __asm__("FUN_088d3cfc");
    void removeNotification(CSPHSplashscreenCtrlListener *listener) __asm__("FUN_088d3d10");
    void requestCheckSetSplashscreen() __asm__("FUN_088d3d78");
};

class CSPHTIMTunerNotificationEvent;

class CSPHTIMTunerListener {
public:
    CSPHTIMTunerListener();
    virtual ~CSPHTIMTunerListener();
    virtual void processEvent(const CSPHTIMTunerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CTimMessage {
    CHBString m_name;
    unsigned char m_programme;
    unsigned char m_month;
    unsigned char m_day;
    unsigned char m_startSecond;
    unsigned char m_startMinute;
    unsigned char m_startHour;
    unsigned char m_durationHours;
    unsigned char m_durationMinutes;
    unsigned short m_durationSeconds;
};

struct CTimProgramme {
    unsigned char m_programme;
    unsigned char m_minute;
    unsigned char m_hour;
    int m_active;
};

struct CTimFrequency {
    int m_0;
    unsigned m_frequency;
};

template <> CTimMessage &CHBList<CTimMessage>::operator[](int index) __asm__("FUN_0893dcd4");
template <> CTimFrequency &CHBList<CTimFrequency>::operator[](int index) __asm__("FUN_0893dd0c");
template <> CTimProgramme &CHBList<CTimProgramme>::operator[](int index) __asm__("FUN_0893dd44");

class CSPHTIMTunerProxy {
public:
    static CSPHTIMTunerProxy *createProxy(const char *name) __asm__("FUN_091b8d8c");
    static void releaseProxy(const char *name) __asm__("FUN_091b8db8");
    void requestNotification(unsigned id, CSPHTIMTunerListener *listener) __asm__("FUN_091b8e18");
    void removeNotification(CSPHTIMTunerListener *listener) __asm__("FUN_091b8e40");
    struct Play {
        int state;
        unsigned short position;
    };
    struct Signal {
        unsigned char level;
        unsigned char quality;
    };
    struct Memory {
        unsigned char used;
        int full;
    };

    CHBList<CTimMessage> &getMessages(int &state) { state = m_messagesState; return m_messages; }
    CHBList<CTimProgramme> &getProgrammes(int &state) { state = m_programmesState; return m_programmes; }
    const Play &getPlay(int &state) const { state = m_playState; return m_play; }
    const Signal &getSignal(int &state) const { state = m_signalState; return m_signal; }
    const Memory &getMemory(int &state) const { state = m_memoryState; return m_memory; }

private:
    char m_pad0[100];
    CHBList<CTimMessage> m_messages;
    CHBList<CTimProgramme> m_programmes;
    Play m_play;
    Signal m_signal;
    char m_pad158[6];
    Memory m_memory;
    int m_messagesState;
    int m_playState;
    int m_programmesState;
    int m_signalState;
    char m_pad188[4];
    int m_memoryState;
};

class CSPHTIMTunerEngineeringNotificationEvent;

class CSPHTIMTunerEngineeringListener {
public:
    CSPHTIMTunerEngineeringListener();
    virtual ~CSPHTIMTunerEngineeringListener();
    virtual void processEvent(const CSPHTIMTunerEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHTIMTunerEngineeringProxy {
public:
    static CSPHTIMTunerEngineeringProxy *createProxy(const char *name) __asm__("FUN_091babd4");
    static void releaseProxy(const char *name) __asm__("FUN_091bac00");
    void requestNotification(unsigned id, CSPHTIMTunerEngineeringListener *listener) __asm__("FUN_091bac48");
    void removeNotification(CSPHTIMTunerEngineeringListener *listener) __asm__("FUN_091bac5c");
    void requestCommand(int command, int a, int b) __asm__("FUN_091bacf8");
    void requestSetMode(int mode) __asm__("FUN_091bacc4");
    CHBList<CTimFrequency> &getFrequencies(int &state) { state = m_frequenciesState; return m_frequencies; }
    const int &getActive(int &state) const { state = m_activeState; return m_active; }

private:
    char m_pad0[100];
    CHBList<CTimFrequency> m_frequencies;
    int m_active;
    int m_frequenciesState;
    int m_activeState;
};

class CSPHTVTunerNotificationEvent;

class CSPHTVTunerListener {
public:
    CSPHTVTunerListener();
    virtual ~CSPHTVTunerListener();
    virtual void processEvent(const CSPHTVTunerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

struct CTvStation {
    CHBString m_name;
    int m_id;
    int m_tvType;
    int m_area;
};

struct CTvCurrentStation {
    CHBString m_name;
    int m_id;
    int m_tvType;
    int m_area;
    CHBString m_programme;
};

template <> CHBList<CTvStation>::CHBList();
template <> CHBList<CTvStation>::~CHBList();
template <> const CTvStation &CHBList<CTvStation>::operator[](int index) const __asm__("FUN_08945b30");

class CSPHTVTunerProxy {
public:
    static CSPHTVTunerProxy *createProxy(const char *name) __asm__("FUN_091c0f08");
    static void releaseProxy(const char *name) __asm__("FUN_091c0f34");
    void requestNotification(unsigned id, CSPHTVTunerListener *listener) __asm__("FUN_091c0f94");
    void removeNotification(CSPHTVTunerListener *listener) __asm__("FUN_091c0fbc");

    int getTunerStateState() const { return m_tunerStateState; }
    int getStationsState() const { return m_stationsState; }
    int getCurrentStationState() const { return m_currentStationState; }
    int getSourceState() const { return m_sourceState; }
    int getNormAreaState() const { return m_normAreaState; }
    int getAudioFormatState() const { return m_audioFormatState; }
    int getTerminalModeState() const { return m_terminalModeState; }
    int getKeyPanelStateState() const { return m_keyPanelStateState; }
    int getDiversityStateState() const { return m_diversityStateState; }
    int getAv1NormState() const { return m_avNormStates[0]; }
    int getFieldStrengthState() const { return m_fieldStrengthState; }
    const int &getTunerState(int &state) const { state = m_tunerStateState; return m_tunerState; }
    const CHBList<CTvStation> &getStations(int &state) const { state = m_stationsState; return m_stations; }
    const CTvCurrentStation &getCurrentStation(int &state) const { state = m_currentStationState; return m_currentStation; }
    int getSource(int &state) const { state = m_sourceState; return m_source; }
    int getNormArea(int &state) const { state = m_normAreaState; return m_normArea; }
    int getAudioFormat(int &state) const { state = m_audioFormatState; return m_audioFormat; }
    int getFieldStrength(int &state) const { state = m_fieldStrengthState; return m_fieldStrength; }
    int getTerminalMode(int &state) const { state = m_terminalModeState; return m_terminalMode; }
    int getKeyPanelState(int &state) const { state = m_keyPanelStateState; return m_keyPanelState; }
    int getDiversityState(int &state) const { state = m_diversityStateState; return m_diversityState; }
    int getAv1Norm(int &state) const { state = m_avNormStates[0]; return m_av1Norm; }
    int getAv2Norm(int &state) const { state = m_avNormStates[1]; return m_av2Norm; }

private:
    char m_pad0[100];
    int m_tunerState;
    CHBList<CTvStation> m_stations;
    CTvCurrentStation m_currentStation;
    char m_pad152[60];
    int m_source;
    int m_normArea;
    int m_audioFormat;
    char m_pad224[4];
    int m_fieldStrength;
    int m_terminalMode;
    char m_pad236[4];
    int m_keyPanelState;
    int m_diversityState;
    char m_pad248[32];
    int m_av1Norm;
    int m_av2Norm;
    char m_pad288[192];
    int m_tunerStateState;
    int m_stationsState;
    int m_currentStationState;
    int m_sourceState;
    int m_normAreaState;
    int m_audioFormatState;
    int m_terminalModeState;
    int m_keyPanelStateState;
    int m_diversityStateState;
    char m_pad516[4];
    int m_avNormStates[2];
    char m_pad528[20];
    int m_fieldStrengthState;
};

class CSPHTelephonyNotificationEvent;

class CSPHTelephonyListener {
public:
    CSPHTelephonyListener();
    virtual ~CSPHTelephonyListener();
    virtual void processEvent(const CSPHTelephonyNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CTelephonyState {
public:
    CTelephonyState(const CTelephonyState &other);
    ~CTelephonyState();

    int m_state;
    int m_mode;
};

struct CTelephonyNetwork {
    CHBString m_provider;
    CHBString m_country;
    int m_code;
};

class CTelephonyTemperature {
public:
    CTelephonyTemperature(const CTelephonyTemperature &other);
    ~CTelephonyTemperature();

    short m_value;
    int m_state;
};

struct CTelephonyCall {
    int m_id;
    int m_state;
    int m_8[7];
};
template <> CHBList<CTelephonyCall>::CHBList(const CHBList<CTelephonyCall> &other);
template <> CHBList<CTelephonyCall>::~CHBList();
template <> CTelephonyCall &CHBList<CTelephonyCall>::operator[](int index) __asm__("FUN_0882c740");

class CTelephonyLock {
public:
    CTelephonyLock(const CTelephonyLock &other);
    ~CTelephonyLock();

    int m_state;
    int m_retries;
};

class CTelephonyIdentities {
public:
    CTelephonyIdentities(const CTelephonyIdentities &other);
    ~CTelephonyIdentities();

    CHBString m_imsi;
    CHBString m_simId;
    CHBString m_nadImei;
    CHBString m_meImei;
    int m_16;
    int m_imsiState;
    int m_simIdState;
    int m_nadImeiState;
    int m_meImeiState;
    int m_36;
};

class CSPHTelephonyProxy {
public:
    static CSPHTelephonyProxy *createProxy(const char *name) __asm__("FUN_08731890");
    static void releaseProxy(const char *name) __asm__("FUN_087318ec");
    void requestNotification(unsigned id, CSPHTelephonyListener *listener) __asm__("FUN_08731964");
    void removeNotification(CSPHTelephonyListener *listener) __asm__("FUN_0873198c");
    int requestAcceptCall(CSPHTelephonyListener *listener, const int &mode) __asm__("FUN_08731bbc");
    void requestTelPower(CSPHTelephonyListener *listener, const int &on) __asm__("FUN_08731ff8");
    bool isStateValid() const { return m_stateState == 2; }
    int networkState() const { return m_networkState; }
    int identitiesState() const { return m_identitiesState; }
    const CTelephonyState &getState(int &state) const { state = m_stateState; return m_state; }
    const int &getSignalQuality(int &state) const { state = m_signalQualityState; return m_signalQuality; }
    const int &getRegisterState(int &state) const { state = m_registerStateState; return m_registerState; }
    const int &getNetworkType(int &state) const { state = m_networkTypeState; return m_networkType; }
    const int &getMuteState(int &state) const { state = m_muteStateState; return m_muteState; }
    const int &getNadState(int &state) const { state = m_nadStateState; return m_nadState; }
    const int &getLineState(int &state) const { state = m_lineStateState; return m_lineState; }
    const int &getHandsfreeMode(int &state) const { state = m_handsfreeModeState; return m_handsfreeMode; }
    const CTelephonyTemperature &getTemperature(int &state) const { state = m_temperatureState; return m_temperature; }
    const CHBList<CTelephonyCall> &getCalls(int &state) const { state = m_callsState; return m_calls; }
    int signalQualityState() const { return m_signalQualityState; }
    int registerStateState() const { return m_registerStateState; }
    int networkTypeState() const { return m_networkTypeState; }
    int muteStateState() const { return m_muteStateState; }
    const CTelephonyLock &getLock(int &state) const { state = m_lockState; return m_lock; }
    const CTelephonyNetwork &getNetwork(int &state) const { state = m_networkState; return m_network; }
    const CTelephonyIdentities &getIdentities(int &state) const { state = m_identitiesState; return m_identities; }

private:
    char m_pad0[100];
    CTelephonyState m_state;
    char m_pad108[8];
    int m_nadState;
    CTelephonyTemperature m_temperature;
    CTelephonyLock m_lock;
    int m_signalQuality;
    int m_registerState;
    char m_pad144[12];
    CTelephonyNetwork m_network;
    int m_networkType;
    CTelephonyIdentities m_identities;
    CHBList<CTelephonyCall> m_calls;
    char m_pad260[16];
    int m_lineState;
    int m_handsfreeMode;
    int m_muteState;
    char m_pad288[132];
    int m_stateState;
    int m_lockState;
    int m_registerStateState;
    int m_lineStateState;
    int m_networkState;
    int m_handsfreeModeState;
    int m_muteStateState;
    int m_callsState;
    char m_pad452[4];
    int m_nadStateState;
    int m_signalQualityState;
    int m_networkTypeState;
    int m_identitiesState;
    char m_pad472[8];
    int m_temperatureState;
};

class CSPHTmcNotificationEvent;

class CSPHTmcListener {
public:
    CSPHTmcListener();
    virtual ~CSPHTmcListener();
    virtual void processEvent(const CSPHTmcNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHTmcProxy {
public:
    static CSPHTmcProxy *createProxy(const char *name) __asm__("FUN_0906b4c4");
    static void releaseProxy(const char *name) __asm__("FUN_0906b4f0");
    void requestNotification(unsigned id, CSPHTmcListener *listener) __asm__("FUN_0906b550");
    void removeNotification(CSPHTmcListener *listener) __asm__("FUN_0906b578");
    const int &getReceptionState(int &state) const { state = m_receptionStateState; return m_receptionState; }
    const int &getMessageCount(int &state) const { state = m_messageCountState; return m_messageCount; }
    const int &getEngineeringMode(int &state) const { state = m_engineeringModeState; return m_engineeringMode; }

private:
    char m_pad0[100];
    int m_receptionState;
    int m_messageCount;
    char m_pad108[12];
    int m_engineeringMode;
    char m_pad124[8];
    int m_receptionStateState;
    int m_messageCountState;
    char m_pad140[12];
    int m_engineeringModeState;
};

class CSPHTmcEngineeringNotificationEvent;

class CSPHTmcEngineeringListener {
public:
    CSPHTmcEngineeringListener();
    virtual ~CSPHTmcEngineeringListener();
    virtual void processEvent(const CSPHTmcEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHTmcEngineeringProxy {
public:
    static CSPHTmcEngineeringProxy *createProxy(const char *name) __asm__("FUN_0906d624");
    static void releaseProxy(const char *name) __asm__("FUN_0906d680");
    void removeNotification(CSPHTmcEngineeringListener *listener) __asm__("FUN_0906d6f4");
    void requestNotification(unsigned id, CSPHTmcEngineeringListener *listener) __asm__("FUN_0906d6e0");
    void requestTmcDisabled() __asm__("FUN_0906d7d0");
    void requestSetTmcDisabled(int disabled, int stored) __asm__("FUN_0906d790");
    const int &getSetResult() const { return m_setResult; }
    const int &getDisabled() const { return m_disabled; }

private:
    char m_pad0[108];
    int m_setResult;
    int m_disabled;
};

class CSPHWavePlayerNotificationEvent;

class CSPHWavePlayerListener {
public:
    CSPHWavePlayerListener();
    virtual ~CSPHWavePlayerListener();
    virtual void processEvent(const CSPHWavePlayerNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPHWavePlayerProxy {
public:
    static CSPHWavePlayerProxy *createProxy(const char *name) __asm__("FUN_091c6830");
    static void releaseProxy(const char *name) __asm__("FUN_091c685c");
    void requestSetVolume(unsigned char volume) __asm__("FUN_091c6934");
};

class CSPProfMgrEngineeringNotificationEvent;

class CSPProfMgrEngineeringListener {
public:
    CSPProfMgrEngineeringListener();
    virtual ~CSPProfMgrEngineeringListener();
    virtual void processEvent(const CSPProfMgrEngineeringNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSPProfMgrEngineeringProxy {
public:
    static CSPProfMgrEngineeringProxy *createProxy(const char *name) __asm__("FUN_091d2c34");
    static void releaseProxy(const char *name) __asm__("FUN_091d2c60");
    void removeNotification(CSPProfMgrEngineeringListener *listener) __asm__("FUN_091d2cbc");
    void requestSetVolume(unsigned char volume) __asm__("FUN_091c6934");
    void requestNotification(unsigned id, CSPProfMgrEngineeringListener *listener) __asm__("FUN_091d2ca8");
    void requestCancelImport(int cancel) __asm__("FUN_091d2d24");
    const int &getCancelling(int &state) const { state = m_cancellingState; return m_cancelling; }

private:
    char m_pad0[100];
    int m_cancelling;
    int m_cancellingState;
};

class CSPSwdlDevCtrlNotificationEvent;

class CSPSwdlDevCtrlListener {
public:
    CSPSwdlDevCtrlListener();
    virtual ~CSPSwdlDevCtrlListener();
    virtual void processEvent(const CSPSwdlDevCtrlNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CDmsStringList {
public:
    CDmsStringList(const CDmsStringList &list);
    ~CDmsStringList();
    int count() const { return m_count; }
    CHBString &operator[](int index) __asm__("FUN_080643b4");

private:
    int m_count;
    int m_data[3];
};

class CSPSwdlDevCtrlProxy {
public:
    static CSPSwdlDevCtrlProxy *createProxy(const char *name) __asm__("FUN_086c2c58");
    static void releaseProxy(const char *name) __asm__("FUN_086c2cb4");
    void requestNotification(unsigned id, CSPSwdlDevCtrlListener *listener) __asm__("FUN_086c2d2c");
    void removeNotification(CSPSwdlDevCtrlListener *listener) __asm__("FUN_086c2d54");
    void removeNotification(unsigned id, CSPSwdlDevCtrlListener *listener) __asm__("FUN_086c2d40");

    int requestVersion(CSPSwdlDevCtrlListener *listener) __asm__("FUN_086c30ec");
    int requestDeviceVersions(CSPSwdlDevCtrlListener *listener, const int &device) __asm__("FUN_086c3304");
    int requestDownload(CSPSwdlDevCtrlListener *listener, unsigned short device) __asm__("FUN_086c304c");

    int getDeviceVersions(int &state) const { state = m_deviceVersionsState; return m_deviceVersions; }
    const CDmsStringList &getImageNames(int &state) const { state = m_imageNamesState; return m_imageNames; }
    const CHBList<int> &getImageVersions(int &state) const { state = m_imageVersionsState; return m_imageVersions; }
    const CHBString &getMainUnitVersion(int &state) const { state = m_mainUnitVersionState; return m_mainUnitVersion; }

    const int &getDownloadState(int &state) const { state = m_downloadStateState; return m_downloadState; }
    const CHBList<int> &getWaitingDevices(int &state) const { state = m_waitingDevicesState; return m_waitingDevices; }
    const CHBList<int> &getFailedDevices(int &state) const { state = m_failedDevicesState; return m_failedDevices; }

    char m_pad0[104];
    int m_downloadState;
    char m_pad108[8];
    CHBList<int> m_waitingDevices;
    CHBList<int> m_failedDevices;
    char m_pad148[24];
    int m_waitingDevicesState;
    char m_pad176[4];
    int m_downloadStateState;
    char m_pad184[4];
    int m_failedDevicesState;
    char m_pad192[52];
    int m_mainUnitVersionState;
    int m_248;
    char m_pad252[12];
    int m_imageNamesState;
    int m_268;
    int m_imageVersionsState;
    int m_deviceVersionsState;
    char m_pad280[16];
    CDmsStringList m_imageNames;
    char m_pad312[68];
    CHBString m_mainUnitVersion;
    char m_pad384[12];
    int m_deviceVersions;
    char m_pad400[16];
    CHBList<int> m_imageVersions;
};

#endif
