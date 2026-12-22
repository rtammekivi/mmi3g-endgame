#ifndef CGAMFMTUNERDEVICE_H
#define CGAMFMTUNERDEVICE_H

#pragma interface

class CAMFMTunerFblock;

class CAudioManagementProxy {
public:
    void registerSource(const int &source, unsigned char fblock, unsigned char instance, int channels)
        __asm__("FUN_08390948");
    void registerStereoSource(const int &source, const unsigned char &fblock, const unsigned char &instance)
    {
        registerSource(source, fblock, instance, 1);
    }
    void makeAudible(const int &source, const int &sink) __asm__("FUN_08390b34");
};

struct STuneStation {
    STuneStation() __asm__("_ZN12STuneStationC1Ev");
    ~STuneStation() __asm__("_ZN12STuneStationD1Ev");
    STuneStation &operator=(const STuneStation &station) __asm__("FUN_08445fb0");

    int m_frequency;
    int m_pi;
};

struct SStationHD {
    SStationHD() __asm__("_ZN10SStationHDC1Ev");
    ~SStationHD() __asm__("_ZN10SStationHDD1Ev");

    int m_frequency;
    int m_pi;
    unsigned char m_program;
};

class CGExclusiveFSM {
public:
    void abortSeek() __asm__("FUN_083541b8");
    void abortAutostore() __asm__("FUN_083544dc");
    void abortTune() __asm__("FUN_08352328");
    void step(const int &direction) __asm__("FUN_083524a8");
    void tune(const STuneStation &station, const int &band) __asm__("FUN_08353c64");
    void finishTune() __asm__("FUN_08352840");
    void startAutostore() __asm__("FUN_08354370");
    void switchWaveband(const int &from, const int &to, const STuneStation &station) __asm__("FUN_083547d0");
    void seek(const int &mode) __asm__("FUN_08354628");
    void tuneHD(const SStationHD &station) __asm__("FUN_08354038");

    void setStation(const STuneStation &station) { m_station = station; }
    void setWaveband(const int &waveband) { m_waveband = waveband; }
    void setSwitchStation(const STuneStation &station) { m_switchStation = station; }

    const int &waveband() const { return m_waveband; }

    char m_0[136];
    int m_waveband;
    STuneStation m_switchStation;
    char m_148[8];
    STuneStation m_station;
};

struct SExclusiveRequest {
    int m_type;
    int m_4[3];
};

class CGMasterFSM {
public:
    void restart() __asm__("FUN_08364828");
};

class CGTunerFeatures {
public:
    int stationText() const { return m_stationText; }
    int radioText() const { return m_radioText; }
    int programText() const { return m_programText; }
    int frequencyFactor() const { return m_frequencyFactor; }
    int autostoreKHz() const { return m_autostoreKHz; }
    int autostoreList() const { return m_autostoreList; }
    int availableStations() const { return m_availableStations; }
    unsigned frequencyDivisor() const { return m_frequencyDivisor; }
    int keepWaveband() const { return m_keepWaveband; }
    int band() const { return m_band; }
    int serviceFollowing() const { return m_serviceFollowing; }
    int isHD() const { return m_hd; }

    int m_stationText;
    int m_radioText;
    int m_programText;
    int m_frequencyFactor;
    int m_16;
    int m_frequencyDivisor;
    int m_autostoreKHz;
    int m_autostoreList;
    int m_32;
    int m_availableStations;
    int m_40;
    int m_band;
    int m_keepWaveband;
    int m_serviceFollowing;
    int m_inactive;
    int m_hd;
};

class CGTunerHardware {
public:
    int tunerMode() const { return m_tunerMode; }
    int frequencyRequest() const { return m_frequencyRequest; }
    int registrationState() const { return m_registrationState; }

    int m_tunerMode;
    int m_frequencyRequest;
    int m_hd;
    int m_dualTuner;
    int m_registrationState;
};

class CGTunerConfiguration {
public:
    int isActive() const { return m_active; }
    int sourceFM() const { return m_sourceFM; }
    int sourceSW() const { return m_sourceSW; }
    int sourceMW() const { return m_sourceMW; }
    int sourceLW() const { return m_sourceLW; }
    int sourceWB() const { return m_sourceWB; }
    int isInactive() const { return m_features.m_inactive; }
    int stationListType() const { return m_stationListType; }
    int hasPTY31() const { return m_pty31; }
    int hasBackgroundList() const { return m_backgroundList; }
    int isDualTuner() const { return m_hardware.m_dualTuner; }
    int pty31Source() const __asm__("FUN_0834ba1a");
    const CGTunerFeatures &features() const { return m_features; }
    const CGTunerHardware &hardware() const { return m_hardware; }

    int m_0[2];
    int m_sourceFM;
    int m_sourceSW;
    int m_sourceMW;
    int m_sourceLW;
    int m_sourceWB;
    int m_sourceTA;
    int m_32[2];
    int m_active;
    int m_stationListType;
    int m_48[32];
    int m_pty31;
    int m_backgroundList;
    int m_184;
    CGTunerFeatures m_features;
    CGTunerHardware m_hardware;
};

class CGAMFMTunerDeviceBase {
public:
    char m_0[68];
};

class CGAMFMTunerDevice : public CGAMFMTunerDeviceBase, public CGTunerConfiguration {
public:
    int isSameStation(const STuneStation &station) __asm__("FUN_08347f2c");
    int stepDirection(const int &steps) __asm__("FUN_08347e04");
    void storeStation() __asm__("FUN_0834685c");
    int isStationOf(const int &band, const int &frequency) __asm__("FUN_083466fc");
    void resetSessions() __asm__("FUN_08347c24");
    void removeSession(const unsigned short &function) __asm__("FUN_08349d0c");
    unsigned short findSession(const unsigned short &function) __asm__("FUN_08349b84");
    void addSession(const unsigned short &function, const unsigned short &session) __asm__("FUN_08349c00");
    int wavebandOf(const int &frequency) __asm__("FUN_08346cd0");
    int isAudioIdle() __asm__("FUN_08348d60");
    const int &lastFrequencyFM() const { return m_frequencyFM; }
    const int &lastFrequencySW() const { return m_frequencySW; }
    const int &lastFrequencyMW() const { return m_frequencyMW; }
    const int &lastFrequencyLW() const { return m_frequencyLW; }
    const CGTunerConfiguration &configuration() const { return *this; }
    CAudioManagementProxy *audio() const { return m_audio; }
    CGExclusiveFSM &exclusive() { return m_exclusive; }
    int waveband() const { return m_waveband; }
    void setWaveband(int waveband) { m_waveband = waveband; }
    void setExclusiveRequest(const SExclusiveRequest &request) { m_exclusiveRequest = request; }
    const STuneStation &lastStation() const { return m_lastStation; }

    char m_340[144];
    CGMasterFSM m_master;
    char m_485[1099];
    CAMFMTunerFblock *m_fblock;
    char m_1588[32];
    CAudioManagementProxy *m_audio;
    char m_1624[152];
    int m_1776;
    char m_1780[256];
    CGExclusiveFSM m_exclusive;
    char m_2200[188];
    SExclusiveRequest m_exclusiveRequest;
    char m_2404[28];
    const int *m_audioState;
    char m_2436[124];
    int m_frequencyFM;
    int m_frequencySW;
    int m_frequencyMW;
    int m_frequencyLW;
    int m_2576[17];
    STuneStation m_lastStation;
    int m_waveband;
};

#endif
