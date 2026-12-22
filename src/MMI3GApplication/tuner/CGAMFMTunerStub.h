#ifndef CGAMFMTUNERSTUB_H
#define CGAMFMTUNERSTUB_H

#pragma interface
#include "CHBString.h"
#include "CAMFMTunerFblock.h"
#include "CGAMFMTunerDevice.h"

class CAMFMTunerStation {
public:
    CAMFMTunerStation();
    ~CAMFMTunerStation();
    void set(int frequency, int pi, const CHBString &name, unsigned char quality, int trafficProgram,
             int trafficAnnouncement, int hd, int program, int programType, int regional, int dynamic)
        __asm__("FUN_08360110");
    void set(int frequency, int pi, const char *name, unsigned char quality, int trafficProgram, int trafficAnnouncement,
             int hd, int program, int programType, int regional, int dynamic) __asm__("FUN_08f6cf90");
    int frequency() const { return m_frequency; }
    int pi() const { return m_pi; }
    const CHBString &name() const { return m_name; }
    int dynamic() const { return m_dynamic; }

    int m_frequency;
    int m_pi;
    int m_program;
    int m_programType;
    int m_16;
    CHBString m_name;
    unsigned char m_quality;
    int m_trafficProgram;
    int m_trafficAnnouncement;
    int m_hd;
    int m_regional;
    int m_dynamic;
};

class CAMFMTunerStationList {
public:
    void clear() __asm__("FUN_08360928");
    void append(const CAMFMTunerStation &station) __asm__("FUN_08360ad0");

    int m_0[18];
};

class CAMFMTunerWavebandStations {
public:
    void clear() __asm__("FUN_08360928");
    void append(const CAMFMTunerStation &station) __asm__("FUN_08360ad0");

    int m_0[15];
};

class CAMFMTunerStationsAM : public CAMFMTunerWavebandStations {
public:
    int m_waveband;
};

struct CLastStations {
    STuneStation m_fm;
    int m_frequencySW;
    int m_frequencyMW;
    int m_frequencyLW;
};

class CGAMFMTunerStub {
public:
    virtual ~CGAMFMTunerStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void updateSeek(const int &active);
    virtual void responseAutostore(const int &result);
    void notifyAttribute(unsigned id) __asm__("FUN_08446a6c");
    void updateActiveStation() __asm__("FUN_08364828");
    void updateStations() __asm__("FUN_08364dec");
    const int &waveband() const { return m_waveband; }
    const int &isScanning() const { return m_scanning; }
    CLastStations &lastStations() { return m_lastStations; }
    CAMFMTunerStation &activeStation() { return m_activeStation; }
    CAMFMTunerStationList &autostoreStations() { return m_autostoreStations; }
    CAMFMTunerWavebandStations &stationsFM() { return m_stationsFM; }
    CAMFMTunerStationsAM &stationsAM() { return m_stationsAM; }

    char m_4[104];
    int m_waveband;
    CAMFMTunerStation m_activeStation;
    int m_scanning;
    int m_164;
    CAMFMTunerStationList m_autostoreStations;
    CAMFMTunerWavebandStations m_stationsFM;
    CAMFMTunerStationsAM m_stationsAM;
    CLastStations m_lastStations;
    char m_384[252];
    CGAMFMTunerDevice *m_device;
};

#endif
