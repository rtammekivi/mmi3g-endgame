/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceSwitchBackgroundTuner __asm__("d_09cfac04");
extern const CHBTraceInfo traceStatusTunerFrequency __asm__("d_09cfaa9c");
extern const CHBTraceInfo traceStatusRegionCode __asm__("d_09cfaa90");
extern const CHBTraceInfo traceEngineeringEvent __asm__("d_09cfab68");
extern const char sRequestSwitchBackgroundTunerBACKGROUNDTUNERSWITCHBACKGROUNDSCANONNormalOperation[] __asm__("s_0962c7bc");
extern const char sRequestSwitchBackgroundTunerBACKGROUNDTUNERSWITCHBACKGROUNDSCANOFFDiagMode[] __asm__("s_0962c818");
extern const char sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER1FREQ[] __asm__("s_0962d1d8");
extern const char sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER2FREQ[] __asm__("s_0962d22c");
extern const char sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER3FREQ[] __asm__("s_0962d280");
extern const char sProcessStatusRegionCode[] __asm__("s_0962d3c4");

void CAMFMTunerPresCtrl::requestSetTestMode(const int &mode)
{
    if (m_engineeringActive == 0 && mode != 1) {
        requestSwitchBackgroundTuner(2);
        m_engineering->addClient(0xc0000000, static_cast<CEngineeringClient *>(this));
        m_engineering->addClient(0xc0000001, static_cast<CEngineeringClient *>(this));
        m_engineering->setActive(0);
        m_engineering->switchBackgroundTuner(static_cast<CEngineeringClient *>(this), 3);
    }
    switch (mode) {
    case 1:
        m_testMode = 0;
        break;
    case 2:
        m_testMode = 1;
        break;
    case 3:
        m_testMode = 2;
        break;
    case 4:
        m_testMode = 3;
        break;
    case 5:
        m_testMode = 4;
        break;
    case 6:
        m_testMode = 5;
        break;
    case 7:
        m_testMode = 8;
        break;
    default:
        return;
    }
    if (isPlainTestMode(m_testMode))
        m_testModeIndex = 0;
    m_engineering->setTestMode(m_testMode, m_testModeIndex);
    if (m_testMode == 0) {
        m_engineering->removeClient(0xc0000000, static_cast<CEngineeringClient *>(this));
        m_engineering->removeClient(0xc0000001, static_cast<CEngineeringClient *>(this));
        requestSwitchBackgroundTuner(2);
        m_engineering->switchBackgroundTuner(static_cast<CEngineeringClient *>(this), 3);
        m_engineering->resetTestMode();
        m_engineeringActive = 0;
        setTestMode(1);
    }
}

void CAMFMTunerPresCtrl::requestSetTestModeIndex(const unsigned char &index)
{
    if (m_engineeringActive == 1 && (isIndexedTestMode(m_testMode))) {
        m_testModeIndex = index;
        m_engineering->setTestMode(m_testMode, m_testModeIndex);
    }
}

void CAMFMTunerPresCtrl::requestSwitchBackgroundTuner(const int &mode)
{
    CHBTrace trace(&traceSwitchBackgroundTuner);
    if (mode != 0 && mode != backgroundTuner) {
        m_diagPollingStatus = 0;
        if (mode == 2) {
            trace.info(sRequestSwitchBackgroundTunerBACKGROUNDTUNERSWITCHBACKGROUNDSCANONNormalOperation);
            m_engineering->switchBackgroundTuner(static_cast<CEngineeringClient *>(this), 3);
            m_engineering->resetTestMode();
            m_diagTimer->stop();
            setBackgroundTuner(2);
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->diagData.clear();
            stub->notifyEngineeringChanged(0xc000000d);
        } else {
            trace.info(sRequestSwitchBackgroundTunerBACKGROUNDTUNERSWITCHBACKGROUNDSCANOFFDiagMode);
            requestSetTestMode(1);
            setBackgroundTuner(1);
            m_engineering->setActive(1);
            m_engineering->switchBackgroundTuner(static_cast<CEngineeringClient *>(this), 1);
            m_diagTimer->start(1000, -1);
        }
    }
}

void CAMFMTunerPresCtrl::requestSetTunerFrequency(const int &frequency, const unsigned char &tuner)
{
    CSPHAMFMTunerEngineeringStub *stub = this;
    if (stub->backgroundTuner == 1) {
        m_diagPollingStatus = 0;
        m_diagTimer->start(1000, -1);
        m_engineering->setTunerFrequency(static_cast<CEngineeringClient *>(this), tuner, frequency);
    }
}

void CAMFMTunerPresCtrl::requestSetRegionCode(const int &region)
{
    int deviceRegion = 0;
    switch (region) {
    case 0:
        return;
    case 1:
        deviceRegion = 1;
        break;
    case 2:
        deviceRegion = 2;
        break;
    case 3:
        deviceRegion = 3;
        break;
    case 4:
        deviceRegion = 4;
        break;
    case 5:
        deviceRegion = 5;
        break;
    case 6:
        deviceRegion = 6;
        break;
    case 7:
        deviceRegion = 7;
        break;
    case 8:
        deviceRegion = 8;
        break;
    case 9:
        deviceRegion = 9;
        break;
    case 10:
        deviceRegion = 10;
        break;
    case 11:
        deviceRegion = 11;
        break;
    }
    m_engineering->setActive(1);
    m_engineering->setRegionCode(deviceRegion);
    m_restartTimer->start(2000, 1);
}

void CAMFMTunerPresCtrl::processStatusTunerFrequency()
{
    CHBTrace trace(&traceStatusTunerFrequency);
    CSPHAMFMTunerEngineeringStub *stub = this;
    if (stub->backgroundTuner == 1) {
        CSGAMFMTunerEngineeringProxy *engineering = m_engineering;
        int frequencyStatus = engineering->tunerFrequencyStatus;
        const int &frequency = engineering->tunerFrequency;
        int numberStatus = engineering->tunerNumberStatus;
        const unsigned char &number = engineering->tunerNumber;
        STunerDiagData &diag = stub->diagData;
        if (frequencyStatus == 2) {
            if (numberStatus == 2) {
                switch (m_diagPollingStatus) {
                case 4:
                    trace.info(sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER1FREQ, number);
                    if (number == 1) {
                        diag.frequency[0] = frequency;
                        m_diagPollingStatus = 5;
                        m_engineering->requestTunerFrequency(static_cast<CEngineeringClient *>(this), 2);
                    }
                    break;
                case 5:
                    trace.info(sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER2FREQ, number);
                    if (number == 2) {
                        diag.frequency[1] = frequency;
                        m_diagPollingStatus = 6;
                        m_engineering->requestTunerFrequency(static_cast<CEngineeringClient *>(this), 3);
                    }
                    break;
                case 6:
                    trace.info(sProcessStatusTunerFrequencyDIAGPOLLINGSTATUSWAITFORTUNER3FREQ, number);
                    if (number == 3) {
                        diag.frequency[2] = frequency;
                        m_diagPollingStatus = 0;
                        stub->notifyEngineeringChanged(0xc000000d);
                    }
                    break;
                default:
                    return;
                }
                diag.changed();
            }
        }
    }
}

const char *getRegionCodeName(int region) __asm__("FUN_09073fdc");

void CAMFMTunerPresCtrl::processStatusRegionCode()
{
    CHBTrace trace(&traceStatusRegionCode);
    CSGAMFMTunerEngineeringProxy *engineering = m_engineering;
    int status = engineering->regionCodeStatus;
    int deviceRegion = engineering->regionCode;
    if (status == 2) {
        int region = 0;
        switch (deviceRegion) {
        case 0:
            region = 0;
            break;
        case 1:
            region = 1;
            break;
        case 2:
            region = 2;
            break;
        case 3:
            region = 3;
            break;
        case 4:
            region = 4;
            break;
        case 5:
            region = 5;
            break;
        case 6:
            region = 6;
            break;
        case 8:
            region = 8;
            break;
        case 9:
            region = 9;
            break;
        case 10:
            region = 10;
            break;
        case 11:
            region = 11;
            break;
        case 7:
        default:
            region = 7;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sProcessStatusRegionCode, getRegionCodeName(region));
        setRegionCode(region);
    }
}

void CAMFMTunerPresCtrl::processEngineeringEvent(const CHBUpdateEvent &event)
{
    CHBTrace trace(&traceEngineeringEvent);
    switch (event.id) {
    case 0xc0000000:
        processTestData();
        break;
    case 0xc0000001:
        processEngineeringActive();
        break;
    case 0x80000002:
        processStatusFieldStrength();
        break;
    case 0x80000004:
        processStatusTunerFrequency();
        break;
    case 0x80000005:
        processStatusRegionCode();
        break;
    }
}
