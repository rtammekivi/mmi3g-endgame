#ifndef CDABTUNERPRESCTRL_H
#define CDABTUNERPRESCTRL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTraceStream.h"

struct CInterfaceVersion {
    int m_major;
    int m_minor;
    int m_patch;
};

struct CHBNotificationEvent {
    char m_pad0[20];
    int m_reason;
    unsigned short m_24;
    unsigned short m_functionId;
    unsigned m_id;
};

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

class CHBByteStream : public CHBStreamBase, public CHBStreamBuffer {
public:
    CHBByteStream(int capacity);
    ~CHBByteStream();
};

enum DABDeviceType {
    DAB_DEVICE_NONE = 1,
    DAB_DEVICE_RADIO_UNIT = 3
};

enum DABMethodState {
    METHOD_IDLE = 0,
    METHOD_ABORTING = 1,
    METHOD_RUNNING = 2
};

enum DABLinkingMode {
    LINKINGMODE_UNDEFINED = 0,
    LINKINGMODE_OFF = 1,
    LINKINGMODE_DAB_ONLY = 2,
    LINKINGMODE_ON = 3
};

enum DABSeekServiceMode {
    SEEKSERVICEMODE_UNDEFINED = 0,
    SEEKSERVICEMODE_AUTO_UP = 1,
    SEEKSERVICEMODE_AUTO_DOWN = 2,
    SEEKSERVICEMODE_SCAN_UP = 3
};

enum DABAnnouncementStatus {
    ANNOUNCEMENT_UNDEFINED = 0,
    ANNOUNCEMENT_NONE = 1
};

enum DABTestMode {
    TESTMODE_UNDEFINED = 0,
    TESTMODE_OFF = 1,
    TESTMODE_ON = 2
};

struct CDABEnsemble {
    const unsigned short &getId() const { return m_id; }
    const unsigned char &getEcc() const { return m_ecc; }
    const unsigned short &getLabelMask() const { return m_labelMask; }
    const CHBString &getShortLabel() const { return m_shortLabel; }
    const CHBString &getLabel() const { return m_label; }
    void setLabel(const CHBString &label, unsigned short mask) __asm__("FUN_09075ffc");

    unsigned short m_id;
    unsigned char m_ecc;
    unsigned short m_labelMask;
    CHBString m_shortLabel;
    CHBString m_label;
};

struct CDABService : public CDABEnsemble {
    unsigned getSid() const { return m_sid; }

    unsigned m_sid;
};

struct CDABComponent : public CDABEnsemble {
    unsigned getSid() const { return m_sid; }
    const unsigned short &getScidi() const { return m_scidi; }
    void set(unsigned short ensembleId, unsigned char ecc, unsigned sid, unsigned short scidi, unsigned short labelMask,
             const CHBString &label, int secondary) __asm__("FUN_090761b8");
    void clear() __asm__("FUN_09076200");

    unsigned m_sid;
    unsigned short m_scidi;
    int m_secondary;
};

struct CDABFrequency {
    CDABFrequency(int frequency, const CHBString &label);
    ~CDABFrequency() {}

    int m_frequency;
    CHBString m_label;
};

struct CDABRadioText {
    void setEnsembleId(unsigned short ensembleId) { m_ensembleId = ensembleId; }
    void setEcc(unsigned char ecc) { m_ecc = ecc; }
    void setSid(unsigned sid) { m_sid = sid; }
    void setScidi(unsigned short scidi) { m_scidi = scidi; }
    void setText(const CHBString &text) { m_text = text; }

    unsigned short m_ensembleId;
    unsigned char m_ecc;
    unsigned m_sid;
    unsigned short m_scidi;
    CHBString m_text;
};

struct CDABLinkingDelayInfo {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
};

struct CDABLinkingTunerInfo {
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};

struct CDABFollowingMasterSettings {
    void setEnforcedSource(int source) { m_enforcedSource = source; }
    void setQualityLinkingThreshold(unsigned char threshold) { m_qualityLinkingThreshold = threshold; }
    void setLinkBackDelay(unsigned char delay) { m_linkBackDelay = delay; }
    void setFMMinQualityThreshold(unsigned char threshold) { m_fmMinQualityThreshold = threshold; }
    void set7(unsigned char value) { m_7 = value; }
    void print() const __asm__("FUN_0907721c");

    int m_enforcedSource;
    unsigned char m_qualityLinkingThreshold;
    unsigned char m_linkBackDelay;
    unsigned char m_fmMinQualityThreshold;
    unsigned char m_7;
};

struct CDABServiceRequest {
    CDABServiceRequest() { clear(); }
    CDABServiceRequest(int pending, int mode, unsigned sid, unsigned short scidi, unsigned short ensembleId, unsigned char ecc);
    void set(int pending, int mode, unsigned sid, unsigned short scidi, unsigned short ensembleId, unsigned char ecc)
        __asm__("FUN_088add98");
    void clear() __asm__("FUN_088addcc");

    int m_pending;
    int m_mode;
    unsigned m_sid;
    unsigned short m_scidi;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
};

struct CDABTuneRequest {
    void clear() __asm__("FUN_088adf02");

    int m_mode;
    unsigned short m_ensembleId;
    unsigned char m_ecc;
    int m_frequency;
};

class CDABByteValue {
public:
    unsigned char get() const __asm__("FUN_0809d03c");

private:
    char m_0[24];
};

class CDABIntByteValue {
public:
    int get() const __asm__("FUN_0809d03c");

private:
    char m_0[24];
};

class CDABShortValue {
public:
    int get() const __asm__("FUN_0809d2a8");

private:
    char m_0[24];
};

class CDABBoolValue {
public:
    int get() const __asm__("FUN_0809e6ec");

private:
    char m_0[20];
};

class CDABDeviceListener;

class CDABAttribute {
public:
    virtual ~CDABAttribute();
    void addListener(CDABDeviceListener *listener) __asm__("FUN_08c6dc20");
    void removeListener(CDABDeviceListener *listener) __asm__("FUN_08c6e32c");
    int enableNotification() __asm__("FUN_08c5d65c");
    int disableNotification() __asm__("FUN_08c5d4d0");
    int sendAll(int opType) __asm__("FUN_08c5b6ac");
    int start(int opType) __asm__("FUN_08c5ae20");
    int send(int opType, int field) __asm__("FUN_08c5c738");

private:
    char m_4[424 - 4];
};

class CDABMethod : public CDABAttribute {
public:
    int start(unsigned short handle, int opType) __asm__("FUN_08c65c28");
};

class CDABSeekService : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f85d8");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f8650");
    int setType(unsigned short handle, int type) __asm__("FUN_091f86c8");
    int setTimeout(unsigned short handle, int timeout) __asm__("FUN_091f8740");
};

class CDABTuneEnsemble : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f8cd0");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f8d48");
    int setFrequency(unsigned short handle, int frequency) __asm__("FUN_091f8dc0");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091f8e38");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091f8eb0");
};

class CDABSelectAudioService : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091f948c");
    int setMode(unsigned short handle, int mode) __asm__("FUN_091f9504");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091f957c");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091f95f4");
    int setSid(unsigned short handle, unsigned sid) __asm__("FUN_091f966c");
    int setScidi(unsigned short handle, int scidi) __asm__("FUN_091f96e4");
};

class CDABSelectUserApp : public CDABMethod {
public:
    int setSender(unsigned short handle, int sender) __asm__("FUN_091fc654");
    int setEnsembleId(unsigned short handle, int ensembleId) __asm__("FUN_091fc6cc");
    int setEcc(unsigned short handle, int ecc) __asm__("FUN_091fc744");
    int setSid(unsigned short handle, unsigned sid) __asm__("FUN_091fc7bc");
    int setScidi(unsigned short handle, int scidi) __asm__("FUN_091fc834");
};

class CDABCurrentAudioComponent : public CDABAttribute {
public:
    int isValidTag(int tag) __asm__("FUN_08c5dd90");
    unsigned short getEnsembleId(int i) __asm__("FUN_091f9ce0");
    unsigned char getEcc(int i) __asm__("FUN_091f9d14");
    unsigned getSid(int i) __asm__("FUN_091f9d48");
    unsigned short getScidi(int i) __asm__("FUN_091f9d7c");
    int hasLabel(int i) __asm__("FUN_091f9db0");
    unsigned short getLabelMask(int i) __asm__("FUN_091f9de4");
    int isPrimary(int i) __asm__("FUN_091f9e18");
    const CHBString &getLabel(int i) __asm__("FUN_091fdb50");
};

class CDABCurrentTunerStatus : public CDABAttribute {
public:
    int getFrequency(int i) __asm__("FUN_091fa0c8");
    const CHBString &getLabel(int i) __asm__("FUN_091fdae8");
    int getSync(int i) __asm__("FUN_091fa02c");
    int getServiceValid(int i) __asm__("FUN_091fa060");
    int getMute(int i) __asm__("FUN_091fa094");
};

class CDABAnnouncementFilter : public CDABAttribute {
public:
    int setFilter(unsigned short filter) __asm__("FUN_088ad048");
    int setMask(unsigned short mask) __asm__("FUN_088ad088");
    int setActive(int active) __asm__("FUN_088ad0c8");

    CDABShortValue m_filter;
};

class CDABAnnouncementStatus : public CDABAttribute {
public:
    int isActive(int i) __asm__("FUN_091fda8c");
    unsigned short getType(int i) __asm__("FUN_091fa4a4");
};

class CDABAbortAnnouncement : public CDABAttribute {
public:
    int setType(unsigned short type) __asm__("FUN_088ad108");
};

class CDABDRC : public CDABAttribute {
public:
    int setActive(int active) __asm__("FUN_088ad148");
};

class CDABFrequencyTable : public CDABAttribute {
public:
    int setTable(int table) __asm__("FUN_088ad1a0");
};

class CDABForegroundModule : public CDABAttribute {
public:
    int setModule(int module) __asm__("FUN_088ad1f8");

    CDABIntByteValue m_module;
};

class CDABLinking : public CDABAttribute {
public:
    int setMode(int mode) __asm__("FUN_088ad250");

    CDABIntByteValue m_mode;
};

class CDABLinkingDelay : public CDABAttribute {
public:
    int set0(unsigned char value) __asm__("FUN_088ad2a8");
    int set1(unsigned char value) __asm__("FUN_088ad300");
    int set2(unsigned char value) __asm__("FUN_088ad358");
    int set3(unsigned char value) __asm__("FUN_088ad3b0");
    int set4(unsigned char value) __asm__("FUN_088ad408");
    int set5(unsigned short value) __asm__("FUN_088ad460");
    int set6(unsigned short value) __asm__("FUN_088ad4b8");
    int set7(unsigned short value) __asm__("FUN_088ad510");

    int m_424;
    CDABByteValue m_0;
    CDABByteValue m_1;
    CDABByteValue m_2;
    CDABByteValue m_3;
    CDABByteValue m_4;
    CDABShortValue m_5;
    CDABShortValue m_6;
    CDABShortValue m_7;
};

class CDABLinkingTuner : public CDABAttribute {
public:
    int set0(unsigned char value) __asm__("FUN_088ad568");
    int set1(unsigned char value) __asm__("FUN_088ad5c0");
    int set2(unsigned char value) __asm__("FUN_088ad618");
    int set3(unsigned char value) __asm__("FUN_088ad670");
    int set4(unsigned char value) __asm__("FUN_088ad6c8");
    int set5(unsigned char value) __asm__("FUN_088ad720");
    int set6(unsigned char value) __asm__("FUN_088ad778");

    int m_424;
    CDABByteValue m_0;
    CDABByteValue m_1;
    CDABByteValue m_2;
    CDABByteValue m_3;
    CDABByteValue m_4;
    CDABByteValue m_5;
    CDABByteValue m_6;
};

class CDABTunerOccupiedState : public CDABAttribute {
public:
    CDABShortValue m_state;
};

class CDABTunerOccupied : public CDABAttribute {
public:
    int setOccupied(int occupied) __asm__("FUN_088ad7d0");
};

class CDABDevice {
public:
    CDABSeekService &getSeekService() __asm__("FUN_091fceac");
    CDABTuneEnsemble &getTuneEnsemble() __asm__("FUN_091fcebe");
    CDABSelectAudioService &getSelectAudioService() __asm__("FUN_091fced2");
    CDABAttribute &getCurrentEnsemble() __asm__("FUN_091fcee6");
    CDABAttribute &getCurrentAudioService() __asm__("FUN_091fcefa");
    CDABCurrentAudioComponent &getCurrentAudioComponent() __asm__("FUN_091fcf0e");
    CDABCurrentTunerStatus &getTunerStatus() __asm__("FUN_091fcf22");
    CDABAnnouncementFilter &getAnnouncementFilter() __asm__("FUN_091fcf36");
    CDABAnnouncementStatus &getAnnouncementStatus() __asm__("FUN_091fcf4a");
    CDABAbortAnnouncement &getAbortAnnouncement() __asm__("FUN_091fcf5e");
    CDABDRC &getDRC() __asm__("FUN_091fcf72");
    CDABAttribute &getRadioText() __asm__("FUN_091fcf86");
    CDABFrequencyTable &getFrequencyTable() __asm__("FUN_091fcf9a");
    CDABAttribute &getEnsembleList() __asm__("FUN_091fcfae");
    CDABAttribute &getAudioServiceList() __asm__("FUN_091fcfc2");
    CDABAttribute &getAudioComponentList() __asm__("FUN_091fcfd6");
    CDABAttribute &getQualityInfo() __asm__("FUN_091fcfea");
    CDABForegroundModule &getForegroundModule() __asm__("FUN_091fcffe");
    CDABLinking &getLinking() __asm__("FUN_091fd012");
    CDABLinkingDelay &getLinkingDelay() __asm__("FUN_091fd026");
    CDABAttribute &getFrequencyList() __asm__("FUN_091fd03a");
    CDABLinkingTuner &getLinkingTuner() __asm__("FUN_091fd04e");
    CDABAttribute &getMOTDecoder() __asm__("FUN_091fd062");
    CDABAttribute &getUserAppList() __asm__("FUN_091fd076");
    CDABSelectUserApp &getSelectUserApp() __asm__("FUN_091fd08a");
    CDABTunerOccupiedState &getTunerOccupiedState() __asm__("FUN_091fd09e");
    CDABTunerOccupied &getTunerOccupied() __asm__("FUN_091fd0b2");
    CDABAttribute &getBackgroundScan() __asm__("FUN_091fd0c6");
    static unsigned char getFBlockId() __asm__("FUN_091fd0da");
    unsigned char getInstanceHigh() const { return m_instanceHigh; }
    unsigned char getInstanceId() const { return m_instanceId; }

private:
    char m_0[4];
    unsigned char m_instanceHigh;
    char m_5[64 - 5];
    unsigned char m_instanceId;
};

class CFollowingMasterControl : public CDABAttribute {
public:
    int setActive(int active) __asm__("FUN_088ad828");
    int setSource(int source) __asm__("FUN_088ad880");
    int setInstance(unsigned short instance) __asm__("FUN_088ad8d8");
    int setData(const CHBByteStream &data) __asm__("FUN_088ad930");

    int m_424;
    CDABBoolValue m_active;
    CDABIntByteValue m_source;
    char m_472[656 - 92 - 472];
};

class CFollowingMasterState : public CDABAttribute {
public:
    int m_424;
    CDABBoolValue m_fm;
    char m_448[1672 - 656 - 448];
};

class CFollowingMasterSettings : public CDABAttribute {
public:
    int setEnforcedSource(unsigned short source) __asm__("FUN_088ad988");
    int setQualityLinkingThreshold(unsigned char threshold) __asm__("FUN_088ad9e0");
    int setLinkBackDelay(unsigned char delay) __asm__("FUN_088ada38");
    int setFMMinQualityThreshold(unsigned char threshold) __asm__("FUN_088ada90");
    int set7(unsigned char value) __asm__("FUN_088adae8");

    int m_424;
    CDABShortValue m_enforcedSource;
    CDABByteValue m_qualityLinkingThreshold;
    CDABByteValue m_linkBackDelay;
    CDABByteValue m_fmMinQualityThreshold;
    CDABByteValue m_7;
};

class CFollowingMasterDevice {
public:
    CFollowingMasterControl &getControl() { return m_control; }
    CFollowingMasterState &getState() { return m_state; }
    CFollowingMasterSettings &getSettings() { return m_settings; }
    CDABAttribute &getFMQuality() { return m_fmQuality; }
    CDABAttribute &getDABQuality() { return m_dabQuality; }

private:
    char m_0[92];
    CFollowingMasterControl m_control;
    CFollowingMasterState m_state;
    CFollowingMasterSettings m_settings;
    CDABAttribute m_fmQuality;
    char m_2644[2692 - 2220 - 424];
    CDABAttribute m_dabQuality;
};

class CAudioManagementListener;

class CAudioManagementProxy {
public:
    static CAudioManagementProxy *getProxy(const char *roleName) __asm__("FUN_0839075c");
    static void releaseProxy(const char *roleName) __asm__("FUN_083907e4");
    void addListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_0839085c");
    void removeListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_08390870");
    void registerSource(const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_08390948");
    const int &getAvailable() const { return m_available; }
    int getAvailableValidity() const { return m_availableValidity; }

private:
    char m_0[100];
    int m_available;
    char m_104[0xec - 104];
    int m_availableValidity;
};

class CPersistencyAdminProxy;

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();
    virtual CInterfaceVersion getInterfaceVersion() = 0;

private:
    int m_4[4];
};

class CSPHDABTunerStub {
public:
    CSPHDABTunerStub();
    virtual ~CSPHDABTunerStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateSelectedEnsemble(const CDABEnsemble &ensemble);
    virtual void updateSelectedService(const CDABService &service);
    virtual void updateSelectedComponent(const CDABComponent &component);
    virtual void updateSelectedFrequency(const CDABFrequency &frequency);
    virtual void updateEnsembleList(const void *list);
    virtual void updateServiceList(const void *list);
    virtual void updateComponentList(const void *list);
    virtual void updateDataServiceList(const void *list);
    virtual void updateFrequencyList(const void *list);
    virtual void updateRadioText(const CDABRadioText &text);
    virtual void updateSyncStatus(const int &status) __asm__("FUN_09169a44");
    virtual void updateQuality(unsigned short quality);
    virtual void updateDRCSwitchStatus(int status);
    virtual void updateLinkingSwitchStatus(const int &status);
    virtual void updateFrequencyTableSwitchStatus(const int &status);
    virtual void updateAnnouncementFilterSwitchStatus(unsigned short filter);
    virtual void updateAnnouncementStatus(const int &status);
    virtual void updateLinkingStatus(const int &status);
    virtual void updateLinkingUsageStatus(int status);
    virtual void updateAudioStatus(const int &status);
    virtual void updateDetectedDevice(const int &device);
    virtual void updateQualityInfo(const CHBString &info);
    virtual void requestSelectService(const int &mode, const unsigned &sid, const unsigned short &scidi, const unsigned short &ensembleId,
                                      const unsigned char &ecc, const short &index) = 0;
    virtual void requestSeekService(const int &mode) = 0;
    virtual void requestTuneEnsemble(const int &mode, const unsigned short &ensembleId, const unsigned char &ecc, const int &frequency,
                                     const CHBString &label) = 0;
    virtual void requestSelectDataService(const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &sid,
                                          const unsigned short &scidi) = 0;
    virtual void requestReset() = 0;
    virtual void requestSwitchDRC(const int &mode) = 0;
    virtual void requestSwitchLinking(const int &mode) = 0;
    virtual void requestSwitchLinkingDeviceUsage(const int &usage) = 0;
    virtual void requestSwitchFrequencyTable(const int &table) = 0;
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) = 0;
    virtual void requestAbortAnnouncement() = 0;
    virtual void responseSelectServiceStatus(const int &status);
    virtual void responseSeekServiceStatus(const int &status);
    virtual void responseTuneEnsembleStatus(const int &status);
    virtual void responseSelectDataServiceStatus(const int &status);
    virtual void onClientAttached();
    virtual void onClientDetached();
    void notify(unsigned id) __asm__("FUN_09169020");
    CDABComponent &getSelectedComponent() { return m_component; }
    const int &getLinkingSwitchStatus() const { return m_linkingSwitchStatus; }
    CDABRadioText &getRadioText() { return m_radioText; }
    CHBString &getQualityInfo() { return m_qualityInfo; }

protected:
    int m_4[39];
    CDABComponent m_component;
    int m_188[51];
    CDABRadioText m_radioText;
    int m_408[3];
    int m_linkingSwitchStatus;
    int m_424[16];
    CHBString m_qualityInfo;
    int m_492[22];
};

class CSPHDABTunerEngineeringStub {
public:
    CSPHDABTunerEngineeringStub();
    virtual ~CSPHDABTunerEngineeringStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateTestMode(const int &mode);
    virtual void update20();
    virtual void update24();
    virtual void updateLinkingDelayInfo(const CDABLinkingDelayInfo &info);
    virtual void updateLinkingTunerInfo(const CDABLinkingTunerInfo &info);
    virtual void updateFrequencyListActive(int active);
    virtual void update40();
    virtual void update44();
    virtual void update48();
    virtual void updateSync(int sync) __asm__("FUN_0916e15c");
    virtual void updateMute(int mute) __asm__("FUN_0916e120");
    virtual void updateServiceValid(int valid) __asm__("FUN_0916e0e4");
    virtual void updateLinkingFeature(int active);
    virtual void updateEnforcedLinkingSource(const int &source);
    virtual void update72();
    virtual void update76();
    virtual void update80();
    virtual void update84();
    virtual void update88();
    virtual void updateForegroundModule(unsigned char module);
    virtual void updateAnnouncementFilter(unsigned short filter) __asm__("FUN_0916defc");
    virtual void updateAnnouncementStatus(const DABAnnouncementStatus &status) __asm__("FUN_0916debc");
    virtual void updateSupportedAnnouncements(unsigned short types);
    virtual void updateLinkingDeviceUsage(int used);
    virtual void updateSettings(unsigned short settings);
    virtual void update116();
    virtual void requestSetTestMode(const int &mode) = 0;
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) = 0;
    virtual void requestSwitchFrequencyList(const int &active) = 0;
    virtual void requestSetLinkingDelay(const unsigned char &field, const int &value) = 0;
    virtual void requestSetLinkingTuner(const unsigned char &field, const int &value) = 0;
    virtual void requestSetLinkingFeature(const int &active) = 0;
    virtual void requestSetEnforcedLinkingSource(const int &source) = 0;
    virtual void requestSetFollowingMaster(const int &field, const int &value) = 0;
    virtual void request152() = 0;
    virtual void requestSetForegroundModule(const unsigned char &module) = 0;
    virtual void requestAbortAnnouncement(const unsigned short &type) = 0;
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) = 0;
    virtual void request168() = 0;
    virtual void onClientAttached();
    virtual void onClientDetached();
    void notify(unsigned id) __asm__("FUN_0916d588");
    CDABLinkingDelayInfo &getLinkingDelayInfo() { return m_linkingDelayInfo; }
    CDABLinkingTunerInfo &getLinkingTunerInfo() { return m_linkingTunerInfo; }
    CDABFollowingMasterSettings &getFollowingMasterSettings() { return m_followingMasterSettings; }

protected:
    int m_4[35];
    CDABLinkingDelayInfo m_linkingDelayInfo;
    CDABLinkingTunerInfo m_linkingTunerInfo;
    int m_164[11];
    CDABFollowingMasterSettings m_followingMasterSettings;
    int m_216[62];
};

class CPersistence {
public:
    CPersistence();
    virtual ~CPersistence();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void requestReset() = 0;
    virtual void requestGeneralData(const CHBString &name) = 0;
    virtual void requestStoreGeneralPersistency(const CHBString &name) = 0;
    virtual void requestStoreGeneralData() = 0;
    virtual void responseStoreGeneralPersistency(const CHBString &name) __asm__("FUN_08527458");
    virtual void responseStoreGeneralData(const CHBString &name) __asm__("FUN_085273bc");
    virtual void onClientAttached();
    virtual void onClientDetached();

private:
    int m_4[26];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABDeviceListener {
public:
    CDABDeviceListener();
    virtual ~CDABDeviceListener();
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CAudioManagementListener {
public:
    CAudioManagementListener();
    virtual ~CAudioManagementListener();
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CPersistencyAdminListener {
public:
    CPersistencyAdminListener();
    virtual ~CPersistencyAdminListener();
    virtual void processPersistencyNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CDABTunerIPCheckListener {
public:
    CDABTunerIPCheckListener();
    virtual ~CDABTunerIPCheckListener();
    virtual void processDABTunerIPCheckEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

struct CDABUpdateFlags {
    int m_0;
    int m_4;
};

class CDABTunerPresCtrl : public CHBComponentBase,
                          public CSPHDABTunerStub,
                          public CSPHDABTunerEngineeringStub,
                          public CPersistence,
                          public CHBTimerListener,
                          public CDABDeviceListener,
                          public CAudioManagementListener,
                          public CPersistencyAdminListener,
                          public CDABTunerIPCheckListener {
public:
    CDABTunerPresCtrl();
    virtual ~CDABTunerPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_088adc50");
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) __asm__("FUN_088b9fac");
    virtual void processTimerEvent(const CHBNotificationEvent &event) __asm__("FUN_088b8b64");
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_088b0b54");
    virtual void processPersistencyNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_088adcb4");
    virtual void processDABTunerIPCheckEvent(const CHBNotificationEvent &event) __asm__("FUN_088b8a8c");
    virtual void requestSelectService(const int &mode, const unsigned &sid, const unsigned short &scidi, const unsigned short &ensembleId,
                                      const unsigned char &ecc, const short &index) __asm__("FUN_088ba7f8");
    virtual void requestSeekService(const int &mode) __asm__("FUN_088ba6cc");
    virtual void requestTuneEnsemble(const int &mode, const unsigned short &ensembleId, const unsigned char &ecc, const int &frequency,
                                     const CHBString &label) __asm__("FUN_088ba54c");
    virtual void requestSelectDataService(const unsigned short &ensembleId, const unsigned char &ecc, const unsigned &sid,
                                          const unsigned short &scidi) __asm__("FUN_088b0080");
    virtual void requestReset() __asm__("FUN_088adf74");
    virtual void requestSwitchDRC(const int &mode) __asm__("FUN_088adf90");
    virtual void requestSwitchLinking(const int &mode) __asm__("FUN_088adffc");
    virtual void requestSwitchLinkingDeviceUsage(const int &usage) __asm__("FUN_088ae1c8");
    virtual void requestSwitchFrequencyTable(const int &table) __asm__("FUN_088ae290");
    virtual void requestSwitchAnnouncementFilter(const unsigned short &filter) __asm__("FUN_088ae358");
    virtual void requestAbortAnnouncement() __asm__("FUN_088ae43c");
    virtual void requestSetTestMode(const int &mode) __asm__("FUN_088b0924");
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) __asm__("FUN_088b369c");
    virtual void requestSwitchFrequencyList(const int &active) __asm__("FUN_088ae5e0");
    virtual void requestSetLinkingDelay(const unsigned char &field, const int &value) __asm__("FUN_088ae6d0");
    virtual void requestSetLinkingTuner(const unsigned char &field, const int &value) __asm__("FUN_088ae7cc");
    virtual void requestSetLinkingFeature(const int &active) __asm__("FUN_088ae8b8");
    virtual void requestSetEnforcedLinkingSource(const int &source) __asm__("FUN_088ae950");
    virtual void requestSetFollowingMaster(const int &field, const int &value) __asm__("FUN_088ae988");
    virtual void request152() __asm__("FUN_088b1354");
    virtual void requestSetForegroundModule(const unsigned char &module) __asm__("FUN_088aeaf8");
    virtual void requestAbortAnnouncement(const unsigned short &type) __asm__("FUN_088aeb80");
    virtual void request168() __asm__("FUN_088b8a40");
    virtual void requestReset132() __asm__("FUN_088aec20");
    virtual void requestGeneralData(const CHBString &name) __asm__("FUN_088b7774");
    virtual void requestStoreGeneralPersistency(const CHBString &name) __asm__("FUN_088b4258");
    virtual void requestStoreGeneralData() __asm__("FUN_088aec40");

private:
    int isMethodRunning() __asm__("FUN_088add50");
    int isRadioUnit() __asm__("FUN_088afa04");
    int convertSeekMode(int mode) __asm__("FUN_088ade08");
    int convertSelectionMode(int mode) __asm__("FUN_088afb28");
    void printSeekServiceModeDsi(const char *text, int mode) __asm__("FUN_088ade38");
    void printEnsemble(int index, const CDABEnsemble &ensemble) __asm__("FUN_088ae44c");
    void printService(int index, const CDABService &service) __asm__("FUN_088ae4cc");
    void printComponent(int index, const CDABComponent &component) __asm__("FUN_088ae550");
    void responseSelectService(int status) __asm__("FUN_088adc74");
    void responseSeekService(int status) __asm__("FUN_088af27c");
    void responseTuneEnsemble(int status) __asm__("FUN_088adeb4");
    void responseSelectDataService(int status) __asm__("FUN_088adf38");
    void processProcessing(const CHBNotificationEvent &event) __asm__("FUN_088aee08");
    void processProcessingSeekService() __asm__("FUN_088aeca0");
    void processProcessingTuneEnsemble() __asm__("FUN_088aed0c");
    void processProcessingSelectAudioService() __asm__("FUN_088aed60");
    void processProcessingSelectUserAppRU() __asm__("FUN_088aedb4");
    void processStatusAnnouncementFilterRU() __asm__("FUN_088aee7c");
    void processStatusEngineeringForegroundModuleRU() __asm__("FUN_088aef5c");
    void processStatusLinkingRU() __asm__("FUN_088af030");
    void processStatusFollowingMasterControl() __asm__("FUN_088af1d8");
    void processStatusTunerOccupiedStateRU() __asm__("FUN_088af12c");
    void processStatusCurrentAudioComponent(int tag) __asm__("FUN_088af2ac");
    void processStatusCurrentTunerStatusFreq() __asm__("FUN_088af414");
    void processStatusAnnouncementStatusRU() __asm__("FUN_088af4d0");
    void updateRadioText(const CHBString &text) __asm__("FUN_088af58c");
    void processStatusLinkingTuner() __asm__("FUN_088af744");
    void processStatusLinkingDelay() __asm__("FUN_088af7f4");
    void processStatusFollowingMasterSettings() __asm__("FUN_088af910");
    void enableListNotifications() __asm__("FUN_088afa90");
    void startListUpdates() __asm__("FUN_088afa1c");
    void sendSelectAudioService(const CDABServiceRequest &request) __asm__("FUN_088afb58");
    void sendSeekService(int mode) __asm__("FUN_088afcd4");
    void sendTuneEnsemble(const CDABTuneRequest &request) __asm__("FUN_088afde8");
    void sendSelectUserApp(const CDABServiceRequest &request) __asm__("FUN_088aff4c");
    void switchTestNotifications() __asm__("FUN_088b0190");
    void switchTestListeners() __asm__("FUN_088b04c4");
    void disableNotifications() __asm__("FUN_088b024c");
    void enableNotifications() __asm__("FUN_088b03a0");
    void removeListeners() __asm__("FUN_088b05a4");
    void addListeners() __asm__("FUN_088b0774");
    void registerAudioSources() __asm__("FUN_088b0a4c");
    void updateQualityText() __asm__("FUN_088b0ba4");
    void processStatusFollowingMasterState() __asm__("FUN_088b0c30");
    void triggerNextMethodAfterAbort() __asm__("FUN_088b0d40");
    void processStatusCurrentTunerStatusSync() __asm__("FUN_088b0e70");

    CDABDevice *m_device;
    CFollowingMasterDevice *m_followingMaster;
    CAudioManagementProxy *m_audioManagement;
    CPersistencyAdminProxy *m_persistencyAdmin;
    const char *m_persistencyName;
    int m_deviceType;
    int m_deviceAvailable;
    int m_followingMasterAvailable;
    int m_audioAvailable;
    CDABServiceRequest m_selectRequest;
    CDABTuneRequest m_tuneRequest;
    CDABServiceRequest m_selectDataRequest;
    int m_seekRequest;
    int m_seekMode;
    int m_linkingMode;
    int m_linkingUsage;
    int m_selectState;
    int m_seekState;
    int m_tuneState;
    int m_selectDataState;
    unsigned short m_selectHandle;
    unsigned short m_seekHandle;
    unsigned short m_tuneHandle;
    unsigned short m_selectDataHandle;
    CHBTimer m_selectTimer;
    CHBTimer m_seekTimer;
    CHBTimer m_tuneTimer;
    CHBTimer m_selectDataTimer;
    CHBTimer m_delayResponseTimer;
    int m_delayResponse;
    CHBTimer m_ensembleListTimer;
    CHBTimer m_serviceListTimer;
    CHBTimer m_componentListTimer;
    CHBTimer m_userAppListTimer;
    CHBTimer m_frequencyListTimer;
    CHBTimer m_notificationTimer;
    CHBTimer m_listUpdateTimer;
    CHBTimer m_timer1576;
    int m_1592;
    CDABUpdateFlags m_listFlags[5];
    unsigned short m_1636;
    int m_1640[9];
    unsigned short m_ensembleId;
    unsigned char m_ecc;
    unsigned m_sid;
    unsigned short m_scidi;
    int m_sync;
    unsigned short m_lastEnsembleId;
    unsigned char m_lastEcc;
    unsigned m_lastSid;
    int m_testMode;
    int m_1704;
    int m_frequencyListActive;
    int m_linkingFeature;
    int m_enforcedLinkingSource;
    unsigned short m_settings;
    unsigned char m_quality;
    int m_fmActive;
    int m_1728;
    int m_1732;
    int m_componentTag;
};

extern const int tunerVariant __asm__("d_09a50258");
extern const char emptyText[] __asm__("s_09694810");
extern const char notText[] __asm__("s_09694808");

#endif
