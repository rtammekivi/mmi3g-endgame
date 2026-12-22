/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMasterActionHandler.h"

extern const CHBTraceInfo traceReset __asm__("d_09cd9048");
extern const CHBTraceInfo traceRegisterSources __asm__("d_09cd903c");
extern const char msgNotReady[] __asm__("s_094936d8");
extern const char msgSyslogNotReady[] __asm__("s_094936f4");
extern const char msgRegisterSources[] __asm__("s_09493708");
extern const char msgFM[] __asm__("s_0949373c");
extern const char msgTA[] __asm__("s_09493740");
extern const char msgPTY31[] __asm__("s_09493744");
extern const char msgSW[] __asm__("s_0949374c");
extern const char msgMW[] __asm__("s_09493750");
extern const char msgLW[] __asm__("s_09493754");
extern const char msgWB[] __asm__("s_09493758");

void hbSyslog(int module, int level, const char *fmt, ...) __asm__("FUN_08082e60");
unsigned char amfmTunerFblock() __asm__("FUN_084ec82c");

enum { NO_SOURCE = -2, NO_FREQUENCY = -1 };

void CGMasterActionHandler::reset()
{
    CHBTrace trace(&traceReset);
    trace.info(msgNotReady);
    hbSyslog(0, 5, msgSyslogNotReady);
    m_stub->responseDeviceState(0);
    m_device->resetSessions();
    m_device->removeSession(0);
    m_fblock->function67()->clear();
    m_fblock->antenna()->clear();
    m_fblock->testDataList()->clear();
    m_fblock->announcement()->clear();
    m_fblock->function49()->clear();
    m_fblock->hdMode()->clear();
    m_fblock->hdProgram()->clear();
    m_fblock->hdStatusDualTuner()->clear();
    m_fblock->presetFrequenciesHD()->clear();
    m_fblock->hdTextDualTuner()->clear();
    m_fblock->hdStationSelect()->clear();
    m_fblock->presetFrequencies()->clear();
    m_fblock->function4()->clear();
    m_fblock->function40()->clear();
    m_fblock->autostoreListKHz()->clear();
    m_fblock->availableStations()->clear();
    m_fblock->function17()->clear();
    m_fblock->function18()->clear();
    m_fblock->seek()->clear();
    m_fblock->antennaDiagnostics()->clear();
    m_fblock->stationInfo()->clear();
    m_fblock->autostoreList()->clear();
    m_fblock->function44()->clear();
    m_fblock->antennaTest()->clear();
    m_fblock->waveband()->clear();
    m_fblock->function10()->clear();
    m_fblock->function55()->clear();
    m_fblock->function58()->clear();
    m_fblock->function53()->clear();
    m_fblock->function54()->clear();
    m_fblock->function57()->clear();
    m_fblock->backgroundTuner()->clear();
    m_fblock->diversityMode()->clear();
    m_fblock->diversity()->clear();
    m_fblock->stationList()->clear();
    m_fblock->stationListDualTuner()->clear();
    m_fblock->function43()->clear();
    m_fblock->function19()->clear();
    m_fblock->function51()->clear();
    m_fblock->hdTest()->clear();
    m_fblock->activeStationHD()->clear();
    m_fblock->availabilityHD()->clear();
    m_fblock->hdData()->clear();
    m_fblock->function34()->clear();
    m_fblock->trafficAnnouncement()->clear();
    m_fblock->backgroundList()->clear();
    m_fblock->function14()->clear();
    m_fblock->function7()->clear();
    m_fblock->function8()->clear();
    m_fblock->seekThresholds()->clear();
    m_fblock->function56()->clear();
    m_fblock->function11()->clear();
    m_fblock->programType31()->clear();
    m_fblock->testData()->clear();
    m_fblock->function22()->clear();
    m_fblock->function20()->clear();
    m_fblock->function6()->clear();
    m_fblock->function70()->clear();
}

void CGMasterActionHandler::registerSources()
{
    CHBTrace trace(&traceRegisterSources);
    trace.info(msgRegisterSources);
    CAudioManagementProxy *audio = m_device->m_audio;
    unsigned char fblockId = amfmTunerFblock();
    unsigned char instanceId = m_fblock->m_instance;
    const unsigned char &fblock = fblockId;
    const unsigned char &instance = instanceId;
    int idFM = m_device->configuration().m_sourceFM;
    const int &sourceFM = idFM;
    int idSW = m_device->configuration().m_sourceSW;
    const int &sourceSW = idSW;
    int idMW = m_device->configuration().m_sourceMW;
    const int &sourceMW = idMW;
    int idLW = m_device->configuration().m_sourceLW;
    const int &sourceLW = idLW;
    int idWB = m_device->configuration().m_sourceWB;
    const int &sourceWB = idWB;
    if (sourceFM != NO_SOURCE && m_stub->m_wavebands[0].m_available) {
        trace.info(msgFM);
        audio->registerStereoSource(sourceFM, fblock, instance);
        int sourceTA = m_device->configuration().m_sourceTA;
        if (sourceTA != NO_SOURCE) {
            trace.info(msgTA);
            audio->registerStereoSource(sourceTA, fblock, instance);
            audio->registerStereoSource(63, fblock, instance);
        }
        int sourcePTY31 = m_device->configuration().pty31Source();
        if (sourcePTY31 != NO_SOURCE && sourcePTY31 != sourceTA && m_device->configuration().hasPTY31()) {
            trace.info(msgPTY31);
            audio->registerStereoSource(sourcePTY31, fblock, instance);
        }
    }
    if (sourceSW != NO_SOURCE && m_stub->m_wavebands[1].m_available) {
        trace.info(msgSW);
        audio->registerStereoSource(sourceSW, fblock, instance);
    }
    if (sourceMW != NO_SOURCE && m_stub->m_wavebands[2].m_available) {
        trace.info(msgMW);
        audio->registerStereoSource(sourceMW, fblock, instance);
    }
    if (sourceLW != NO_SOURCE && m_stub->m_wavebands[3].m_available) {
        trace.info(msgLW);
        audio->registerStereoSource(sourceLW, fblock, instance);
    }
    if (sourceWB != NO_SOURCE && m_stub->m_wavebands[4].m_available) {
        trace.info(msgWB);
        audio->registerStereoSource(sourceWB, fblock, instance);
    }
}

void CGMasterActionHandler::setNotifications()
{
    m_fblock->waveband()->setNotification();
    m_fblock->stationInfo()->setNotification();
    m_fblock->seek()->setNotification();
    m_fblock->function6()->setNotification();
    m_fblock->function7()->setNotification();
    m_fblock->function8()->setNotification();
    m_fblock->function11()->setNotification();
    m_fblock->programType31()->setNotification();
    int listType = m_device->configuration().stationListType();
    if (listType == 1) {
        m_fblock->function43()->setNotification();
    } else if (listType == 2) {
        m_fblock->stationUpdateList()->setNotification();
    } else if (listType == 3) {
        m_fblock->function43()->setNotification();
        m_fblock->stationUpdateList()->setNotification();
    }
    if (m_device->configuration().stationListType() != 2)
        m_fblock->stationList()->setNotification();
    if (m_device->configuration().hasPTY31())
        m_fblock->trafficAnnouncement()->setNotification();
    if (m_device->configuration().hasBackgroundList()) {
        m_fblock->backgroundList()->selectAll();
        m_fblock->backgroundList()->sendRequest(1);
    }
    if (m_device->configuration().features().stationText())
        m_fblock->function56()->setNotification();
    if (m_device->configuration().features().radioText())
        m_fblock->function20()->setNotification();
    if (m_device->configuration().features().programText())
        m_fblock->function19()->setNotification();
    if (m_device->configuration().features().autostoreList()) {
        m_fblock->function44()->setNotification();
        m_fblock->autostoreList()->setNotification();
    }
    if (m_device->configuration().features().serviceFollowing())
        m_fblock->function14()->setNotification();
    if (m_device->configuration().features().isHD()) {
        m_fblock->function34()->setNotification();
        m_fblock->activeStationHD()->setNotification();
    }
    if (m_device->configuration().hardware().tunerMode())
        m_fblock->function22()->setNotification();
    if (m_device->configuration().features().autostoreKHz())
        m_fblock->autostoreListKHz()->setNotification();
    if (m_device->configuration().features().availableStations())
        m_fblock->availableStations()->setNotification();
    if (m_device->configuration().hardware().registrationState())
        m_fblock->function70()->setNotification();
    if (m_device->configuration().hardware().frequencyRequest()) {
        m_fblock->frequencyRequest()->setPosition(0);
        m_fblock->frequencyRequest()->setCount(2);
        m_fblock->frequencyRequest()->selectAll();
        m_fblock->frequencyRequest()->send();
    }
    m_fblock->presetFrequencies()->selectAll();
    m_fblock->presetFrequencies()->send();
}

void CGMasterActionHandler::sendPresetFrequencies()
{
    int frequencyFM = m_device->lastFrequencyFM() == NO_FREQUENCY ? m_stub->m_wavebands[0].m_startFrequency : m_device->lastFrequencyFM();
    int frequencySW = m_device->lastFrequencySW() == NO_FREQUENCY ? m_stub->m_wavebands[1].m_startFrequency : m_device->lastFrequencySW();
    int frequencyMW = m_device->lastFrequencyMW() == NO_FREQUENCY ? m_stub->m_wavebands[2].m_startFrequency : m_device->lastFrequencyMW();
    int frequencyLW = m_device->lastFrequencyLW() == NO_FREQUENCY ? m_stub->m_wavebands[3].m_startFrequency : m_device->lastFrequencyLW();
    if (m_device->configuration().isDualTuner() && m_device->configuration().features().isHD()) {
        m_fblock->presetFrequenciesHD()->setFM(frequencyFM * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequenciesHD()->setSW(frequencySW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequenciesHD()->setMW(frequencyMW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequenciesHD()->setLW(frequencyLW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequenciesHD()->setFMProgram(0);
        m_fblock->presetFrequenciesHD()->setAMProgram(0);
        m_fblock->presetFrequenciesHD()->selectAll();
        m_fblock->presetFrequenciesHD()->send();
    } else {
        m_fblock->presetFrequencies()->setFM(frequencyFM * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequencies()->setSW(frequencySW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequencies()->setMW(frequencyMW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequencies()->setLW(frequencyLW * m_device->configuration().features().frequencyFactor());
        m_fblock->presetFrequencies()->selectAll();
        m_fblock->presetFrequencies()->send();
    }
}
