/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceResultSelectUserApp __asm__("d_09d007d8");
extern const char msgSelectionDone[] __asm__("s_09694ea0");
extern const char msgDeviceError[] __asm__("s_09694ee4");
extern const char msgSelectionFailed[] __asm__("s_09694f1c");
extern const CHBTraceInfo traceQualityInfo __asm__("d_09d00748");
extern const char msgQualityInfo[] __asm__("s_09694f60");
extern const char msgForegroundTuner[] __asm__("s_09694f90");
extern const char msgBackgroundTuner[] __asm__("s_09694fcc");

static inline int either(int a, int b)
{
    return a | b;
}

void CDABTunerPresCtrl::processResultSelectUserAppRU(int error)
{
    CHBTrace trace(&traceResultSelectUserApp);
    m_selectDataTimer.stop();
    if (!error) {
        int state = m_device->getSelectUserAppError(m_selectDataHandle);
        if (either(state == 2, state == 4)) {
            trace.info(msgSelectionDone);
            if (m_selectDataState != METHOD_ABORTING || !m_selectDataRequest.m_pending)
                responseSelectDataService(3);
        } else {
            trace.warning(msgDeviceError);
            responseSelectDataServiceStatus(4);
        }
    } else {
        trace.warning(msgSelectionFailed);
        responseSelectDataService(4);
    }
    m_selectDataState = METHOD_IDLE;
    triggerNextMethodAfterAbort();
}

void CDABTunerPresCtrl::processStatusEngineeringQualityInfoRU(int pos)
{
    CHBTrace trace(&traceQualityInfo);
    trace.info(msgQualityInfo, pos);
    if (m_testMode == TESTMODE_ON) {
        CDABQualityInfoTable &table = m_device->getQualityInfo();
        if (pos == -1 || pos == 0) {
            trace.info(msgForegroundTuner);
            CDABQualityInfo &info = CSPHDABTunerEngineeringStub::getForegroundQualityInfo();
            info.clear();
            info.setFrequency(table.getFrequency(0));
            info.set4(table.get4(0));
            info.set5(table.get5(0));
            info.set6(table.get6(0));
            info.setQuality(table.getQuality(0));
            info.set8(table.get8(0));
            info.set9(table.get9(0));
            info.print();
            CSPHDABTunerEngineeringStub::notify(0xc000000b);
            m_quality = info.getQuality();
        }
        if (either(pos == -1, pos == 1)) {
            trace.info(msgBackgroundTuner);
            CDABQualityInfo &info = CSPHDABTunerEngineeringStub::getBackgroundQualityInfo();
            info.clear();
            info.setFrequency(table.getFrequency(1));
            info.set4(table.get4(1));
            info.set5(table.get5(1));
            info.set6(table.get6(1));
            info.setQuality(table.getQuality(1));
            info.set8(table.get8(1));
            info.set9(table.get9(1));
            info.print();
            CSPHDABTunerEngineeringStub::notify(0xc000000d);
        }
    }
    updateQualityText();
}

void CDABTunerPresCtrl::updateSupportedAnnouncementTypes()
{
    unsigned short types = 0;
    CDABAudioServiceList &list = m_device->getAudioServiceList();
    if (tunerVariant == 1) {
        for (unsigned i = 0; i < list.getCount() && i <= 254; i++) {
            if (m_serviceFlags.test(i) == 1 && list.getSid(i) <= 0xfffffff && list.getEnsembleId(i) == m_ensembleId &&
                list.getEcc(i) == m_ecc)
                types |= list.getAnnouncements(i);
        }
    }
    updateSupportedAnnouncements(types);
}
