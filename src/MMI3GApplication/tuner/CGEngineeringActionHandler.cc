/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc _ZN14CAntennaValuesC1Ev=0x0835cd10 _ZN14CAntennaValuesD1Ev=0x0835cd58 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CAntennaParameterC1Ei=0x0809c80c _ZN17CAntennaParameterD1Ev=0x0809cfb4 _ZN11CHDTestModeC1Ev=0x08f6c40c */
#include "CGEngineeringActionHandler.h"

extern "C" void *memset(void *data, int value, unsigned size);

extern const CHBTraceInfo traceSetNotifications __asm__("d_09cd8f9c");
extern const CHBTraceInfo traceClearNotifications __asm__("d_09cd8f90");
extern const CHBTraceInfo traceResetStates __asm__("d_09cd8f60");
extern const CHBTraceInfo traceSendAntenna __asm__("d_09cd8f84");
extern const CHBTraceInfo traceSendDiversityMode __asm__("d_09cd8f78");
extern const CHBTraceInfo traceSendSeekThresholds __asm__("d_09cd8f48");
extern const CHBTraceInfo traceFinishAntennaDiagnostics __asm__("d_09cd8f30");
extern const CHBTraceInfo traceUpdateTestData __asm__("d_09cd8f54");

extern const unsigned char noHDNotifications __asm__("d_09492bf0");
extern const char fileEngineeringActionHandler[] __asm__("s_09492bf4");
extern const char msgBusy[] __asm__("s_09492c14");
extern const char msgDirectResponse[] __asm__("s_09492c38");
extern const char msgAntennaMask[] __asm__("s_09492c48");
extern const char msgNotSpecified[] __asm__("s_09492c70");
extern const char msgNotImplemented[] __asm__("s_09492c88");
extern const char msgUnknownDiversityMode[] __asm__("s_09492c9c");
extern const char msgBackgroundRds[] __asm__("s_09492cbc");
extern const char msgScanningAntenna[] __asm__("s_09492cd8");
extern const char msgPhase[] __asm__("s_09492cf4");
extern const char msgTunerNumber[] __asm__("s_09492d24");
extern const char msgEngineeringActive[] __asm__("s_09492dfc");
extern const char msgTestModeX[] __asm__("s_09492e10");

extern const char msgAntennaValue[] __asm__("s_09492eb0");

struct SAntennaSwitches {
    int m_antenna[8];
};

void CGEngineeringActionHandler::setNotifications(const int &backgroundTuner)
{
    CHBTrace trace(&traceSetNotifications);
    if (m_device->configuration().isDualTuner() || m_device->configuration().isHD()) {
        m_stub->responseEngineeringActive(1);
    } else {
        sendBackgroundTuner(backgroundTuner);
        m_fblock->testData()->setNotification();
        m_fblock->antenna()->setNotification();
    }
    setHDNotifications(m_hdNotifications);
}

void CGEngineeringActionHandler::clearNotifications()
{
    CHBTrace trace(&traceClearNotifications);
    if (m_device->configuration().isDualTuner()) {
        if (m_fblock->announcement()->m_on.flag())
            sendAnnouncement(0);
    } else if (!m_device->configuration().isHD()) {
        if (m_fblock->backgroundTuner()->m_on.flag())
            sendBackgroundTuner(0);
        sendTestMode(0, 0);
        m_fblock->testData()->removeNotification();
        m_fblock->antenna()->removeNotification();
        m_fblock->testData()->clear();
        m_fblock->antenna()->clear();
    }
    setHDNotifications(noHDNotifications);
    respondAntenna(0);
    respondRegional(0);
    m_stub->responseEngineeringActive(0);
}

void CGEngineeringActionHandler::resetStates()
{
    CHBTrace trace(&traceResetStates);
    if (!m_device->m_configuration.m_dualTuner) {
        m_fblock->testData()->clear();
        m_fblock->antenna()->clear();
        m_fblock->hdData()->clear();
    }
    respondAntenna(0);
    respondSharx(0);
    respondDiversityMode(0);
    respondLinking(0);
    respondCalibration(0);
    respondRegionCode(0);
    respondRegional(0);
    respondTunerSelection(0);
    respondSeekThresholds(0, 0);
    respondHDCalibration(0);
    respondHDTestMode(0);
    respondHDBlending(0);
    m_stub->responseEngineeringActive(0);
}

static inline int addAntenna(int mask, int antenna, int on)
{
    if (on)
        return mask | antenna;
    return mask;
}

int CGEngineeringActionHandler::desiredAntennas()
{
    int mask = 0;
    mask = addAntenna(mask, 1, m_fblock->antenna()->m_mask.bit(8));
    mask = addAntenna(mask, 2, m_fblock->antenna()->m_mask.bit(9));
    mask = addAntenna(mask, 4, m_fblock->antenna()->m_mask.bit(10));
    mask = addAntenna(mask, 8, m_fblock->antenna()->m_mask.bit(11));
    mask = addAntenna(mask, 16, m_fblock->antenna()->m_mask.bit(12));
    mask = addAntenna(mask, 32, m_fblock->antenna()->m_mask.bit(13));
    mask = addAntenna(mask, 64, m_fblock->antenna()->m_mask.bit(14));
    if (m_fblock->antenna()->m_mask.bit(15)) {
        mask |= 128;
        return (unsigned char)mask;
    }
    return (unsigned char)mask;
}

int CGEngineeringActionHandler::actualAntennas()
{
    int mask = 0;
    mask = addAntenna(mask, 1, m_fblock->antenna()->m_mask.bit(0));
    mask = addAntenna(mask, 2, m_fblock->antenna()->m_mask.bit(1));
    mask = addAntenna(mask, 4, m_fblock->antenna()->m_mask.bit(2));
    mask = addAntenna(mask, 8, m_fblock->antenna()->m_mask.bit(3));
    mask = addAntenna(mask, 16, m_fblock->antenna()->m_mask.bit(4));
    mask = addAntenna(mask, 32, m_fblock->antenna()->m_mask.bit(5));
    mask = addAntenna(mask, 64, m_fblock->antenna()->m_mask.bit(6));
    if (m_fblock->antenna()->m_mask.bit(7)) {
        mask |= 128;
        return (unsigned char)mask;
    }
    return (unsigned char)mask;
}

void CGEngineeringActionHandler::sendAntenna(const int &operation, const unsigned char &mask)
{
    CHBTrace trace(&traceSendAntenna);
    if (operation == 1) {
        if (m_device->m_configuration.m_dualTuner) {
            if (m_device->findSession(0xcb1) == 0xffff) {
                unsigned short session = m_fblock->antennaTest()->createSession();
                m_device->addSession(0xcb1, session);
                m_fblock->antennaTest()->setSwitch(session, mask != 0);
                m_fblock->antennaTest()->selectResult(session);
                m_fblock->antennaTest()->start(session);
            } else {
                trace.warning(msgBusy);
            }
        } else {
            unsigned char desired = desiredAntennas() & mask;
            if (actualAntennas() == desired) {
                trace.info(msgDirectResponse);
                m_stub->responseAntenna(desired);
            } else {
                int on0 = m_fblock->antenna()->m_mask.bit(8);
                m_fblock->antenna()->setActual0(on0);
                int on1 = m_fblock->antenna()->m_mask.bit(9);
                m_fblock->antenna()->setActual1(on1);
                int on2 = m_fblock->antenna()->m_mask.bit(10);
                m_fblock->antenna()->setActual2(on2);
                int on3 = m_fblock->antenna()->m_mask.bit(11);
                m_fblock->antenna()->setActual3(on3);
                int on4 = m_fblock->antenna()->m_mask.bit(12);
                m_fblock->antenna()->setActual4(on4);
                int on5 = m_fblock->antenna()->m_mask.bit(13);
                m_fblock->antenna()->setActual5(on5);
                int on6 = m_fblock->antenna()->m_mask.bit(14);
                m_fblock->antenna()->setActual6(on6);
                int on7 = m_fblock->antenna()->m_mask.bit(15);
                m_fblock->antenna()->setActual7(on7);
                SAntennaSwitches switches;
                memset(&switches, 0, sizeof(switches));
                switches.m_antenna[0] = (desired & 1) != 0;
                switches.m_antenna[1] = (desired & 2) != 0;
                switches.m_antenna[2] = (desired & 4) != 0;
                switches.m_antenna[3] = (desired & 8) != 0;
                switches.m_antenna[4] = (desired & 16) != 0;
                switches.m_antenna[5] = (desired & 32) != 0;
                switches.m_antenna[6] = (desired & 64) != 0;
                switches.m_antenna[7] = (desired & 128) != 0;
                m_fblock->antenna()->setDesired0(switches.m_antenna[0]);
                m_fblock->antenna()->setDesired1(switches.m_antenna[1]);
                m_fblock->antenna()->setDesired2(switches.m_antenna[2]);
                m_fblock->antenna()->setDesired3(switches.m_antenna[3]);
                m_fblock->antenna()->setDesired4(switches.m_antenna[4]);
                m_fblock->antenna()->setDesired5(switches.m_antenna[5]);
                m_fblock->antenna()->setDesired6(switches.m_antenna[6]);
                m_fblock->antenna()->setDesired7(switches.m_antenna[7]);
                trace.info(msgAntennaMask, mask, desired);
                m_fblock->antenna()->send();
            }
        }
    } else if (operation == 0) {
        if (m_device->m_configuration.m_dualTuner) {
            trace.error(msgNotSpecified);
            if (m_stub->antennaRequested())
                respondAntenna(1);
            else
                respondAntenna(0);
        } else {
            m_fblock->antenna()->selectAll();
            m_fblock->antenna()->send();
        }
    } else {
        hbCheckFailed(293, fileEngineeringActionHandler, msgNotImplemented);
    }
}

void CGEngineeringActionHandler::sendDiversityMode(const int &operation, const unsigned char &mode)
{
    CHBTrace trace(&traceSendDiversityMode);
    if (operation == 2) {
        if (m_device->m_configuration.m_dualTuner) {
            if (mode == 4)
                m_fblock->diversity()->setOn(1);
            else if (mode == 5)
                m_fblock->diversity()->setOn(0);
            else
                hbCheckFailed(320, fileEngineeringActionHandler, msgUnknownDiversityMode);
        } else {
            switch (mode) {
            case 1:
                trace.info(msgBackgroundRds);
                m_fblock->diversityMode()->setMode(1);
                break;
            case 2:
                trace.info(msgScanningAntenna);
                m_fblock->diversityMode()->setMode(2);
                break;
            case 3:
                trace.info(msgPhase);
                m_fblock->diversityMode()->setMode(3);
                break;
            default:
                hbCheckFailed(343, fileEngineeringActionHandler, msgUnknownDiversityMode);
                break;
            }
        }
    }
    if (m_device->m_configuration.m_dualTuner) {
        m_fblock->diversity()->selectAll();
        m_fblock->diversity()->send();
    } else {
        m_fblock->diversityMode()->selectAll();
        m_fblock->diversityMode()->send();
    }
}

void CGEngineeringActionHandler::sendSeekThresholds(const int &operation, const SSeekThresholds &thresholds)
{
    CHBTrace trace(&traceSendSeekThresholds);
    if (thresholds.m_tuner > 0) {
        int tuner = thresholds.m_tuner - 1;
        if (operation == 2) {
            m_fblock->seekThresholds()->setFmFieldStrength(tuner, thresholds.m_fmFieldStrength);
            m_fblock->seekThresholds()->setFmMultipath(tuner, thresholds.m_fmMultipath);
            m_fblock->seekThresholds()->setFmNoise(tuner, thresholds.m_fmNoise);
            m_fblock->seekThresholds()->setFmOffset(tuner, thresholds.m_fmOffset);
            m_fblock->seekThresholds()->setAmFieldStrength(tuner, thresholds.m_amFieldStrength);
            m_fblock->seekThresholds()->setAmMultipath(tuner, thresholds.m_amMultipath);
            m_fblock->seekThresholds()->setAmNoise(tuner, thresholds.m_amNoise);
            m_fblock->seekThresholds()->setAmOffset(tuner, thresholds.m_amOffset);
        }
        m_fblock->seekThresholds()->selectFmFieldStrength(tuner);
        m_fblock->seekThresholds()->selectFmMultipath(tuner);
        m_fblock->seekThresholds()->selectFmNoise(tuner);
        m_fblock->seekThresholds()->selectFmOffset(tuner);
        m_fblock->seekThresholds()->selectAmFieldStrength(tuner);
        m_fblock->seekThresholds()->selectAmMultipath(tuner);
        m_fblock->seekThresholds()->selectAmNoise(tuner);
        m_fblock->seekThresholds()->selectAmOffset(tuner);
        m_fblock->seekThresholds()->send();
    } else {
        trace.error(msgTunerNumber, thresholds.m_tuner);
    }
}

void CGEngineeringActionHandler::sendHDTestMode(const int &operation, const int &mode)
{
    if (m_device->m_configuration.m_dualTuner) {
        CHDModeFunction *function = m_fblock->hdMode();
        function->setStation(0);
        function->setProgram(0);
        if (operation == 2) {
            switch (mode) {
            case 1: function->setMode(0); break;
            case 2: function->setMode(1); break;
            case 3: function->setMode(2); break;
            case 4: function->setMode(3); break;
            case 5: function->setMode(4); break;
            case 6: function->setMode(7); break;
            default: respondHDTestMode(0); break;
            }
        }
        function->selectAll();
        function->send();
    } else {
        CHDTestFunction *function = m_fblock->hdTest();
        if (operation == 2) {
            switch (mode) {
            case 1: function->setMode(0); break;
            case 2: function->setMode(1); break;
            case 3: function->setMode(2); break;
            case 4: function->setMode(3); break;
            case 5: function->setMode(4); break;
            case 6: function->setMode(7); break;
            default: respondHDTestMode(0); break;
            }
        }
        function->selectAll();
        function->send();
    }
}

void CGEngineeringActionHandler::updateTestData(const int &list)
{
    CHBTrace trace(&traceUpdateTestData);
    if (isEngineeringActive()) {
        trace.info(msgEngineeringActive);
        m_stub->responseEngineeringActive(1);
    }
    STestData &data = m_stub->m_testData;
    data.m_stream.clear();
    if (list) {
        trace.info(msgTestModeX);
        data.m_mode = 9;
        data.m_tuner = m_testTuner;
        for (int i = 0; i < m_fblock->testDataList()->m_count; i++) {
            data.m_stream << m_fblock->testDataList()->frequency(i);
            data.m_stream << m_fblock->testDataList()->fieldStrength(i);
            data.m_stream << m_fblock->testDataList()->pi(i);
            data.m_stream << m_fblock->testDataList()->name(i);
            data.m_stream << m_fblock->testDataList()->quality(i);
            data.m_stream << m_fblock->testDataList()->offset(i);
            data.m_stream << m_fblock->testDataList()->state(i);
        }
    } else {
        data.m_mode = testMode();
        data.m_tuner = m_fblock->testData()->m_tuner.value();
        data.m_stream = m_fblock->testData()->m_text.text();
    }
    m_stub->notifyAttribute(0xc0000000);
}

void CGEngineeringActionHandler::respondHDTestMode(const int &valid)
{
    CHDTestMode mode;
    if (valid) {
        if (m_device->m_configuration.m_dualTuner) {
            switch (m_fblock->hdMode()->m_mode.value()) {
            case 0: mode.m_value = 1; break;
            case 1: mode.m_value = 2; break;
            case 2: mode.m_value = 3; break;
            case 3: mode.m_value = 4; break;
            case 4: mode.m_value = 5; break;
            case 7: mode.m_value = 6; break;
            }
        } else {
            switch (m_fblock->hdTest()->m_mode.value()) {
            case 0: mode.m_value = 1; break;
            case 1: mode.m_value = 2; break;
            case 2: mode.m_value = 3; break;
            case 3: mode.m_value = 4; break;
            case 4: mode.m_value = 5; break;
            case 7: mode.m_value = 6; break;
            }
        }
    }
    m_hdStub->responseTestMode(mode);
}

void CGEngineeringActionHandler::finishAntennaDiagnostics(const int &valid)
{
    CHBTrace trace(&traceFinishAntennaDiagnostics);
    CAntennaValues values;
    if (valid) {
        int session = m_device->findSession(0xcb3);
        if (session != 0xffff) {
            CHBMessageStream stream(m_fblock->antennaDiagnostics()->result(session));
            CAntennaParameter value(0);
            int more = value.read(&stream, 0);
            while (more) {
                values.append((signed char)value.m_value);
                more = value.read(&stream, 0);
                trace.info(msgAntennaValue, values.count(), values.last());
            }
        }
    } else {
        sendAntennaDiagnostics(1, 0);
    }
    m_device->removeSession(0xcb3);
    m_stub->responseAntennaDiagnostics(values);
}
