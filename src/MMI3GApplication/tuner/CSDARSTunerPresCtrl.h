#ifndef CSDARSTUNERPRESCTRL_H
#define CSDARSTUNERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CHBList.h"

extern const char *unknownName __asm__("d_09a50420");
extern const char *undefinedName __asm__("d_09a50424");

enum {
    SDARS_NOTIFY_CURRENT_STATION = 0xc0000003,
    SDARS_NOTIFY_STATION_LIST = 0xc0000004,
    SDARS_NOTIFY_CATEGORY_LIST = 0xc0000005,
    SDARS_NOTIFY_RADIO_TEXT = 0xc0000006,
    SDARS_NOTIFY_SIGNAL_QUALITY = 0xc0000008,
    SDARS_NOTIFY_SUBSCRIPTION = 0xc000000a
};

class CHBTimer {
public:
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0;
    int m_4;
    int m_8;
    int m_id;
};

class CPositionSet {
public:
    void set(unsigned pos) __asm__("FUN_088adb40");
    void reset(unsigned pos) __asm__("FUN_088adb6e");
    void clear() __asm__("FUN_088adb9e");
    bool isSet(unsigned pos) const __asm__("FUN_088adbca");

private:
    int m_size;
    int *m_bits;
};

class CMostEnum {
public:
    int getValue() const __asm__("FUN_0809d03c");
    unsigned short getUShort() const __asm__("FUN_0809d2a8");
    unsigned getUInt() const __asm__("FUN_0809d514");

private:
    int m_0[6];
};

class CMostText {
public:
    const CHBString &getValue() const __asm__("FUN_08c57118");

private:
    int m_0[12];
};

class CMostColumn {
    int m_0[4];
};

class CMostProperty {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void reset();
    int request() __asm__("FUN_08c5d4d0");
    int start(int type) __asm__("FUN_08c65774");
    void set(int type) __asm__("FUN_08c5ae20");
    int refresh() __asm__("FUN_08c5d65c");
    void notify(int on) __asm__("FUN_08c5b6ac");
    int getNumber(const CMostColumn &column, unsigned pos) const __asm__("FUN_08c625b0");
    const CHBString &getText(const CMostColumn &column, unsigned pos) const __asm__("FUN_08c62308");

private:
    int m_4[105];
};

class CServiceProviderProperty : public CMostProperty {
public:
    CMostEnum m_provider;
};

class CTextProperty : public CMostProperty {
public:
    CMostText m_text;
};

class CSignalQualityProperty : public CMostProperty {
    int m_424;

public:
    CMostEnum m_composite;
    CMostEnum m_satellite;
    CMostEnum m_terrestrial;
};

class CListProperty : public CMostProperty {
    int m_424[4];

public:
    CMostColumn m_columns[6];
};

class CRadioTextProperty : public CMostProperty {
    int m_424;

public:
    CMostEnum m_station;
    CMostText m_texts[7];
};

class CStatusProperty : public CMostProperty {
    int m_424;

public:
    CMostEnum m_antenna;
    CMostEnum m_audio;
    CMostEnum m_channelMap;
    CMostEnum m_percentage;
    CMostEnum m_subscription;
    CMostEnum m_dataUpdate;
    CMostEnum m_dataSubscription;
    CMostEnum m_updateId;
};

class CFrequencyProperty : public CMostProperty {
public:
    CMostEnum m_right;
    CMostEnum m_left;
    int setRight(unsigned short frequency) __asm__("FUN_08955fcc");
    int setLeft(unsigned short frequency) __asm__("FUN_0895600c");
};

class CBerProperty : public CMostProperty {
public:
    CMostEnum m_errorBits;
    CMostEnum m_totalBits;
};

class COperatingModeProperty : public CMostProperty {
    int m_424[14];

public:
    CMostEnum m_mode;
    int setMode(int mode) __asm__("FUN_08955f1c");
    int setStation(unsigned char station) __asm__("FUN_08955f74");
};

class CSelectStationProperty : public CMostProperty {
    int m_424[14];

public:
    CMostEnum m_result;
    int setMode(int mode) __asm__("FUN_08955e6c");
    int setStation(unsigned char station) __asm__("FUN_08955ec4");
};

class CDebugCommandProperty : public CMostProperty {
    int m_424[2];

public:
    CMostEnum m_genId;
    CMostEnum m_system;
    CMostEnum m_version;
    CMostEnum m_majorRevision;
    CMostEnum m_minorRevision;
    CMostText m_description;
    int setSystem(unsigned char system) __asm__("FUN_0895604c");
};

class CSDARSTunerFBlock {
public:
    CServiceProviderProperty *serviceProvider() __asm__("FUN_0920a544");
    CTextProperty *electronicCode() __asm__("FUN_0920a556");
    CListProperty *categoryList() __asm__("FUN_0920a56a");
    CSignalQualityProperty *signalQuality() __asm__("FUN_0920a57e");
    CListProperty *stationList() __asm__("FUN_0920a592");
    CMostProperty *currentStationInfo() __asm__("FUN_0920a5a6");
    CRadioTextProperty *radioText() __asm__("FUN_0920a5ba");
    CTextProperty *electronicCodeDataModule() __asm__("FUN_0920a5ce");
    CSelectStationProperty *selectStation() __asm__("FUN_0920a5e2");
    CStatusProperty *subscriptionStatus() __asm__("FUN_0920a5f6");
    COperatingModeProperty *operatingMode() __asm__("FUN_0920a60a");
    CFrequencyProperty *toneFrequencies() __asm__("FUN_0920a61e");
    CBerProperty *bitErrorRate() __asm__("FUN_0920a632");
    CDebugCommandProperty *debugCommand() __asm__("FUN_0920a646");
    static unsigned char id() __asm__("FUN_0920a65a");
    unsigned char instance() const { return m_instance; }

private:
    int m_0[16];
    unsigned char m_instance;
};

class CByteStream {
public:
    unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_0[4];
    unsigned m_size;
};

struct CSDARSStatus {
    unsigned char percentage() const { return m_percentage; }

    int m_audio;
    int m_antenna;
    int m_channelMap;
    unsigned char m_percentage;
    int m_subscription;
    int m_dataUpdate;
    int m_dataSubscription;
    int m_updateRunning;
};

class CSDARSSignalQuality {
public:
    void set(int composite, int satellite, int terrestrial) __asm__("FUN_0907ad52");

private:
    int m_0[3];
};

class CSDARSStation {
public:
    bool operator==(const CSDARSStation &other) const __asm__("FUN_0907a730");
    CSDARSStation &operator=(const CSDARSStation &other) __asm__("FUN_0907a6d8");
    void clear() __asm__("FUN_0907a694");
    int isValid() const { return (signed char)m_number != -1; }
    unsigned char number() const { return m_number; }
    unsigned char sid() const { return m_sid; }
    const char *shortName() const { return m_shortName.c_str(); }
    const char *longName() const { return m_longName.c_str(); }
    unsigned char category() const { return m_category; }

    unsigned char m_number;
    unsigned char m_sid;
    CHBString m_shortName;
    CHBString m_longName;
    int m_subscribed;
    unsigned char m_category;
};

class CSDARSCategory {
public:
    unsigned char m_id;
    CHBString m_shortName;
    CHBString m_longName;
};

class CSDARSRadioText {
public:
    void set(unsigned char station, const CHBString &shortArtist, const CHBString &longArtist,
             const CHBString &artistId, const CHBString &shortTitle, const CHBString &longTitle,
             const CHBString &programId, const CHBString &composer) __asm__("FUN_0907a9d0");
    CSDARSRadioText &operator=(const CSDARSRadioText &other) __asm__("FUN_0907aaa4");
    void clear() __asm__("FUN_0907aa4c");
    void setStation(int station) { m_station = station; }

    unsigned char m_station;
    CHBString m_shortArtist;
    CHBString m_longArtist;
    CHBString m_artistId;
    CHBString m_shortTitle;
    CHBString m_longTitle;
    CHBString m_programId;
    CHBString m_composer;
};

class CSDARSVersionInfo {
public:
    unsigned char system() const { return m_system; }
    unsigned char genId() const { return m_genId; }
    unsigned char version() const { return m_version; }
    unsigned char majorRevision() const { return m_majorRevision; }
    unsigned char minorRevision() const { return m_minorRevision; }
    const char *description() const { return m_description.c_str(); }

    unsigned char m_system;
    unsigned char m_genId;
    unsigned char m_version;
    unsigned char m_majorRevision;
    unsigned char m_minorRevision;
    CHBString m_description;
};

class CSDARSStationList {
public:
    CSDARSStation &operator[](int i) __asm__("FUN_0892b644");
    const CSDARSStation &at(int i) const __asm__("FUN_089591f0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

class CSDARSCategoryList {
public:
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

class CSDARSVersionList {
public:
    CSDARSVersionInfo &operator[](int i) __asm__("FUN_0892b67c");
    void clear() __asm__("FUN_0895affc");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[5];
};

struct CSDARSSelection {
    bool operator==(const CSDARSSelection &other) const __asm__("FUN_089569fc");
    void operator=(const CSDARSSelection &other) __asm__("FUN_08956e04");
    void set(int mode, unsigned char station) __asm__("FUN_0895766c");
    void clear() __asm__("FUN_08956a26");

    int m_mode;
    unsigned char m_station;
};

struct CSDARSFrequencies {
    void set(unsigned short right, unsigned short left)
    {
        m_right = right;
        m_left = left;
    }
    void clear()
    {
        m_right = 0xffff;
        m_left = 0xffff;
    }
    int isValid() const { return m_right != 0xffff && m_left != 0xffff; }

    unsigned short m_right;
    unsigned short m_left;
};

struct CSDARSBitErrorRate {
    unsigned m_errorBits;
    unsigned m_totalBits;
};

class CAudioManagementProxy {
public:
    void registerSource(const int &type, unsigned char fblock, unsigned char instance,
                        unsigned char number) __asm__("FUN_08390948");
    void requestConnection(const int &source, const int &state) __asm__("FUN_08390ab4");
    void responseConnection(const int &source, const int &state) __asm__("FUN_08390b34");
    const int &audioAvailable(int &state) const
    {
        state = m_audioState;
        return m_audioAvailable;
    }
    const int &connectionSource(int &state) const
    {
        state = m_connectionState;
        return m_connectionSource;
    }

    int m_0[25];
    int m_audioAvailable;
    int m_104[33];
    int m_audioState;
    int m_240[3];
    int m_connectionState;
    int m_256[6];
    int m_connectionSource;
};

class CNotificationEvent {
public:
    int m_0[7];
    unsigned m_id;
};

class CSDARSTunerPresCtrlBase {
public:
    virtual ~CSDARSTunerPresCtrlBase();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void requestSelectStation(const int &mode, const unsigned char &station);
    virtual void vf8();
    virtual void requestSelectOperatingMode(const int &mode, const unsigned char &station);

private:
    int m_4[4];
};

class CSPHSDARSTunerStub {
public:
    virtual ~CSPHSDARSTunerStub();
    virtual void vf2();
    virtual void vf3();
    virtual void setServiceProvider(const int &provider);
    virtual void setElectronicCode(const CHBString &code);
    virtual void setElectronicCodeDataModule(const CHBString &code);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void setDeviceState(const int &state);
    void notify(unsigned id) __asm__("FUN_091a1ee0");
    CHBString &electronicCode() { return m_electronicCode; }
    CHBString &electronicCodeDataModule() { return m_electronicCodeDataModule; }
    CSDARSStatus &status() { return m_status; }
    CSDARSSignalQuality &signalQuality() { return m_signalQuality; }
    CSDARSStation &currentStation() { return m_currentStation; }
    CSDARSStationList &stationList() { return m_stationList; }
    CSDARSCategoryList &categoryList() { return m_categoryList; }
    CSDARSRadioText &radioText() { return m_radioText; }

    int m_4[27];
    CHBString m_electronicCode;
    CHBString m_electronicCodeDataModule;
    int m_120[12];
    CSDARSStatus m_status;
    CSDARSSignalQuality m_signalQuality;
    CSDARSStation m_currentStation;
    CSDARSStationList m_stationList;
    CSDARSCategoryList m_categoryList;
    CSDARSRadioText m_radioText;
    int m_320[13];
};

class CSPHSDARSTunerEngineeringStub {
public:
    virtual ~CSPHSDARSTunerEngineeringStub();
    void notify(unsigned id) __asm__("FUN_091a2f48");
    int &operatingMode() { return m_operatingMode; }
    CSDARSFrequencies &frequencies() { return m_frequencies; }
    unsigned short &rightFrequency() { return m_frequencies.m_right; }
    const unsigned short &rightFrequency() const { return m_frequencies.m_right; }
    const unsigned short &leftFrequency() const { return m_frequencies.m_left; }
    unsigned short &leftFrequency() { return m_frequencies.m_left; }
    CSDARSBitErrorRate &bitErrorRate() { return m_bitErrorRate; }
    CSDARSVersionList &versions() { return m_versions; }

    int m_4[26];
    int m_operatingMode;
    CSDARSFrequencies m_frequencies;
    CSDARSBitErrorRate m_bitErrorRate;
    CSDARSVersionList m_versions;
    int m_148[4];
};

class CSGPersistencyClient {
public:
    virtual ~CSGPersistencyClient();
    void requestStore(const CHBString &key) __asm__("FUN_08527458");
    void requestLoad(const CHBString &key) __asm__("FUN_085273bc");

private:
    int m_4[26];
};

class CTimerListener {
public:
    virtual ~CTimerListener();

private:
    int m_4[3];
};

class CFBlockInfoListener {
public:
    virtual ~CFBlockInfoListener();

private:
    int m_4[3];
};

class CAudioManagementListener {
public:
    virtual ~CAudioManagementListener();

private:
    int m_4[3];
};

class CPersistencyListener {
public:
    virtual ~CPersistencyListener();

private:
    int m_4[3];
};

class CSDARSTunerPresCtrl : public CSDARSTunerPresCtrlBase,
                            public CSPHSDARSTunerStub,
                            public CSPHSDARSTunerEngineeringStub,
                            public CSGPersistencyClient,
                            public CTimerListener,
                            public CFBlockInfoListener,
                            public CAudioManagementListener,
                            public CPersistencyListener {
public:
    void clearRadioTexts() __asm__("FUN_089560d2");
    void processPersistencyEvent(const CNotificationEvent &event) __asm__("FUN_08956158");
    void printOperatingMode() __asm__("FUN_08956258");
    void printBer() __asm__("FUN_08956314");
    void requestLoadData() __asm__("FUN_0895638c");
    void startListNotifications() __asm__("FUN_089563d0");
    void processStatusServiceProvider() __asm__("FUN_08956420");
    void processStatusElectronicCode() __asm__("FUN_089564d4");
    void processStatusCategoryList(unsigned pos) __asm__("FUN_08956550");
    void processStatusElectronicCodeDataModule() __asm__("FUN_0895665c");
    void printRequestStatus(const char *text, int status) __asm__("FUN_089566d8");
    void printSelection(const char *text, int mode, unsigned char station) __asm__("FUN_08956968");
    void processStatusBer() __asm__("FUN_08956a40");
    void processStatusToneFrequencies() __asm__("FUN_08956ae4");
    void printSignalQuality(const char *text, int quality) __asm__("FUN_08956b78");
    void processStatusSignalQuality() __asm__("FUN_08956bf4");
    void printStation(int index, const CSDARSStation &station) __asm__("FUN_08956d84");
    void sendVersionRequest(unsigned char system) __asm__("FUN_08956e1c");
    void sendSelectOperatingMode(const CSDARSSelection &selection) __asm__("FUN_08956e80");
    void sendToneFrequencies(const CSDARSFrequencies &frequencies) __asm__("FUN_08956fdc");
    void resetEngineering() __asm__("FUN_08957040");
    void deviceDisconnected() __asm__("FUN_08957088");
    void updateOperatingMode() __asm__("FUN_08957294");
    void processResultSelectOperatingMode(int error) __asm__("FUN_08957390");
    void requestToneFrequencies(const int &on, const unsigned short &right,
                                const unsigned short &left) __asm__("FUN_08957454");
    void registerAudioSources() __asm__("FUN_0895751c");
    void processAudioManagementEvent(const CNotificationEvent &event) __asm__("FUN_089575f0");
    void printCategory(int index, const CSDARSCategory &category) __asm__("FUN_08957680");
    void printRadioText(int index, const CSDARSRadioText &text) __asm__("FUN_089578fc");
    void printRadioTexts() __asm__("FUN_08957a9c");
    void processStatusRadioText() __asm__("FUN_08957b04");
    const char *selectionStateName(int state) __asm__("FUN_08957c94");
    void setSelectionState(int state) __asm__("FUN_08957d10");
    void sendSelectStation() __asm__("FUN_08957d94");
    const char *dataStatusText(const CSDARSStatus &status) __asm__("FUN_08957ef8");
    const char *subscriptionStatusText(const CSDARSStatus &status) __asm__("FUN_08957f5c");
    void processStatusStationList(unsigned pos) __asm__("FUN_08957fcc");
    const char *audioStatusText(const CSDARSStatus &status) __asm__("FUN_089581a8");
    void processStatusSubscription() __asm__("FUN_08958204");
    void printCategoryList() __asm__("FUN_08958db8");
    void printStationList() __asm__("FUN_08958e04");
    int findStation(unsigned char station, bool byNumber) __asm__("FUN_08958e50");
    void checkCurrentStation() __asm__("FUN_08958ed4");
    void printVersions() __asm__("FUN_08958fec");
    void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) __asm__("FUN_089590a8");
    void selectStation(int mode, unsigned char station) __asm__("FUN_08959228");
    void retuneSelectedStation() __asm__("FUN_089593e0");
    void processStatusCurrentStationInfo() __asm__("FUN_089594dc");
    void processStatus(void *context, const struct CMostMessage &message) __asm__("FUN_0895969c");
    void deviceConnected() __asm__("FUN_089597bc");
    void processResultSelectStation(int error) __asm__("FUN_089599e8");
    void endOfStationListDetected() __asm__("FUN_0895b038");
    void endOfCategoryListDetected() __asm__("FUN_0895b5cc");

    CSDARSTunerFBlock *m_tuner;
    CAudioManagementProxy *m_audioManagement;
    void *m_persistency;
    const char *m_persistencyKey;
    int m_deviceConnected;
    int m_audioAvailable;
    int m_audioPending;
    CSDARSSelection m_requested;
    CSDARSSelection m_sent;
    CSDARSSelection m_772;
    CSDARSFrequencies m_requestedFrequencies;
    signed char m_versionSystem;
    int m_selectStationStatus;
    int m_operatingModeStatus;
    int m_debugStatus;
    CHBTimer m_selectStationTimer;
    CHBTimer m_operatingModeTimer;
    CHBTimer m_debugTimer;
    CHBTimer m_stationListTimer;
    CHBTimer m_categoryListTimer;
    CPositionSet m_stationPositions;
    CPositionSet m_categoryPositions;
    CHBTimer m_notificationTimer;
    unsigned m_notificationTime;
    int m_persistencyLoaded;
    int m_notificationTimeValid;
    int m_stationListReceived;
    int m_categoryListReceived;
    CHBTimer m_updateTimer;
    int m_updateCount;
    int m_updateTotal;
    int m_selectionPending;
    unsigned char m_updateId;
    CHBTimer m_radioTextTimer;
    CSDARSRadioText m_storedRadioText;
    CSDARSRadioText m_radioTexts[256];
};

#endif
