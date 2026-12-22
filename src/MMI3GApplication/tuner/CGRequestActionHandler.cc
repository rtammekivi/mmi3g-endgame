/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12STuneStationC1Ev=0x08445f9c _ZN12STuneStationD1Ev=0x08445fcc _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CHBTrace.h"
#include "CGAMFMTunerDevice.h"

extern const CHBTraceInfo traceAbortRequest __asm__("d_09cd8f20");
extern const CHBTraceInfo traceProcessRequest __asm__("d_09cd8f14");
extern const CHBTraceInfo traceCheckForInactivation __asm__("d_09cd8f08");
extern const char msgNoExclusiveAction[] __asm__("s_094929c4");
extern const char fileRequestActionHandler[] __asm__("s_094929e4");
extern const char msgUnknownRequest[] __asm__("s_09492a00");
extern const char msgIdleSwitch[] __asm__("s_09492a2c");

void hbCheckFailed(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

struct STunerRequest {
    int m_id;
    int m_value;
    int m_param;
    unsigned char m_program;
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
        m_device->exclusive().tune(station, m_device->configuration().features().band());
        if (m_device->isSameStation(station)) {
            if (m_device->configuration().features().band())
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
    if (m_device->configuration().isActive() && m_device->configuration().isInactive()) {
        bool idle = m_device->isAudioIdle() && m_device->m_waveband;
        bool noSource = *m_device->m_audioState == 0 && sources == 0;
        if (idle && noSource) {
            trace.info(msgIdleSwitch);
            m_device->exclusive().switchWaveband(m_device->waveband(), 0, STuneStation());
        }
    }
}
