/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12STuneStationC1Ev=0x08445f9c _ZN12STuneStationD1Ev=0x08445fcc _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAbortRequest __asm__("d_09cd8f20");
extern const CHBTraceInfo traceProcessRequest __asm__("d_09cd8f14");
extern const CHBTraceInfo traceCheckForInactivation __asm__("d_09cd8f08");
extern const char msgNoExclusiveAction[] __asm__("s_094929c4");
extern const char fileRequestActionHandler[] __asm__("s_094929e4");
extern const char msgUnknownRequest[] __asm__("s_09492a00");
extern const char msgIdleSwitch[] __asm__("s_09492a2c");

void hbCheckFailed(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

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

struct STunerRequest {
    int m_id;
    int m_value;
    int m_param;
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

    char m_0[156];
    STuneStation m_station;
};

class CGMasterFSM {
public:
    void restart() __asm__("FUN_08364828");
};

class CGTunerStatus {
public:
    int band() const { return m_band; }

    char m_0[44];
    int m_band;
};

class CGTunerState {
public:
    int isActive() const { return m_active; }
    int isInactive() const { return m_inactive; }
    const CGTunerStatus &status() const { return m_status; }

    char m_0[40];
    int m_active;
    char m_44[144];
    CGTunerStatus m_status;
    char m_236[8];
    int m_inactive;
};

class CGAMFMTunerDevice {
public:
    int isSameStation(const STuneStation &station) __asm__("FUN_08347f2c");
    int stepDirection(const int &steps) __asm__("FUN_08347e04");
    void storeStation() __asm__("FUN_0834685c");
    int isStationOf(const int &band, const int &frequency) __asm__("FUN_083466fc");
    int isAudioIdle() __asm__("FUN_08348d60");
    const CGTunerState &state() const { return m_state; }
    CGExclusiveFSM &exclusive() { return m_exclusive; }
    int waveband() const { return m_waveband; }
    const STuneStation &lastStation() const { return m_lastStation; }

    char m_0[68];
    CGTunerState m_state;
    char m_316[168];
    CGMasterFSM m_master;
    char m_484[1291];
    int m_1776;
    char m_1780[256];
    CGExclusiveFSM m_exclusive;
    char m_2200[232];
    const int *m_audioState;
    char m_2436[208];
    STuneStation m_lastStation;
    int m_waveband;
};

class CGRequestActionHandler {
public:
    virtual ~CGRequestActionHandler();
    virtual void reset();
    virtual void processStoredRequest(const STunerRequest &request);
    void abortRequestMemorizeData(const STunerRequest &request) __asm__("FUN_08359380");
    void processRequest(const STunerRequest &request) __asm__("FUN_08359458");
    void checkForInactivation(const int &sources) __asm__("FUN_083596dc");

private:
    CGAMFMTunerDevice *m_device;
    int m_exclusiveAction;
};

void CGRequestActionHandler::abortRequestMemorizeData(const STunerRequest &request)
{
    CHBTrace trace(&traceAbortRequest);
    switch (m_exclusiveAction) {
    case 4:
        m_device->exclusive().abortSeek();
        break;
    case 6:
        m_device->exclusive().abortAutostore();
        break;
    case 9:
        m_device->exclusive().abortTune();
        break;
    default:
        trace.error(msgNoExclusiveAction);
        break;
    }
    processStoredRequest(request);
}

void CGRequestActionHandler::processRequest(const STunerRequest &request)
{
    CHBTrace trace(&traceProcessRequest);
    switch (request.m_id) {
    case 0:
        m_device->exclusive().step(request.m_value);
        break;
    case 1: {
        STuneStation station;
        station.m_frequency = request.m_value;
        station.m_pi = request.m_param;
        m_device->exclusive().setStation(station);
        m_device->exclusive().tune(station, m_device->state().status().band());
        if (m_device->isSameStation(station)) {
            if (m_device->state().status().band())
                m_device->m_master.restart();
            else
                m_device->exclusive().finishTune();
        }
        break;
    }
    case 2:
        m_device->exclusive().step(m_device->stepDirection(-request.m_value));
        break;
    case 3:
        m_device->exclusive().step(m_device->stepDirection(request.m_value));
        break;
    case 4:
        m_device->exclusive().startAutostore();
        break;
    case 5:
        if (m_device->isSameStation(m_device->lastStation()))
            m_device->storeStation();
        if (m_device->isStationOf(request.m_value, int(m_device->lastStation().m_frequency)))
            m_device->exclusive().switchWaveband(m_device->waveband(), request.m_value, m_device->lastStation());
        else
            m_device->exclusive().switchWaveband(m_device->waveband(), request.m_value, STuneStation());
        break;
    case 6:
        if (request.m_value != 3 && request.m_value != 4)
            m_device->m_1776 = request.m_param;
        m_device->exclusive().seek(request.m_value);
        break;
    case 9: {
        SStationHD station;
        station.m_frequency = request.m_value;
        station.m_pi = request.m_param;
        station.m_program = request.m_program;
        m_device->exclusive().tuneHD(station);
        break;
    }
    default:
        hbCheckFailed(216, fileRequestActionHandler, msgUnknownRequest);
        break;
    }
}

void CGRequestActionHandler::checkForInactivation(const int &sources)
{
    CHBTrace trace(&traceCheckForInactivation);
    if (m_device->state().isActive() && m_device->state().isInactive()) {
        bool idle = m_device->isAudioIdle() && m_device->m_waveband;
        bool noSource = *m_device->m_audioState == 0 && sources == 0;
        if (idle && noSource) {
            trace.info(msgIdleSwitch);
            m_device->exclusive().switchWaveband(m_device->waveband(), 0, STuneStation());
        }
    }
}
