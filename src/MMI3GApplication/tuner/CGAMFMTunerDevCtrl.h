#ifndef CGAMFMTUNERDEVCTRL_H
#define CGAMFMTUNERDEVCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CGAMFMTunerConfig.h"

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();
    virtual int mostEvent();

private:
    int m_4[3];
};

struct CTunerIntProperty {
    int getValue() const __asm__("FUN_0809d03c");

    int m_0[6];
};

struct CTunerUnsignedProperty {
    unsigned getValue() const __asm__("FUN_0809d514");

    int m_0[6];
};

struct CTunerShortProperty {
    int getParameter() const __asm__("FUN_0809d2a8");
    unsigned short getValue() const { return getParameter(); }

    int m_0[6];
};

struct CTunerBoolProperty {
    int getValue() const __asm__("FUN_0809e6ec");

    int m_0[6];
};

struct CTunerTextProperty {
    const CHBString &getText() const __asm__("FUN_08c57118");

    int m_0[6];
};

struct CTunerTriggerField {
    int isRunning(unsigned position) const __asm__("FUN_08c58078");

    int m_0[6];
};

struct CTunerArrayParameter {
    int m_0[4];
};

struct CTunerFunction {
    virtual ~CTunerFunction();
    virtual int getClassId() const = 0;
    virtual void prepare() = 0;

    void addListener(CMostEventClient &listener) __asm__("FUN_08c6dc20");
    void removeListener(CMostEventClient &listener) __asm__("FUN_08c6e32c");
    int setFunctionId(unsigned short functionId) __asm__("FUN_08c6d950");
    int send() __asm__("FUN_08c6d43a");
    unsigned short id() const __asm__("FUN_08186e88");
    void abort(unsigned short session) __asm__("FUN_08c68c40");

    char m_4[420];
};

struct CTunerWavebandFunction : public CTunerFunction {
    int m_position;
    CTunerIntProperty m_waveband;
    CTunerIntProperty m_subWavebandFM;
    CTunerIntProperty m_subWavebandAM;
};

struct CTunerStationInfoFunction : public CTunerFunction {
    int m_position;
    CTunerTextProperty m_name;
    char m_1[48];
    CTunerUnsignedProperty m_frequency;
    char m_2[24];
    CTunerShortProperty m_programId;
    char m_3[36];
    CTunerIntProperty m_quality;
};

struct CTunerSeekFunction : public CTunerFunction {
    CTunerIntProperty m_mode;
};

struct CTunerTPSwitchFunction : public CTunerFunction {
    CTunerBoolProperty m_on;
};

struct CTunerRDSSwitchFunction : public CTunerFunction {
    CTunerBoolProperty m_on;
};

struct CTunerREGFunction : public CTunerFunction {
    CTunerIntProperty m_mode;
};

struct CTunerTAInfoFunction : public CTunerFunction {
    CTunerTextProperty m_text;
};

struct CTunerTAMessageFunction : public CTunerFunction {
    CTunerBoolProperty m_on;
};

struct CTunerPTY31MessageFunction : public CTunerFunction {
    CTunerBoolProperty m_on;
};

struct CTunerRadiotextFunction : public CTunerFunction {
    CTunerTextProperty m_title;
    char m_1[24];
    CTunerTextProperty m_text;
};

struct CTunerPresetsFunction : public CTunerFunction {
    void requestWindow(unsigned char size) __asm__("FUN_084ef7c8");
    int getPosition(const CTunerArrayParameter &array, int index) const __asm__("FUN_08c6248c");

    unsigned char m_windowSize;
    char m_1[63];
    CTunerArrayParameter m_array;
};

struct CTunerRegionCodeFunction : public CTunerFunction {
    CTunerIntProperty m_code;
};

struct CTunerRegionCodeInfoFunction : public CTunerFunction {
    int requestGet() __asm__("FUN_084e35a4");

    int m_position;
    CTunerIntProperty m_weatherband;
    CTunerUnsignedProperty m_maximumLW;
    CTunerUnsignedProperty m_minimumLW;
    CTunerUnsignedProperty m_stepLW;
    CTunerUnsignedProperty m_maximumAM;
    CTunerUnsignedProperty m_minimumAM;
    CTunerUnsignedProperty m_stepAM;
    CTunerUnsignedProperty m_maximumSW;
    CTunerUnsignedProperty m_minimumSW;
    CTunerUnsignedProperty m_stepSW;
    CTunerUnsignedProperty m_maximumFM;
    CTunerUnsignedProperty m_minimumFM;
    CTunerUnsignedProperty m_stepFM;
};

struct CTunerStationsFunction : public CTunerFunction {
    void requestWindow(unsigned char size) __asm__("FUN_084ef2f8");
    int getPosition(const CTunerArrayParameter &array, int index) const __asm__("FUN_08c6248c");

    unsigned char m_windowSize;
    char m_1[63];
    CTunerArrayParameter m_array;
};

struct CTunerDTStationsFunction : public CTunerFunction {
    void requestWindow(unsigned char size) __asm__("FUN_084efe34");
    int getPosition(const CTunerArrayParameter &array, int index) const __asm__("FUN_08c6248c");

    unsigned char m_windowSize;
    char m_1[63];
    CTunerArrayParameter m_array;
};

struct CTunerPTY31SwitchFunction : public CTunerFunction {
    int requestGet() __asm__("FUN_084e4794");
    int sendDelayed(int delayed) __asm__("FUN_08c5b6ac");

    CTunerBoolProperty m_on;
};

struct CTunerLastSituationFunction : public CTunerFunction {
    int requestGet() __asm__("FUN_084e4c08");

    CTunerUnsignedProperty m_frequencyFM;
    CTunerUnsignedProperty m_frequencyLW;
    CTunerUnsignedProperty m_frequencyAM;
    CTunerUnsignedProperty m_frequencySW;
};

struct CTunerDiversityModeFunction : public CTunerFunction {
    CTunerIntProperty m_mode;
};

struct CTunerDTStationsTriggerFunction : public CTunerFunction {
    CTunerTriggerField m_trigger;
};

struct CTunerATStationsTriggerFunction : public CTunerFunction {
    CTunerTriggerField m_trigger;
};

struct CTunerDTStationsDCFunction : public CTunerFunction {
    void requestWindow(unsigned char size) __asm__("FUN_084ee81c");
    int getPosition(const CTunerArrayParameter &array, int index) const __asm__("FUN_08c6248c");

    unsigned char m_windowSize;
    char m_1[63];
    CTunerArrayParameter m_array;
};

struct CTunerFBlockNameFunction : public CTunerFunction {
    int requestGet() __asm__("FUN_084e8384");

    CTunerTextProperty m_name;
};

struct CTunerPTYSeekFunction : public CTunerFunction {
    CTunerIntProperty m_mode;
};

struct CTunerFunctionIdList {
    CTunerFunctionIdList(const CTunerFunctionIdList &other);
    ~CTunerFunctionIdList();
    int find(const unsigned short &functionId) const __asm__("FUN_080642d0");

    int m_0[4];
};

class CTunerLogDevice {
public:
    static CTunerLogDevice *create(unsigned char instance, CMostEventClient *client, int mode) __asm__("FUN_08348670");
    CTunerFunctionIdList getFunctionIds() const __asm__("FUN_083481c0");
    CTunerWavebandFunction *getATWaveband() __asm__("FUN_084ec22c");
    CTunerStationInfoFunction *getATStationInfo() __asm__("FUN_084ec240");
    CTunerSeekFunction *getATSeek() __asm__("FUN_084ec254");
    CTunerFunction *getATPI() __asm__("FUN_084ec268");
    CTunerTPSwitchFunction *getTPSwitch() __asm__("FUN_084ec290");
    CTunerRDSSwitchFunction *getRDSSwitch() __asm__("FUN_084ec2a4");
    CTunerREGFunction *getREG() __asm__("FUN_084ec2b8");
    CTunerFunction *getAutostore() __asm__("FUN_084ec2e0");
    CTunerTAInfoFunction *getTAInfo() __asm__("FUN_084ec2f4");
    CTunerTAMessageFunction *getTAMessage() __asm__("FUN_084ec308");
    CTunerPTY31MessageFunction *getPTY31Message() __asm__("FUN_084ec31c");
    CTunerRadiotextFunction *getRadiotext() __asm__("FUN_084ec330");
    CTunerPresetsFunction *getATPresetsFreq() __asm__("FUN_084ec358");
    CTunerRegionCodeFunction *getATRegionCode() __asm__("FUN_084ec36c");
    CTunerRegionCodeInfoFunction *getATRegionCodeInfo() __asm__("FUN_084ec380");
    CTunerFunction *getDTTPSelection() __asm__("FUN_084ec394");
    CTunerFunction *getTPStatus() __asm__("FUN_084ec3a8");
    CTunerStationsFunction *getATStations() __asm__("FUN_084ec3bc");
    CTunerFunction *getTMCStatus() __asm__("FUN_084ec3d0");
    CTunerDTStationsFunction *getDTStationsFreq() __asm__("FUN_084ec3e4");
    CTunerFunction *getTestData() __asm__("FUN_084ec40c");
    CTunerPTY31SwitchFunction *getPTY31Switch() __asm__("FUN_084ec434");
    CTunerFunction *getPTY31Escape() __asm__("FUN_084ec448");
    CTunerLastSituationFunction *getATLastSituation() __asm__("FUN_084ec45c");
    CTunerLastSituationFunction *getATHDLastSituation() __asm__("FUN_084ec470");
    CTunerFunction *getAntennaSwitch() __asm__("FUN_084ec484");
    CTunerDiversityModeFunction *getDiversityMode() __asm__("FUN_084ec498");
    CTunerFunction *getATHDGeneralInfo() __asm__("FUN_084ec4ac");
    CTunerFunction *getATHDMetaData() __asm__("FUN_084ec4c0");
    CTunerFunction *getATHDAudioType() __asm__("FUN_084ec4d4");
    CTunerFunction *getATHDCurrentProgramService() __asm__("FUN_084ec4e8");
    CTunerFunction *getATHDBlendingSettings() __asm__("FUN_084ec4fc");
    CTunerFunction *getATEngModeInfo() __asm__("FUN_084ec510");
    CTunerFunction *getATPowerSupplyAntenna() __asm__("FUN_084ec524");
    CTunerFunction *getATPowerSupplyAntennaStatus() __asm__("FUN_084ec538");
    CTunerFunction *getATShortTermAntennaDiagnostics() __asm__("FUN_084ec54c");
    CTunerFunction *getATForceCommonFrequency() __asm__("FUN_084ec560");
    CTunerDTStationsTriggerFunction *getDTStationsTrigger() __asm__("FUN_084ec574");
    CTunerATStationsTriggerFunction *getATStationsTrigger() __asm__("FUN_084ec588");
    CTunerFunction *getATEngModeInfoDC() __asm__("FUN_084ec59c");
    CTunerDTStationsDCFunction *getDTStationsDC() __asm__("FUN_084ec5b0");
    CTunerFunction *getATHDGeneralInfoDC() __asm__("FUN_084ec5c4");
    CTunerFunction *getATHDMetaDataDC() __asm__("FUN_084ec5d8");
    CTunerFunction *getATHDAudioTypeDC() __asm__("FUN_084ec5ec");
    CTunerFunction *getATHDSelectProgramServiceDC() __asm__("FUN_084ec600");
    CTunerFBlockNameFunction *getFBlockName() __asm__("FUN_084ec614");
    CTunerFunction *getDiagSwitch() __asm__("FUN_084ec628");
    CTunerFunction *getDiagFieldStrength() __asm__("FUN_084ec63c");
    CTunerFunction *getDiagFrequency() __asm__("FUN_084ec650");
    CTunerFunction *getDiagAntennaState() __asm__("FUN_084ec664");
    CTunerFunction *getStereoStatus() __asm__("FUN_084ec678");
    CTunerFunction *getDiagPMBusCommand() __asm__("FUN_084ec68c");
    CTunerFunction *getDiagAntennaSwitch() __asm__("FUN_084ec6a0");
    CTunerFunction *getHDStationInfo() __asm__("FUN_084ec6b4");
    CTunerFunction *getHDStatus() __asm__("FUN_084ec6c8");
    CTunerFunction *getHDBlending() __asm__("FUN_084ec70c");
    CTunerFunction *getAntennaAvailability() __asm__("FUN_084ec76c");
    CTunerFunction *getSeekThresholds() __asm__("FUN_084ec784");
    CTunerPTYSeekFunction *getATPTYSeek() __asm__("FUN_084ec79c");
    CTunerFunction *getTunerOccupiedState() __asm__("FUN_084ec7b4");
    CTunerFunction *getStationsUpdate() __asm__("FUN_084ec7fc");
    void removeClient(CMostEventClient *client) __asm__("FUN_08c6f068");
    void setNotificationCheck(int enabled) __asm__("FUN_08c6f944");
    unsigned char instanceId() const { return m_instanceId; }

private:
    char m_0[64];
    unsigned char m_instanceId;
};

struct STunerFrequencyRange {
    STunerFrequencyRange &operator=(const STunerFrequencyRange &other) __asm__("FUN_08445d0c");

    int m_minimum;
    int m_maximum;
    int m_step;
    CHBString m_unit;
};

struct STunerRegion {
    STunerRegion &operator=(const STunerRegion &other) __asm__("FUN_08445dd0");

    STunerFrequencyRange m_fm;
    STunerFrequencyRange m_sw;
    STunerFrequencyRange m_lw;
    STunerFrequencyRange m_am;
    STunerFrequencyRange m_wb;
};

struct STunerProgramId {
    int matches(const int &programId, const int &regional) const __asm__("FUN_08f6cc28");

    int m_value;
};

struct STunerStation {
    STunerStation();
    ~STunerStation();
    STunerStation &operator=(const STunerStation &other) __asm__("FUN_08445fb0");

    int m_frequency;
    STunerProgramId m_programId;
};

struct STunerDistance {
    CHBString toString() const __asm__("FUN_0834558c");

    int m_hasDistance;
    int m_distance;
    int m_hasBargraph;
    int m_bargraph;
};

struct STunerFrequencies {
    int m_fm;
    int m_1;
    int m_sw;
    int m_lw;
    int m_am;
};

struct STunerFrequencyRequest {
    unsigned m_frequency;
    int m_station;
};

class CTunerProperties {
public:
    CTunerProperties(class CGAMFMTunerDevCtrl *devCtrl);
    ~CTunerProperties();
    void setDeviceState(const int &state) __asm__("FUN_08447694");
    void setProfileState(const int &state) __asm__("FUN_08447654");
    void setAvailable(unsigned char available) __asm__("FUN_084475ac");
    void resetStation() __asm__("FUN_08364828");
    void statusLastSituation(const int &regionMode, const int &frequencyFix, const int &trafficSwitch, const int &waveband,
                             const int &frequencyFM, const int &frequencySW, const int &frequencyLW,
                             const int &frequencyAM, const int &hdMode, const int &diversityMode) __asm__("FUN_083644c0");
    void updateStations() __asm__("FUN_08364dec");
    void updateLastFrequencies() __asm__("FUN_08364adc");
    void requestFrequency(const struct STunerFrequencyRequest &frequency) __asm__("FUN_083640fc");
    unsigned char getAnnouncement() const { return m_announcement; }
    const STunerFrequencies &getFrequencies() const { return m_frequencies; }
    int isProfileComplete() const { return m_profileComplete; }
    STunerRegion &getRegion() { return m_region; }
    const CHBString &getBlockName() const { return m_blockName; }

    char m_0[232];
    unsigned char m_announcement;
    char m_1[131];
    STunerFrequencies m_frequencies;
    int m_profileComplete;
    int m_2;
    STunerRegion m_region;
    char m_3[164];
    class CGAMFMTunerDevCtrl *m_devCtrl;
    CHBString m_blockName;
};

class CTunerRequestQueue {
public:
    CTunerRequestQueue(class CGAMFMTunerDevCtrl *devCtrl);
    ~CTunerRequestQueue();
    int &getPending() { return m_pending; }

    char m_0[140];
    int m_pending;
    char m_1[12];
};

struct STunerHDProgram {
    int m_frequency;
    int m_station;
    unsigned char m_programMask;
};

class CTunerCallbacks {
public:
    CTunerCallbacks(class CGAMFMTunerDevCtrl *devCtrl);
    ~CTunerCallbacks();
    void selectHDProgram(const STunerHDProgram &program) __asm__("FUN_083637e0");

    char m_0[148];
    class CGAMFMTunerDevCtrl *m_devCtrl;
};

class CTunerEngineeringData {
public:
    CTunerEngineeringData(class CGAMFMTunerDevCtrl *devCtrl);
    ~CTunerEngineeringData();

    char m_0[148];
};

struct CTunerInstanceList {
    CTunerInstanceList();
    ~CTunerInstanceList();
    int count() const { return m_count; }
    int find(const unsigned char &instance) const __asm__("FUN_08346f6c");
    unsigned char &operator[](int index) __asm__("FUN_08085ef4");

    int m_count;
    int m_4[3];
};

struct CTunerTriedList {
    CTunerTriedList();
    ~CTunerTriedList();
    int &operator[](int index) __asm__("FUN_08113974");
    void resize(int count, const int &value) __asm__("FUN_083487d4");
    void append(const int &value) __asm__("FUN_08116270");

    int m_0[4];
};

struct CTunerReadyFlag {
    int isSet() const { return m_value; }

    int m_value;
};

struct CTunerAudioStates {
    int m_request;
    int m_response;
};

class CTunerAudioManagement {
public:
    static CTunerAudioManagement *getProxy(const char *name) __asm__("FUN_0839075c");
    int isReady() const { return m_ready.isSet(); }
    int getState() const { return m_state; }
    int isAvailable() const
    {
        int available = 0;
        if (m_state == 2 && m_ready.isSet())
            available = 1;
        return available;
    }

    char m_0[100];
    CTunerReadyFlag m_ready;
    char m_1[132];
    int m_state;
    char m_2[12];
    CTunerAudioStates m_states;
    char m_3[20];
    int m_source;
    int m_4;
    int m_sink;
};

class CTunerInformationHandler {
public:
    CTunerInformationHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerLogDevice *device);
    ~CTunerInformationHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_0835ffac");

    int m_0[4];
};

class CTunerPTY31Handler {
public:
    CTunerPTY31Handler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerLogDevice *device);
    ~CTunerPTY31Handler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_0835d3c4");

    int m_0[8];
};

class CTunerTAHandler {
public:
    CTunerTAHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerLogDevice *device);
    ~CTunerTAHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_0835da4c");

    int m_0[8];
};

class CTunerSwitchHandler {
public:
    CTunerSwitchHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerCallbacks *callbacks,
                        CTunerLogDevice *device);
    ~CTunerSwitchHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_0835e7f4");

    int m_0[5];
};

class CTunerStationHandler {
public:
    CTunerStationHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerCallbacks *callbacks,
                         CTunerLogDevice *device);
    ~CTunerStationHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_08360730");

    int m_0[5];
};

class CTunerExclusiveHandler {
public:
    CTunerExclusiveHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerProperties *properties, CTunerLogDevice *device);
    ~CTunerExclusiveHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_08362f64");
    void setAudibleSink(int sink) { m_audibleSink = sink; }
    void setAudible(const int &announcement) __asm__("FUN_08361fc0");

    int m_0[7];
    int m_audibleSink;
    int m_1;
};

class CTunerEngineeringHandler {
public:
    CTunerEngineeringHandler(class CGAMFMTunerDevCtrl *devCtrl, CTunerRequestQueue *queue, CTunerEngineeringData *data,
                             CTunerLogDevice *device);
    ~CTunerEngineeringHandler();
    void setDevice(CTunerLogDevice *device) __asm__("FUN_0835cd2c");

    int m_0[8];
};

class CTunerRequestHandler {
public:
    CTunerRequestHandler(class CGAMFMTunerDevCtrl *devCtrl);
    ~CTunerRequestHandler();
    void processRequests(const struct STunerEventData &data) __asm__("FUN_08359458");
    void clearRequests() __asm__("FUN_08359444");

    int m_0[2];
    int m_running;
    int m_1[3];
};

class CTunerMasterFSM {
public:
    CTunerMasterFSM(CTunerInformationHandler *handler);
    ~CTunerMasterFSM();
    void initialize() __asm__("FUN_08357fac");
    void deviceProfile() __asm__("FUN_08358308");
    void deviceLastSituation(const int &profileStored) __asm__("FUN_0835819c");
    void deviceDisconnected() __asm__("FUN_08358444");
    void deviceProfileComplete() __asm__("FUN_08358648");
    void deviceNotificationComplete(const int &newProfile) __asm__("FUN_0835879c");
    void deviceRegionCodeInfo(const int &audioManagementReady) __asm__("FUN_0835894c");
    void deviceRegionCode(const int &regionCodeInfoNeeded, const int &audioManagementReady) __asm__("FUN_08358aa4");
    void connect(int useRegionCode, int audioManagementReady);
    void regionCodeInfo(int audioManagementReady);
    void deviceConnected(const int &useRegionCode, const int &audioManagementReady) __asm__("FUN_08358c50");
    void audioAudioManagementAvailable() __asm__("FUN_08358e30");
    void reset() __asm__("FUN_08358fc0");
    void start() __asm__("FUN_08359114");

    int m_0[14];
};

class CTunerAnnouncementFSM {
public:
    CTunerAnnouncementFSM(void *handler);
    ~CTunerAnnouncementFSM();
    void initialize() __asm__("FUN_08356310");
    void audioStateChanged(const int &audioState, const int &audioSink) __asm__("FUN_08356500");
    void deviceAnnouncementState(const int &on) __asm__("FUN_083566b0");
    void deviceSwitchStatus() __asm__("FUN_08356854");
    void reset() __asm__("FUN_08356c34");
    void start() __asm__("FUN_08356d50");

    int m_0[10];
};

class CTunerSwitchFSM {
public:
    CTunerSwitchFSM(CTunerSwitchHandler *handler);
    ~CTunerSwitchFSM();
    void initialize() __asm__("FUN_08354d64");
    void deviceTunerOccupiedState() __asm__("FUN_08354f40");
    void deviceHDSwitch() __asm__("FUN_08355074");
    void deviceDTTPSelection() __asm__("FUN_083551a8");
    void deviceStereoStatus() __asm__("FUN_083552dc");
    void deviceREG() __asm__("FUN_08355410");
    void deviceRDSSwitch() __asm__("FUN_08355544");
    void reset() __asm__("FUN_08355f1c");
    void start() __asm__("FUN_08356038");

    int m_0[8];
};

class CTunerInformationFSM {
public:
    CTunerInformationFSM(CTunerStationHandler *handler);
    ~CTunerInformationFSM();
    void initialize() __asm__("FUN_08357028");
    void deviceTMCStatus() __asm__("FUN_08357204");
    void deviceHDStationInfo() __asm__("FUN_08357338");
    void deviceRadiotext() __asm__("FUN_0835746c");
    void deviceTAInfo() __asm__("FUN_083575a0");
    void deviceTPStatus() __asm__("FUN_083576d4");
    void deviceStationListAM() __asm__("FUN_08357808");
    void deviceStationListFM() __asm__("FUN_0835793c");
    void deviceStationInfo(const int &stateTA) __asm__("FUN_08357a70");
    void reset() __asm__("FUN_08357bb0");
    void start() __asm__("FUN_08357ccc");

    int m_0[8];
};

struct STunerStationRequest {
    int m_frequency;
    unsigned short m_programId;
};

class CTunerExclusiveFSM {
public:
    CTunerExclusiveFSM(CTunerExclusiveHandler *handler);
    ~CTunerExclusiveFSM();
    void initialize() __asm__("FUN_08353e4c");
    void devicePITuned() __asm__("FUN_08352840");
    void reset() __asm__("FUN_083529c0");
    void start() __asm__("FUN_08352ae8");
    void stationAlreadyUpdated(const int &correctFrequency) __asm__("FUN_08352dd0");
    void deviceATPIError() __asm__("FUN_08352f48");
    void deviceStationList() __asm__("FUN_08353130");
    void deviceAutostoreResult() __asm__("FUN_08353294");
    void deviceSeek(const int &on) __asm__("FUN_08353480");
    void deviceWaveband(const int &activeWaveband, const int &stateAnnouncement) __asm__("FUN_08353620");
    void deviceAnnouncement(const int &announcement) __asm__("FUN_08353860");
    void deviceStationInfo(const int &stateAnnouncement) __asm__("FUN_08353a50");
    void deviceHDStationSelect() __asm__("FUN_08353ed4");
    const int &getWaveband() const { return m_waveband; }
    const STunerStation &getStation() const { return m_station; }
    const STunerStation &getTunedStation() const { return m_tunedStation; }
    void setStationListPending(int pending) { m_stationListPending = pending; }
    void setWaveband(const int &waveband) { m_waveband = waveband; }
    void setStation(const STunerStation &station) { m_station = station; }

    char m_0[136];
    int m_waveband;
    STunerStation m_station;
    STunerStation m_tunedStation;
    int m_1[2];
    int m_stationListPending;
};

class CTunerEngineeringFSM {
public:
    CTunerEngineeringFSM(CTunerEngineeringHandler *handler);
    ~CTunerEngineeringFSM();
    void initialize() __asm__("FUN_083517f4");
    void deviceDiagPMBusCommand() __asm__("FUN_0834df34");
    void deviceBlendingData() __asm__("FUN_0834e084");
    void deviceHDTestData(const int &testDataType) __asm__("FUN_0834e1d4");
    void deviceForceCommonFrequency() __asm__("FUN_0834e320");
    void deviceEngModeInfo() __asm__("FUN_0834e470");
    void deviceSeekThresholds(const int &arrayPosition) __asm__("FUN_0834e5c0");
    void deviceAntennaAvailability() __asm__("FUN_0834e718");
    void deviceDiagAntennaSwitch() __asm__("FUN_0834e868");
    void deviceRegionCode() __asm__("FUN_0834e9b8");
    void deviceAntennaState() __asm__("FUN_0834eb08");
    void deviceTunerFrequency() __asm__("FUN_0834ec58");
    void deviceFieldStrength() __asm__("FUN_0834eda8");
    void deviceTestData() __asm__("FUN_0834eef8");
    void deviceDiversityMode(const int &configDCScenarios) __asm__("FUN_0834f044");
    void deviceAntenna() __asm__("FUN_0834f1d4");
    void deviceAntennaDiagnostics() __asm__("FUN_08350ee8");
    void start() __asm__("FUN_08351010");
    void reset() __asm__("FUN_08351694");
    void setDiagnosticsRunning(int running) { m_diagnosticsRunning = running; }
    void setEnabled(int enabled) { m_enabled = enabled; }

    char m_0[104];
    int m_enabled;
    int m_diagnosticsRunning;
};

class CTunerRequestFSM {
public:
    CTunerRequestFSM(CTunerRequestHandler *handler);
    ~CTunerRequestFSM();
    void initialize() __asm__("FUN_0834c9d0");
    void lostAudioFocus() __asm__("FUN_0834ce1c");
    void request(const struct STunerRequest &newRequest, const int &abortAnnouncement, const int &abortRequest) __asm__("FUN_0834d40c");
    void reset() __asm__("FUN_0834d748");
    void setAnnouncement(int announcement) { m_announcement = announcement; }

    char m_0[88];
    int m_announcement;
};

struct STunerRequest {
    int m_type;
    int m_waveband;
    union {
        int m_1[2];
        struct {
            int m_station;
            unsigned char m_program;
        };
    };
};

class CTunerDeviceManager {
public:
    static CTunerDeviceManager *getInstance() __asm__("FUN_08063e00");
    void getInstances(int type, CTunerInstanceList *instances) __asm__("FUN_08345660");
    void addListener(int type, class CMostEventClient *listener) __asm__("FUN_08345694");
    void removeListener(int type, class CMostEventClient *listener) __asm__("FUN_083456c8");
};

int tunerDeviceType() __asm__("FUN_084ec82c");

struct STunerSession {
    STunerSession();
    ~STunerSession();
    int isFunction(const unsigned short &functionId) const
    {
        short own = m_functionId;
        return static_cast<short>(functionId) == own;
    }

    unsigned short m_functionId;
    unsigned short m_session;
};

struct STunerSessionList {
    STunerSessionList();
    ~STunerSessionList();
    int count() const { return m_count; }
    STunerSession &operator[](int index) __asm__("FUN_08348c44");
    void resize(int count, const STunerSession &session) __asm__("FUN_08349c58");
    int remove(const unsigned short &functionId) __asm__("FUN_08349c1c");
    void clear() __asm__("FUN_08349cd0");

    int m_count;
    int m_4[5];
};

struct CTunerFocusStates {
    CTunerFocusStates();
    ~CTunerFocusStates();
    int &operator[](int index) __asm__("FUN_08348564");
    void append(const int &state) __asm__("FUN_08349030");

    int m_0[4];
};

struct CTunerSinkMap {
    CTunerSinkMap();
    ~CTunerSinkMap();
    int find(const unsigned &sink) const __asm__("FUN_0834ae84");
    CTunerFocusStates &at(int index) __asm__("FUN_08348d48");
    int insert(const unsigned &sink, const CTunerFocusStates &states) __asm__("FUN_0834b1d8");

    int m_0[10];
};

struct STunerEventData {
    int m_reason;
    unsigned short m_4;
    unsigned short m_functionId;
    int m_parameter;
    int m_detail;
};

struct STunerEvent {
    int m_0[5];
    STunerEventData m_data;
};

struct STunerSettings {
    int m_regionMode;
    int m_frequencyFix;
    int m_trafficSwitch;
    int m_waveband;
    unsigned m_frequencyFM;
    unsigned m_frequencySW;
    unsigned m_frequencyLW;
    unsigned m_frequencyAM;
    int m_diversityMode;
};

class CTunerObject {
public:
    CTunerObject();
    virtual ~CTunerObject();
    virtual int isA(int type) const;
    virtual int describe() const;
    virtual int dump() const;

private:
    int m_4[4];
};

class CTunerAudioListener {
public:
    CTunerAudioListener();
    virtual ~CTunerAudioListener();
    virtual int audioEvent();

private:
    int m_4[3];
};

class CTunerPresetListener {
public:
    CTunerPresetListener();
    virtual ~CTunerPresetListener();
    virtual int presetEvent();
    void connect() __asm__("FUN_083457d0");
    void disconnect() __asm__("FUN_083457b4");

private:
    int m_4[3];
};

class CGAMFMTunerDevCtrl : public CTunerObject,
                           public CMostEventClient,
                           public CTunerAudioListener,
                           public CTunerPresetListener {
public:
    CGAMFMTunerDevCtrl(const CGAMFMTunerConfig &config);
    ~CGAMFMTunerDevCtrl();

    void initializeNotifications() __asm__("FUN_083456fc");
    void initializeProfileParts() __asm__("FUN_08345790");
    void initializeStateMachines() __asm__("FUN_083457ec");
    void registerFunctions() __asm__("FUN_083458e0");
    void registerAudio() __asm__("FUN_08345f64");
    void unregisterFunctions() __asm__("FUN_08345ff4");
    void unregisterAudio() __asm__("FUN_083463e0");
    void checkHDTuner() __asm__("FUN_08346460");
    int getWaveband() __asm__("FUN_083464e8");
    void processRequests(const STunerEvent &event) __asm__("FUN_083466e0");
    void storeLastSettings() __asm__("FUN_083465b0");
    int isFrequencyValid(const int &waveband, const int &frequency) __asm__("FUN_083466fc");
    void requestStationUpdate() __asm__("FUN_0834685c");
    void statusRegionCode() __asm__("FUN_0834689c");
    void statusRegionCodeInfo() __asm__("FUN_08346a4c");
    int isStationListAM(const int &position) __asm__("FUN_08346cd0");
    void statusATStations(const STunerEvent &event) __asm__("FUN_08346d70");
    void statusATStationsTrigger() __asm__("FUN_08346e68");
    int isProfileRestored() __asm__("FUN_08346f9c");
    void notificationReceived(const int &notification) __asm__("FUN_083472c8");
    void statusDTStations(const STunerEvent &event) __asm__("FUN_08347378");
    void statusDTStationsTrigger() __asm__("FUN_08347454");
    void statusATPresets(const STunerEvent &event) __asm__("FUN_08347520");
    void statusTAMessage() __asm__("FUN_083475e4");
    void statusPTY31Message() __asm__("FUN_08347668");
    void statusRadiotext() __asm__("FUN_083476ec");
    void statusTAInfo() __asm__("FUN_0834779c");
    void statusPTYSeek() __asm__("FUN_08347828");
    void statusSeek() __asm__("FUN_0834789c");
    void profilePartReceived(const int &part) __asm__("FUN_08347910");
    void notificationReceived(const int &notification, const int &part) __asm__("FUN_083479dc");
    void statusWaveband() __asm__("FUN_08347a0c");
    void startStateMachines() __asm__("FUN_08347b78");
    void resetStateMachines() __asm__("FUN_08347c24");
    int isRequestAborting(const int &type) __asm__("FUN_08347cec");
    void requestWaveband(const int &waveband) __asm__("FUN_08347d34");
    int audioSourceToWaveband(const int &source) __asm__("FUN_08347d80");
    int frequencyStep(const int &steps) __asm__("FUN_08347e04");
    int isTuned(const STunerStation &station) __asm__("FUN_08347f2c");
    void statusStationInfo() __asm__("FUN_08347fd0");
    void checkCapabilities() __asm__("FUN_083481e4");
    void deviceConnected() __asm__("FUN_08348840");
    void statusBlockName() __asm__("FUN_083489d4");
    int isAudioFocusLost() __asm__("FUN_08348d60");
    void announcementFocusChanged(const int &source, const int &sink, const int &state) __asm__("FUN_08348dfc");
    void sessionFinished(const unsigned short &functionId) __asm__("FUN_08349d0c");
    void processStatus(const STunerEvent &event) __asm__("FUN_08349e64");
    void processEvent(const STunerEvent &event) __asm__("FUN_0834aa18");
    void wavebandFocusChanged(const int &source, const int &sink, const int &state) __asm__("FUN_0834b214");
    void audioFocusChanged(const int &source, const int &sink, const int &state) __asm__("FUN_0834b464");
    void processAudioEvent(const STunerEvent &event) __asm__("FUN_0834b518");

private:
    friend class CTunerProperties;
    friend class CTunerCallbacks;

    int isFirstStation(int position);
    int isFirstPreset(const int &position);
    int isFirstDTStation(int position);
    int areNotificationsComplete() const;
    int areProfilePartsComplete(unsigned first) const;

    enum { NOTIFICATION_COUNT = 25, PROFILE_PART_COUNT = 6 };

    CGAMFMTunerConfig m_config;
    CTunerProperties m_properties;
    CTunerRequestQueue m_queue;
    CTunerCallbacks m_callbacks;
    CTunerEngineeringData m_engineeringData;
    CTunerLogDevice *m_device;
    CTunerInstanceList m_instances;
    CTunerTriedList m_tried;
    CTunerAudioManagement *m_audioManagement;
    CTunerInformationHandler m_informationHandler;
    CTunerPTY31Handler m_pty31Handler;
    CTunerTAHandler m_taHandler;
    CTunerSwitchHandler m_switchHandler;
    CTunerStationHandler m_stationHandler;
    CTunerExclusiveHandler m_exclusiveHandler;
    CTunerEngineeringHandler m_engineeringHandler;
    CTunerRequestHandler m_requestHandler;
    CTunerMasterFSM m_masterFSM;
    CTunerAnnouncementFSM m_pty31FSM;
    CTunerAnnouncementFSM m_taFSM;
    CTunerSwitchFSM m_switchFSM;
    CTunerInformationFSM m_informationFSM;
    CTunerExclusiveFSM m_exclusiveFSM;
    CTunerEngineeringFSM m_engineeringFSM;
    CTunerRequestFSM m_requestFSM;
    STunerSessionList m_sessions;
    int *m_pendingRequests;
    STunerRegion *m_region;
    int m_notifications[NOTIFICATION_COUNT];
    int m_profileState;
    STunerSettings m_lastSettings;
    int m_profileParts[PROFILE_PART_COUNT];
    CTunerSinkMap m_focus;
    STunerStation m_announcementStation;
    int m_waveband;
    int m_stationsUpdateFM;
    int m_stationsUpdateAM;
};

#endif
