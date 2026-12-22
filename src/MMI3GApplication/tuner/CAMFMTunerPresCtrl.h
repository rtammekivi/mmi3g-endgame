#ifndef CAMFMTUNERPRESCTRL_H
#define CAMFMTUNERPRESCTRL_H
#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CTimerClient;

class CHBTimer {
public:
    CHBTimer(CTimerClient *client);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int count) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

    int isRunning() const { return m_running != 0; }

private:
    int m_0[3];
    int m_running;
};

struct CHBTimerEvent {
    int m_0[5];
    const CHBTimer *timer;
};

struct CHBUpdateEvent {
    int m_0[7];
    unsigned id;
};

struct SLogDevInfoEvent {
    int m_0[5];
    unsigned type;
    unsigned short deviceId;
    unsigned short functionId;
};

struct SDeviceStation {
    int isHD() const { return hdState != 0; }
    int frequency;
    int pi;
    int m_8;
    int subChannel;
    int m_16;
    CHBString name;
    unsigned char hdState;
    int tp;
    int ta;
    int music;
    int m_40;
    int hdAvailable;
};

struct SDeviceActiveStation {
    int waveband;
    SDeviceStation station;
};

struct SDeviceStationList {
    const SDeviceStation &operator[](int i) const __asm__("FUN_087e0c98");
    int count;
    int m_4[14];
};

struct SDeviceAMStationList : public SDeviceStationList {
    int waveband;
};

struct SStationFlags {
    int hasRds() const { return rds; }
    unsigned char rds : 1;
    unsigned char tp : 1;
    unsigned char ta : 1;
    unsigned char music : 1;
    unsigned char scrolling : 1;
    unsigned char hd : 1;
};

struct SStation {
    SStation() __asm__("_ZN8SStationC1Ev");
    void set(const CHBString &name, int frequency, unsigned short pi, unsigned char subChannel, int waveband, int rds,
             int tp, int ta, int music, int scrolling, int hd) __asm__("FUN_087dbe4c");
    bool operator==(const SStation &station) const __asm__("FUN_090736c0");
    SStation &operator=(const SStation &station) __asm__("FUN_090734c4");
    CHBString name;
    int frequency;
    unsigned short pi;
    SStationFlags flags;
    unsigned char subChannel;
    int waveband;
    SStationFlags &getFlags() { return flags; }
    const SStationFlags &getFlags() const { return flags; }
};

struct SStationList {
    SStation &operator[](int i) __asm__("FUN_087e03a8");
    const SStation &at(int i) const __asm__("FUN_087df784");
    void clear() __asm__("FUN_087e2970");
    void append(const SStation &station) __asm__("FUN_087e2d94");
    int count;
    int m_4[6];
};

struct SFrequencyList {
    const unsigned short &operator[](int i) __asm__("FUN_080860a8");
    void resize(int size, const unsigned short &value) __asm__("FUN_0806b6c8");
    void clear() { resize(0, 0); }
    void append(const unsigned short &frequency) __asm__("FUN_08064768");
    void insert(int at, int size, const unsigned short *frequencies) __asm__("FUN_08064668");
    int count;
    int m_4[3];
};

struct SWavebandInfo {
    SWavebandInfo() __asm__("_ZN13SWavebandInfoC1Ev");
    int waveband;
    unsigned lowerFrequency;
    unsigned upperFrequency;
    int step;
    int unit;
};

struct SDeviceWaveband {
    int lowerFrequency;
    int upperFrequency;
    int step;
    CHBString name;
};

struct SDeviceWavebands {
    SDeviceWaveband fm;
    SDeviceWaveband sw;
    SDeviceWaveband mw;
    SDeviceWaveband lw;
};

struct SWavebandInfoList {
    SWavebandInfo &operator[](int i) __asm__("FUN_087dfa9c");
    void clear() __asm__("FUN_087e305c");
    void append(const SWavebandInfo &info) __asm__("FUN_087e31c8");
    int count;
    int m_4[7];
};

struct SRadioText {
    unsigned short pi;
    CHBString text;
};

struct SRadioTextParts {
    CHBString a;
    CHBString b;
};

struct STestDataA {
    void set(const int *values) __asm__("FUN_090740a0");
    void changed() __asm__("FUN_0907410c");
    int m_0[3];
};

struct STestDataB {
    void set(const int *values) __asm__("FUN_090741c8");
    void changed() __asm__("FUN_0907428c");
    char m_0[6];
    void setIndex(unsigned char value) { index = value; }
    unsigned char index;
    char m_7[37];
};

struct STestDataC {
    void set(const int *values) __asm__("FUN_090743b4");
    void changed() __asm__("FUN_09074424");
    int m_0[3];
};

struct STestDataD {
    void set(const int *values) __asm__("FUN_090744f0");
    void changed() __asm__("FUN_090745c4");
    int m_0[7];
};

struct STestDataE {
    void set(const int *values) __asm__("FUN_090746bc");
    void changed() __asm__("FUN_0907478c");
    char m_0[6];
    void setIndex(unsigned char value) { index = value; }
    unsigned char index;
    char m_7[33];
};

struct STestDataF {
    void set(const int *values) __asm__("FUN_090748d4");
    void changed() __asm__("FUN_090749f4");
    char m_0[12];
    void setIndex(unsigned char value) { index = value; }
    unsigned char index;
    char m_13[3];
};

struct STunerDiagData {
    void changed() __asm__("FUN_09074bb4");
    void clear() __asm__("FUN_09074b44");
    unsigned char fieldStrength[3];
    int frequency[3];
};

struct SBlendingData {
    int spsMute;
    int spsDemute;
    int mps;
    int am;
};

struct STuneStation {
    STuneStation() __asm__("_ZN12STuneStationC1Ev");
    ~STuneStation() __asm__("_ZN12STuneStationD1Ev");
    int frequency;
    int pi;
};

struct SStationHD {
    SStationHD() __asm__("_ZN10SStationHDC1Ev");
    ~SStationHD() __asm__("_ZN10SStationHDD1Ev");
    int frequency;
    int pi;
    unsigned char subChannel;
};

class CSGClient {
public:
    CSGClient() {}
    virtual ~CSGClient() {}
    virtual void processUpdate();
    int m_4[3];
};

class CAMFMTunerClient;
class CHDTunerClient;

class CSGAMFMTunerProxy {
public:
    void addClient(unsigned id, CAMFMTunerClient *client) __asm__("FUN_08faef78");
    void requestTuneStation(const STuneStation &station) __asm__("FUN_08faefe0");
    void requestSeek(const int &direction, int mode) __asm__("FUN_08faf024");
    void requestAbortSeek() __asm__("FUN_08faf064");
    void requestStartAutostore() __asm__("FUN_08faf08c");
    void requestAbortAutostore() __asm__("FUN_08faf0b4");
    void requestSwitchAF(int off) __asm__("FUN_08faf0dc");
    void requestSwitchAnnouncement(unsigned char mask) __asm__("FUN_08faf114");
    void requestAbortAnnouncement(int mask) __asm__("FUN_08faf14c");
    void requestStepDown(int steps) __asm__("FUN_08faf184");
    void requestStepUp(int steps) __asm__("FUN_08faf1bc");
    void requestSwitchREG(const int &mode) __asm__("FUN_08faf1f4");
    void requestTuneWaveband(const int &waveband) __asm__("FUN_08faf22c");
    void requestLinkingDevice(int available) __asm__("FUN_08faf264");

    int m_0[25];
    SDeviceActiveStation activeStation;
    int seekState;
    int autostoreState;
    char m_160[60];
    int afOff;
    unsigned char announcementStatus;
    unsigned char announcementMask;
    int announcementSwitch;
    SDeviceStationList fmStations;
    SDeviceAMStationList amStations;
    int m_356[5];
    int deviceReady;
    unsigned short occupation;
    SDeviceWavebands wavebands;
    int m_448[4];
    int regMode;
    SRadioTextParts radioText;
    int m_476[3];
    int tpAvailable;
    int m_492[13];
    int activeStationStatus;
    int seekStatus;
    int autostoreStatus;
    int m_556;
    int afStatus;
    int m_564;
    int announcementSwitchStatus;
    int fmStationListStatus;
    int m_576;
    int deviceStatus;
    int wavebandInfoStatus;
    int m_588;
    int regStatus;
    int radioTextStatus;
    int m_600[3];
    int tpStatus;
    int m_616;
    int amStationListStatus;
    int occupationStatus;
};

struct STestData {
    int type;
    unsigned char index;
    int values[6];
};

class CSGAMFMTunerEngineeringProxy {
public:
    void addClient(unsigned id, CSGClient *client) __asm__("FUN_08fae2a4");
    void removeClient(unsigned id, CSGClient *client) __asm__("FUN_08fae2b8");
    void setActive(int active) __asm__("FUN_08fae320");
    void resetTestMode() __asm__("FUN_08fae354");
    void setTestMode(const int &mode, unsigned char index) __asm__("FUN_08fae37c");
    int switchBackgroundTuner(CSGClient *client, const int &mode) __asm__("FUN_08fae3c0");
    int requestFieldStrength(CSGClient *client, int tuner) __asm__("FUN_08fae418");
    void setTunerFrequency(CSGClient *client, unsigned char tuner, int frequency) __asm__("FUN_08fae470");
    int requestTunerFrequency(CSGClient *client, int tuner) __asm__("FUN_08fae4d4");
    void setRegionCode(const int &region) __asm__("FUN_08fae52c");
    int requestRegionCode(CSGClient *client) __asm__("FUN_08fae564");

    int m_0[25];
    STestData testData;
    int active;
    int testDataStatus;
    int activeStatus;
    int m_144[2];
    int fieldStrengthStatus;
    int m_156;
    int tunerNumberStatus;
    int tunerFrequencyStatus;
    int regionCodeStatus;
    int m_172[9];
    unsigned char tunerNumber;
    unsigned char fieldStrength;
    int tunerFrequency;
    int regionCode;
};

class CSGHDTunerProxy {
public:
    void addClient(unsigned id, CHDTunerClient *client) __asm__("FUN_08fad9f8");
    void requestSetMode(const int &mode) __asm__("FUN_08fada5c");
    void requestSelectStation(const SStationHD &station) __asm__("FUN_08fada90");

    char m_0[100];
    int mode;
    int m_104[7];
    int modeStatus;
};

class CSGHDTunerEngineeringProxy;
class CLogDevClient;

class CHDNotifier {
public:
    virtual void notifierSlot0();
    virtual void notifierSlot1();
    virtual void notifierSlot2();
    virtual void invalidate();
    int enable() __asm__("FUN_08c5d65c");
    int disable() __asm__("FUN_08c5d4d0");
    void attach(CLogDevClient *client) __asm__("FUN_08c6dc20");
    void detach(CLogDevClient *client) __asm__("FUN_08c6e32c");
};

class CLogDevice {
public:
    void detach(CLogDevClient *client) __asm__("FUN_08c6f068");
};

class CHBBinData;

class CHBDataValue {
public:
    const CHBBinData &value() const __asm__("FUN_0809baa4");
    int m_0[6];
};

class CFMUsageNotifier : public CHDNotifier {
public:
    void reset() __asm__("FUN_0920f298");
    const CHBBinData &getUsage() const { return usage.value(); }
    int m_4[112];
    CHBDataValue usage;
};

class CFollowingMaster : public CLogDevice {
public:
    int m_0[288];
    CFMUsageNotifier fmUsage;
};

class CHDAttribute : public CHDNotifier {
public:
    int request(int kind) __asm__("FUN_08c5ae20");
};

class CHDTextValue {
public:
    const CHBString &value() const __asm__("FUN_08c57118");
    int m_0[12];
};

class CHDByteValue {
public:
    int value() const __asm__("FUN_0809d03c");
    int set(unsigned char value) __asm__("FUN_0809d088");
    int m_0[6];
};

class CHDFrequencyValue {
public:
    int value() const __asm__("FUN_0809d514");
    int m_0[6];
};

class CHDProgramValue {
public:
    int value() const __asm__("FUN_0809d2a8");
    int m_0[6];
};

class CHDFlagsValue {
public:
    int value(int index) const __asm__("FUN_08c58078");
    int m_0[9];
};

class CHDSwitchValue {
public:
    int value() const __asm__("FUN_0809e6ec");
    int m_0[5];
};

class CHDSwitchAttribute : public CHDNotifier {
public:
    int request(int kind) __asm__("FUN_08c5b6ac");
    int m_4[105];
    CHDSwitchValue active;
};

class CHDAttributeFlags {
public:
    void set(int flag) __asm__("FUN_0809b566");

private:
    int m_0[12];
};

class CHDBlendingAttribute : public CHDAttribute {
public:
    int setMode(int mode) __asm__("FUN_087dc090");
    int setSpsMute(unsigned char threshold) __asm__("FUN_087dc0e4");
    int setSpsDemute(unsigned char threshold) __asm__("FUN_087dc130");
    int setMps(unsigned char threshold) __asm__("FUN_087dc17c");
    int setAm(unsigned char threshold) __asm__("FUN_087dc1c8");

private:
    int m_4[93];
    CHDAttributeFlags m_changed;

public:
    CHDByteValue mode;
    CHDByteValue spsMute;
    CHDByteValue spsDemute;
    CHDByteValue mps;
    CHDByteValue am;
};

class CHDCalibrationAttribute : public CHDSwitchAttribute {
public:
    int setCalibration(int on) __asm__("FUN_087dbfe0");
};

class CHDBerSwitchAttribute : public CHDSwitchAttribute {
public:
    int setSwitch(int on) __asm__("FUN_087dc038");
};

class CHDMeasurementsResetAttribute : public CHDNotifier {
public:
    int request(int kind) __asm__("FUN_08c65774");
};

class CHDActiveStationAttribute : public CHDNotifier {
public:
    int m_4[106];
    CHDTextValue name;
    CHDByteValue signalState;
    CHDFrequencyValue frequency;
    CHDByteValue subChannel;
    CHDProgramValue pi;
    CHDFlagsValue traffic;
    CHDByteValue programsAvailable;
    CHDByteValue m_632;
    CHDByteValue contentType;
    CHDSwitchValue digital;
    CHDSwitchValue audioPlaying;
    CHDByteValue quality;
    CHDByteValue program;
    CHDByteValue m_768;
    CHDTextValue stationName;
    CHDTextValue artist;
    CHDTextValue title;
    CHDTextValue album;
};

class CHDSoftwareVersionAttribute : public CHDAttribute {
public:
    int m_4[105];
    CHDTextValue version;
};

class CHDStatusAttribute : public CHDNotifier {
public:
    int m_4[105];
    CHDByteValue primaryServiceMode;
    CHDSwitchValue signalAcquired;
    CHDSwitchValue sisCrcPassed;
    CHDSwitchValue audioAcquired;
    CHDSwitchValue m_508;
    CHDByteValue m_528;
    CHDByteValue m_552;
    CHDByteValue m_576;
    CHDProgramValue m_600;
};

struct SHDBerAttributeEntry {
    CHDByteValue first;
    CHDByteValue second;
    CHDFrequencyValue rate;
};

class CHDBerAttribute : public CHDNotifier {
public:
    int m_4[105];
    SHDBerAttributeEntry entries[5];
};

class CHDPerformanceAttribute : public CHDNotifier {
public:
    int m_4[105];
    CHDProgramValue sisAcquisitionTime;
    CHDProgramValue audioAcquisitionTime;
    CHDByteValue signalToNoise;
    CHDProgramValue analogAudioTime;
    CHDByteValue blendingCounter;
};

class CHDProgramDataAttribute : public CHDNotifier {
public:
    int m_4[106];
    CHDTextValue owner;
    CHDFrequencyValue id;
    CHDTextValue commentTitle;
    CHDTextValue comment;
    CHDTextValue price;
    CHDTextValue validUntil;
    CHDTextValue contactUrl;
    CHDByteValue receivedAs;
    CHDTextValue seller;
    CHDTextValue description;
    CHDTextValue logoType;
    CHBDataValue logo;
};

class CHDTunerDevice : public CLogDevice {
public:
    CHDNotifier *availability() __asm__("FUN_084ec4d4");
    CHDStatusAttribute *status() __asm__("FUN_084ec6c8");
    CHDActiveStationAttribute *activeStation() __asm__("FUN_084ec6b4");
    CHDBerAttribute *ber() __asm__("FUN_084ec6dc");
    CHDPerformanceAttribute *performance() __asm__("FUN_084ec6f4");
    CHDProgramDataAttribute *programData() __asm__("FUN_084ec420");
    CHDBlendingAttribute *blending() __asm__("FUN_084ec814");
    CHDCalibrationAttribute *calibration() __asm__("FUN_084ec724");
    CHDSoftwareVersionAttribute *softwareVersion() __asm__("FUN_084ec754");
    CHDBerSwitchAttribute *berSwitch() __asm__("FUN_084ec7e4");
    CHDMeasurementsResetAttribute *measurementsReset() __asm__("FUN_084ec73c");
    CHDSwitchAttribute *hardwareCheck() __asm__("FUN_084ec4ac");

    int m_0[3];
    int available;
};

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);
    ~CInterfaceVersion();
    int operator==(const CInterfaceVersion &version) const __asm__("FUN_0836a704");

private:
    int m_0[2];
};

class CHBInStream {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    int m_0;
};

class CHBOutStream {
    int m_0[2];
};

class CHBBinData : public CHBInStream, public CHBOutStream {
public:
    CHBBinData(int capacity);
    ~CHBBinData();
    int m_12;
    unsigned size;
    int m_20;
};

enum EPersistencyKey { PERSISTENCY_FM_LIST = 1, PERSISTENCY_MW_LIST, PERSISTENCY_LW_LIST };

class CSGPersistencyProxy {
public:
    void addClient(const CHBString &name) __asm__("FUN_08529688");
    void removeClient(const CHBString &name) __asm__("FUN_085296cc");
    int requestStoreData(CSGClient *client, const CHBString &name, int key, const CInterfaceVersion &version,
                         const CHBBinData &data, const int &storage, const int &mode) __asm__("FUN_08529710");

    int m_0[29];
    int storeStatus;
    int m_120;
    unsigned char storedKey;
};

class CPresCtrlBase {
public:
    CPresCtrlBase();
    virtual ~CPresCtrlBase();
    int m_4[4];
};

struct SAdditionalStationInfoHD {
    SAdditionalStationInfoHD();
    ~SAdditionalStationInfoHD();
    void set(const int &audioPlaying, const int &audioAvailable, const unsigned char &program,
             const unsigned char &quality, const unsigned char &programsAvailable, const CHBString &stationName,
             const CHBString &artist, const CHBString &album, const CHBString &title) __asm__("FUN_09073b8c");
    int operator==(const SAdditionalStationInfoHD &info) const __asm__("FUN_09073940");
    SAdditionalStationInfoHD &operator=(const SAdditionalStationInfoHD &info) __asm__("FUN_09073b14");
    int audioPlaying;
    int audioAvailable;
    unsigned char program;
    unsigned char programsAvailable;
    unsigned char quality;
    CHBString stationName;
    CHBString artist;
    CHBString album;
    CHBString title;
};

class CHBByteList {
public:
    CHBByteList();
    ~CHBByteList();
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    int count;
    int m_4[3];
};

struct SProgramDataHD {
    void set(const CHBString &owner, const int &id, const CHBString &commentTitle, const CHBString &comment,
             const CHBString &price, const CHBString &validUntil, const CHBString &contactUrl,
             const unsigned char &receivedAs, const CHBString &seller, const CHBString &description,
             const CHBString &logoType, const CHBByteList &logo) __asm__("FUN_09073dfc");
    unsigned char receivedAs;
    int id;
    CHBString owner;
    CHBString commentTitle;
    CHBString comment;
    CHBString price;
    CHBString validUntil;
    CHBString contactUrl;
    CHBString seller;
    CHBString description;
    CHBString logoType;
    CHBByteList logo;
};

struct SStatusHD {
    unsigned char primaryServiceMode;
    int signalAcquired;
    int sisCrcPassed;
    int audioAcquired;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    unsigned short m_24;
};

struct SBerHD {
    unsigned char first0;
    unsigned char second0;
    int rate0;
    unsigned char first1;
    unsigned char second1;
    int rate1;
    unsigned char first2;
    unsigned char second2;
    int rate2;
    unsigned char first3;
    unsigned char second3;
    int rate3;
    unsigned char first4;
    unsigned char second4;
    int rate4;
};

struct SPerformanceHD {
    unsigned short sisAcquisitionTime;
    unsigned short audioAcquisitionTime;
    unsigned char signalToNoise;
    unsigned short analogAudioTime;
    unsigned char blendingCounter;
};

class CSPHAMFMTunerStub {
public:
    CSPHAMFMTunerStub();
    virtual ~CSPHAMFMTunerStub();
    virtual void stubSlot2();
    virtual void stubSlot3();
    virtual void setActiveStation(const SStation &station);
    virtual void setCurrentWaveband(const int &waveband);
    virtual void stubSlot6();
    virtual void stubSlot7();
    virtual void stubSlot8();
    virtual void stubSlot9();
    virtual void setAF(int on);
    virtual void setREG(const int &mode);
    virtual void setOccupation(int occupation);
    virtual void setDeviceState(const int &state) __asm__("FUN_0912b438");
    virtual void stubSlot14();
    virtual void stubSlot15();
    virtual void stubSlot16();
    virtual void stubSlot17();
    virtual void stubSlot18();
    virtual void stubSlot19();
    virtual void stubSlot20();
    virtual void stubSlot21();
    virtual void stubSlot22();
    virtual void stubSlot23();
    virtual void stubSlot24();
    virtual void stubSlot25();
    virtual void stubSlot26();
    virtual void stubSlot27();
    virtual void responseTuneWaveband(const int &status);
    virtual void responseTuneFrequencySteps(const int &status);
    virtual void responseSelectStation(const int &status);
    virtual void responseSeekStation(const int &status);
    virtual void responseAutostore(const int &status);
    virtual void stubSlot33();
    virtual void stubSlot34();
    void notifyChanged(unsigned id) __asm__("FUN_0912aed0");

    int m_24[26];
    SStation activeStation;
    SStationList fmStations;
    SFrequencyList mwStations;
    SFrequencyList lwStations;
    SWavebandInfoList wavebands;
    SRadioText radioText;
    int m_244[4];
    int hdMode;
    SAdditionalStationInfoHD additionalInfo;
    SProgramDataHD programData;
    int m_352[13];
    SProgramDataHD &getProgramData() { return programData; }
    SAdditionalStationInfoHD &getAdditionalInfo() { return additionalInfo; }
    int getHDMode() const { return hdMode; }
    SStation &getActiveStation() { return activeStation; }
    void clearMWStations()
    {
        mwStations.clear();
        notifyChanged(0xc0000008);
    }
    void clearLWStations()
    {
        lwStations.clear();
        notifyChanged(0xc0000009);
    }
};

class CSPHAMFMTunerEngineeringStub {
public:
    CSPHAMFMTunerEngineeringStub();
    virtual ~CSPHAMFMTunerEngineeringStub();
    virtual void engSlot2();
    virtual void engSlot3();
    virtual void setTestMode(const int &mode);
    virtual void engSlot5();
    virtual void engSlot6();
    virtual void engSlot7();
    virtual void engSlot8();
    virtual void engSlot9();
    virtual void engSlot10();
    virtual void setBackgroundTuner(const int &mode) __asm__("FUN_0912ea0c");
    virtual void engSlot12();
    virtual void setRegionCode(const int &region);
    virtual void setAnnouncementStatusV(const int &status);
    virtual void engSlot15();
    virtual void engSlot16();
    virtual void engSlot17();
    virtual void setLinkingDevice(int available);
    virtual void engSlot19();
    virtual void engSlot20();
    virtual void engSlot21();
    virtual void engSlot22();
    virtual void engSlot23();
    virtual void engSlot24();
    virtual void engSlot25();
    virtual void engSlot26();
    virtual void engSlot27();
    virtual void engSlot28();
    virtual void engSlot29();
    virtual void engSlot30();
    virtual void engSlot31();
    virtual void engSlot32();
    virtual void engSlot33();
    virtual void engSlot34();
    virtual void engSlot35();
    virtual void engSlot36();
    virtual void engSlot37();
    virtual void engSlot38();
    virtual void engSlot39();
    virtual void engSlot40();
    virtual void engSlot41();
    void setAnnouncementStatus(const int &status) __asm__("FUN_0912e95c");
    void setAnnouncementSwitch(const int &mask) __asm__("FUN_0912e8fc");
    void setAnnouncementMask(unsigned char mask) __asm__("FUN_0912e8c0");
    void setTPAvailable(int available) __asm__("FUN_0912e884");
    void notifyEngineeringChanged(unsigned id) __asm__("FUN_0912de24");

    int m_408[27];
    STestDataA testDataA;
    STestDataB testDataB;
    STestDataC testDataC;
    STestDataD testDataD;
    STestDataE testDataE;
    STestDataF testDataF;
    int backgroundTuner;
    STunerDiagData diagData;
    int m_688;
    int tunerTestMode;
    int m_696[4];
    SBlendingData blendingData;
    int m_728;
    SStatusHD statusHD;
    CHBString softwareVersion;
    SBerHD berHD;
    SPerformanceHD performanceHD;
    int berSwitch;
    int calibration;
    int m_824[23];
    SBlendingData &getBlendingData() { return blendingData; }
    SStatusHD &getStatusHD() { return statusHD; }
    CHBString &getSoftwareVersion() { return softwareVersion; }
    SBerHD &getBerHD() { return berHD; }
    SPerformanceHD &getPerformanceHD() { return performanceHD; }
    int &getBerSwitch() { return berSwitch; }
    int &getCalibration() { return calibration; }
    int getTunerTestMode() const { return tunerTestMode; }
};

class CSGPersistencyClient {
public:
    CSGPersistencyClient();
    virtual ~CSGPersistencyClient();
    virtual void persistencySlot2();
    virtual void persistencySlot3();
    virtual void persistencySlot4();
    virtual void persistencySlot5();
    virtual void persistencySlot6();
    virtual void persistencySlot7();
    virtual void persistencySlot8();
    virtual void persistencySlot9();
    virtual void persistencySlot10();
    virtual void persistencySlot11();
    void responseStoreGeneralData(const CHBString &name) __asm__("FUN_08527458");
    void responseLoadGeneralData(const CHBString &name) __asm__("FUN_085273bc");
    int m_920[26];
};

class CAMFMTunerClient : public CSGClient {
public:
    CAMFMTunerClient();
    virtual ~CAMFMTunerClient();
    virtual void processUpdate();
};

class CEngineeringClient : public CSGClient {
public:
    CEngineeringClient();
    virtual ~CEngineeringClient();
    virtual void processUpdate();
};

class CTimerClient : public CSGClient {
public:
    CTimerClient();
    virtual ~CTimerClient();
    virtual void processUpdate();
};

class CLogDevClient : public CSGClient {
public:
    CLogDevClient();
    virtual ~CLogDevClient();
    virtual void processUpdate();
};

class CPersistencyClient : public CSGClient {
public:
    CPersistencyClient();
    virtual ~CPersistencyClient();
    virtual void processUpdate();
};

class CHDTunerClient : public CSGClient {
public:
    CHDTunerClient();
    virtual ~CHDTunerClient();
    virtual void processUpdate();
};

class CHDTunerEngineeringClient : public CSGClient {
public:
    CHDTunerEngineeringClient();
    virtual ~CHDTunerEngineeringClient();
    virtual void processUpdate();
};


enum EWaveband { WAVEBAND_UNKNOWN, WAVEBAND_FM, WAVEBAND_SW, WAVEBAND_MW, WAVEBAND_LW };

enum ERequestStatus { REQUEST_RUNNING = 1, REQUEST_DONE, REQUEST_ABORTED, REQUEST_FAILURE };

class CAMFMTunerPresCtrl : public CPresCtrlBase,
                           public CSPHAMFMTunerStub,
                           public CSPHAMFMTunerEngineeringStub,
                           public CSGPersistencyClient,
                           public CAMFMTunerClient,
                           public CEngineeringClient,
                           public CTimerClient,
                           public CLogDevClient,
                           public CPersistencyClient,
                           public CHDTunerClient,
                           public CHDTunerEngineeringClient {
public:
    CAMFMTunerPresCtrl();
    virtual ~CAMFMTunerPresCtrl();
    virtual void getInterfaceVersion();
    virtual void processLogDevInfoEvent(const SLogDevInfoEvent &event) __asm__("FUN_087e216c");
    virtual void processTimerEvent(const CHBTimerEvent &event) __asm__("FUN_087e0b04");
    virtual void processPersistencyEvent(const CHBUpdateEvent &event) __asm__("FUN_087dc368");
    virtual void requestTuneWaveband(const int &waveband) __asm__("FUN_087e0284");
    virtual void requestTuneFrequencySteps(const int &steps) __asm__("FUN_087dc5d8");
    virtual void requestSelectStation(const int &frequency, const unsigned short &pi) __asm__("FUN_087e00dc");
    virtual void requestSeekStation(const int &mode) __asm__("FUN_087dc920");
    virtual void requestAutostore(const int &mode) __asm__("FUN_087dcae0");
    virtual void requestSwitchAF(const int &on) __asm__("FUN_087dcbe0");
    virtual void requestSwitchREG(const int &mode) __asm__("FUN_087dcc5c");
    virtual void requestSwitchLinkingDeviceUsage(const int &usage) __asm__("FUN_087dcd30");
    virtual void ctrlSlot14();
    virtual void requestSelectStationHD(const int &frequency, const int &subChannel, const unsigned short &pi)
        __asm__("FUN_087dd5c0");
    virtual void requestSetModeHD(const int &mode) __asm__("FUN_087dd6e4");
    virtual void requestSetTestMode(const int &mode) __asm__("FUN_087dcdf8");
    virtual void requestSetTestModeIndex(const unsigned char &index) __asm__("FUN_087dcfa0");
    virtual void requestSwitchBackgroundTuner(const int &mode) __asm__("FUN_087dd004");
    virtual void requestSetTunerFrequency(const int &frequency, const unsigned char &tuner) __asm__("FUN_087dd158");
    virtual void requestSetRegionCode(const int &region) __asm__("FUN_087dd1dc");
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
        __asm__("FUN_087df858");
    virtual void requestAbortAnnouncement(const int &announcement) __asm__("FUN_087dd434");
    virtual void requestSwitchAnnouncement(const unsigned char &mask) __asm__("FUN_087dd4c0");
    virtual void requestSetBlendingData(const SBlendingData &data) __asm__("FUN_087dd784");
    virtual void ctrlSlot26();
    virtual void requestSetHDCalibration(const int &on) __asm__("FUN_087dd8d4");
    virtual void requestHDMeasurementsReset() __asm__("FUN_087dd970");
    virtual void requestSetHDBERSwitch(const int &on) __asm__("FUN_087dd9e0");
    virtual void ctrlSlot30();
    virtual void ctrlSlot31();
    virtual void ctrlSlot32();
    virtual void requestLoadGeneralData() __asm__("FUN_087dd570");
    virtual void processTunerEvent(const CHBUpdateEvent &event) __asm__("FUN_087e33a8");
    virtual void processEngineeringEvent(const CHBUpdateEvent &event) __asm__("FUN_087dea58");
    virtual void processHDTunerEvent(const CHBUpdateEvent &event) __asm__("FUN_087ddea0");
    virtual void processHDEngineeringEvent(const CHBUpdateEvent &event) __asm__("FUN_087ddfb8");

    const char *getWavebandName(int waveband) __asm__("FUN_087dc474");
    int toDeviceWaveband(int waveband) __asm__("FUN_087dc598");
    int checkWaveband(int frequency, unsigned short pi) __asm__("FUN_087dfad4");
    void checkReceivedStation(int frequency, unsigned short pi) __asm__("FUN_087dfbe4");
    void storeRequestedStation(int frequency, unsigned short pi) __asm__("FUN_087dc6b8");
    void clearRequestedStation() __asm__("FUN_087dc4c0");
    void sendSelectStationResponse(int status) __asm__("FUN_087dc4ec");
    void sendSeekStationResponse(int status) __asm__("FUN_087dc6fc");
    int isTrafficName(const CHBString &name, const int &hd) __asm__("FUN_087deb08");
    void convertStation(const SDeviceStation &device, SStation &station, int waveband) __asm__("FUN_087deb98");
    const char *stationToString(const SStation &station) __asm__("FUN_087dec50");
    int replaceStationName(unsigned short pi, SStation &station) __asm__("FUN_087e03e0");
    void printDebugHelp() __asm__("FUN_087dd28c");
    void printStationList() __asm__("FUN_087df7bc");
    void printStationList(int waveband) __asm__("FUN_087df6ec");
    int handleActiveHDStation() __asm__("FUN_087e0640");
    void handleAdditionalStationInfoHD() __asm__("FUN_087ddb34");
    void handleSelectStationHDResult(int error) __asm__("FUN_087e0984");

    void processStatus(const SLogDevInfoEvent &event) __asm__("FUN_087e17e8");
    void processResult(const SLogDevInfoEvent &event) __asm__("FUN_087dc310");
    void processError(const SLogDevInfoEvent &event) __asm__("FUN_087ddac4");
    void processMethodResult(const SLogDevInfoEvent &event) __asm__("FUN_087e0a8c");
    void storeStationLists() __asm__("FUN_087e1534");
    void responseLoadData(const signed char &key, const CInterfaceVersion &version, const CHBBinData &data)
        __asm__("FUN_087e2a30");

    void processOccupationState() __asm__("FUN_087dc264");
    void processSeekProcessing() __asm__("FUN_087dc7a8");
    void processAutostoreProcessing() __asm__("FUN_087dff74");
    void processAFStatus() __asm__("FUN_087ddfe4");
    void processREGStatus() __asm__("FUN_087de016");
    void processRadioText() __asm__("FUN_087de090");
    void processEngineeringActive() __asm__("FUN_087de15c");
    void processAnnouncementStatus() __asm__("FUN_087de204");
    void processSwitchAnnouncementStatus() __asm__("FUN_087de2ac");
    void processAnnouncementSwitch() __asm__("FUN_087de338");
    void processTPStatus() __asm__("FUN_087de394");
    void processTestData() __asm__("FUN_087de418");
    void processStatusTunerFrequency() __asm__("FUN_087de69c");
    void processStatusFieldStrength() __asm__("FUN_087de7f8");
    void processStatusRegionCode() __asm__("FUN_087de95c");
    void processDeviceState() __asm__("FUN_087dfd50");
    void processActiveStation() __asm__("FUN_087e0458");
    void processFMStationList() __asm__("FUN_087e2db0");
    void processAMStationList() __asm__("FUN_087e24b4");
    void processWavebandInfo() __asm__("FUN_087e31e4");

private:
    int isStationRequested() const { return m_requestedFrequency != 0 || m_requestedPi != 0; }
    static int isIndexedTestMode(int mode) { return mode == 2 || mode == 5; }
    static int isPlainTestMode(int mode) { return mode != 2 && mode != 5; }
    static CPersistencyClient *persistencyClient(CAMFMTunerPresCtrl *ctrl) { return ctrl; }
    static int isRetried(int counter, int waveband, int requested) { return counter != 0 && waveband == requested; }
    static int hasBecomeReady(int oldReady, int ready) { return oldReady == 0 && ready == 1; }
    static int isAutostoreIdle(int state) { return state == 4 || state == 0; }
    static int isAutostoreRunning(int state) { return state == 2 || state == 3; }

    CSGAMFMTunerProxy *m_tuner;
    CSGAMFMTunerEngineeringProxy *m_engineering;
    CSGPersistencyProxy *m_persistency;
    const char *m_persistencyName;
    int m_deviceReady;
    CFollowingMaster *m_followingMaster;
    int m_followingMasterConnected;
    int m_followingMasterActive;
    int m_linkingDevice;
    unsigned char m_fmListLocked;
    unsigned short m_currentPi;
    int m_currentWaveband;
    int m_requestedFrequency;
    unsigned short m_requestedPi;
    int m_requestedFrequencyHD;
    unsigned short m_requestedPiHD;
    int m_requestedSubChannel;
    int m_lastFrequencyHD;
    unsigned char m_lastSubChannel;
    unsigned char m_retryCounter;
    CHBTimer *m_retryTimer;
    int m_requestedWaveband;
    int m_linkingDeviceUsage;
    int m_fmListLoaded;
    int m_mwListLoaded;
    int m_lwListLoaded;
    int m_fmListStored;
    int m_mwListStored;
    int m_lwListStored;
    int m_fmListReceived;
    int m_mwListReceived;
    int m_lwListReceived;
    int m_stationHDActive;
    int m_sendStationHD;
    int m_sendStationInfoHD;
    int m_stationHDDone;
    int m_seekDone;
    CHBTimer *m_restartTimer;
    unsigned char m_testModeIndex;
    int m_testMode;
    int m_engineeringActive;
    CHBTimer *m_diagTimer;
    int m_diagPollingStatus;
    CHBTimer *m_seekTimer;
    int m_seekState;
    int m_seekMode;
    CHBTimer *m_autostoreTimer;
    int m_autostoreState;
    CHBTimer *m_selectHDTimer;
    CHDTunerDevice *m_hdDevice;
    CSGHDTunerProxy *m_hdTuner;
    CSGHDTunerEngineeringProxy *m_hdEngineering;
};

#endif
