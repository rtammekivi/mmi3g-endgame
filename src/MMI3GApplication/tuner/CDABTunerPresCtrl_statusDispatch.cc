/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListI13CDABComponentEixEi=0x088b3ab0 _ZN13CDABFMQualityC1Ev=0x09077094 _ZN14CDABDABQualityC1Ev=0x09077118 _ZN8CDABListI13CDABFMQualityE5clearEv=0x088b8fc0 _ZN8CDABListI13CDABFMQualityE6appendERKS0_=0x088b912c _ZN8CDABListI14CDABDABQualityE5clearEv=0x088b93a4 _ZN8CDABListI14CDABDABQualityE6appendERKS0_=0x088b9510 _ZN18CDABFrequencyLabelC1Ev=0x090766f4 _ZN8CDABListI18CDABFrequencyLabelE5clearEv=0x088b9808 _ZN8CDABListI18CDABFrequencyLabelE6appendERKS0_=0x088b99b0 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceCurrentTunerStatus __asm__("d_09d007b4");
extern const char msgTunerStatusIds[] __asm__("s_09695c10");
extern const char msgStoreLastIds[] __asm__("s_09695c44");
extern const char msgDelayResponse[] __asm__("s_09695c68");
extern const CHBTraceInfo traceFrequencyTable __asm__("d_09d00778");
extern const char msgFrequencyTable[] __asm__("s_096960e4");

struct FrequencyTableEntry {
    const char *m_label;
    int m_frequency;
};

extern const FrequencyTableEntry bandIIIFrequencies[41] __asm__("s_09698580");
extern const FrequencyTableEntry lBandFrequencies[23] __asm__("s_096984c8");
extern const FrequencyTableEntry canadaFrequencies[23] __asm__("s_09698410");
extern const FrequencyTableEntry koreaFrequencies[21] __asm__("s_09698368");
extern const FrequencyTableEntry chinaFrequencies[31] __asm__("s_09698270");

static inline int either(int a, int b)
{
    return a | b;
}

void CDABTunerPresCtrl::processStatusCurrentTunerStatus(int field)
{
    CHBTrace trace(&traceCurrentTunerStatus);
    CDABCurrentTunerStatus &attribute = m_device->getTunerStatus();
    switch (field) {
    case 6:
    case 7:
    case 8:
        processStatusCurrentTunerStatusSync();
        break;
    case 9:
        processStatusCurrentTunerStatusFreq();
        break;
    case 10:
        break;
    case 11:
        updateQuality(attribute.getQuality(1));
        break;
    default: {
        unsigned short quality = attribute.getQuality(1);
        unsigned short ensembleId = m_ensembleId;
        unsigned char ecc = m_ecc;
        unsigned sid = m_sid;
        m_ensembleId = attribute.getEnsembleId(1);
        m_ecc = attribute.getEcc(1);
        m_sid = attribute.getSid(1);
        m_scidi = attribute.getScidi(1);
        trace.info(msgTunerStatusIds, m_ensembleId, m_ecc, m_sid, m_scidi, quality);
        processStatusCurrentTunerStatusSync();
        updateQuality(quality);
        processStatusCurrentTunerStatusFreq();
        processStatusRadioText();
        updateSupportedAnnouncementTypes();
        if (m_ensembleId != ensembleId || m_ecc != ecc || sid != m_sid) {
            if (m_ensembleId) {
                m_lastService.m_ensembleId = m_ensembleId;
                m_lastService.m_ecc = m_ecc;
                m_lastService.m_sid = m_sid;
                trace.info(msgStoreLastIds, m_lastService.m_ensembleId, m_lastService.m_ecc, m_lastService.m_sid);
            }
            if (m_ensembleId != ensembleId || m_ecc != ecc) {
                if (!m_ensembleListTimer.isRunning() && m_ensembleListReceived == 1)
                    processStatusEnsembleList(0, 1);
                if (!m_serviceListTimer.isRunning() && m_serviceListReceived == 1)
                    processStatusAudioServiceList(0, 1);
                if (m_selectTimer.isRunning() == 1 && getSyncStatus() != 4) {
                    trace.info(msgDelayResponse);
                    m_delayResponse = 1;
                }
            }
            processStatusUserAppListRU(0, 0, 1);
        }
        CDABList<CDABComponent> &components = getComponentList();
        if (!components.count() || (m_ensembleId && (short)components[0].getId() != (short)m_ensembleId))
            startListUpdates();
        break;
    }
    }
}

void CDABTunerPresCtrl::processStatusFollowingMasterFMQuality()
{
    CDABFMQuality quality;
    CSPHDABTunerEngineeringStub *stub = this;
    CDABList<CDABFMQuality> &list = stub->getFMQualityList();
    list.clear();
    for (int i = 0; i < m_followingMaster->getFMQualityTable().count(); i++) {
        quality.m_frequency = m_followingMaster->getFMQuality().getFrequency(i);
        quality.m_quality = m_followingMaster->getFMQuality().getQuality(i);
        quality.print();
        list.append(quality);
    }
    CSPHDABTunerEngineeringStub::notify(0xc0000015);
}

void CDABTunerPresCtrl::processStatusFollowingMasterDABQuality()
{
    CDABDABQuality quality;
    CSPHDABTunerEngineeringStub *stub = this;
    CDABList<CDABDABQuality> &list = stub->getDABQualityList();
    list.clear();
    for (int i = 0; i < m_followingMaster->getDABQualityTable().count(); i++) {
        quality.m_ensembleId = m_followingMaster->getDABQuality().getEnsembleId(i);
        quality.m_ecc = m_followingMaster->getDABQuality().getEcc(i);
        quality.m_quality = m_followingMaster->getDABQuality().getQuality(i);
        quality.m_sid = m_followingMaster->getDABQuality().getSid(i);
        quality.m_frequency = m_followingMaster->getDABQuality().getFrequency(i);
        list.append(quality);
    }
    CSPHDABTunerEngineeringStub::notify(0xc0000016);
}

void CDABTunerPresCtrl::updateFrequencyTable(int table)
{
    CDABFrequencyLabel entry;
    CSPHDABTunerStub *stub = this;
    CDABList<CDABFrequencyLabel> &list = stub->getFrequencyList();
    list.clear();
    if (either(table == 1 || table == 2, table == 4)) {
        for (unsigned i = 0; i < 41; i++) {
            entry.m_frequency = bandIIIFrequencies[i].m_frequency;
            entry.m_label = CHBString(bandIIIFrequencies[i].m_label);
            list.append(entry);
        }
    }
    if (table == 1 || table == 2 || table == 3) {
        for (unsigned i = 0; i < 23; i++) {
            entry.m_frequency = lBandFrequencies[i].m_frequency;
            entry.m_label = CHBString(lBandFrequencies[i].m_label);
            list.append(entry);
        }
    }
    if (table == 5) {
        for (unsigned i = 0; i < 23; i++) {
            entry.m_frequency = canadaFrequencies[i].m_frequency;
            entry.m_label = CHBString(canadaFrequencies[i].m_label);
            list.append(entry);
        }
    }
    if (table == 6) {
        for (unsigned i = 0; i < 21; i++) {
            entry.m_frequency = koreaFrequencies[i].m_frequency;
            entry.m_label = CHBString(koreaFrequencies[i].m_label);
            list.append(entry);
        }
    }
    if (table == 7) {
        for (unsigned i = 0; i < 31; i++) {
            entry.m_frequency = chinaFrequencies[i].m_frequency;
            entry.m_label = CHBString(chinaFrequencies[i].m_label);
            list.append(entry);
        }
    }
    stub->notify(0xc0000008);
}

void CDABTunerPresCtrl::processStatusFrequencyTable()
{
    CHBTrace trace(&traceFrequencyTable);
    int table = 0;
    switch (m_device->getFrequencyTable().m_table.get()) {
    case 0:
        table = 1;
        break;
    case 1:
        table = 2;
        break;
    case 2:
        table = 3;
        break;
    case 3:
        table = 4;
        break;
    case 4:
        table = 5;
        break;
    case 5:
        table = 6;
        break;
    case 6:
        table = 7;
        break;
    }
    trace.info(msgFrequencyTable, table);
    updateFrequencyTable(table);
    updateFrequencyTableSwitchStatus(table);
}

void CDABTunerPresCtrl::processStatus(const CHBNotificationEvent &event)
{
    const CHBNotificationData &data = event;
    int id = data.m_id;
    if (data.getInstance() == m_device->getInstance()) {
        switch (data.m_functionId) {
        case 0x210:
            processStatusCurrentEnsemble(id);
            break;
        case 0xf03:
            processStatusCurrentAudioService(id);
            break;
        case 0xf04:
            processStatusCurrentAudioComponent(id);
            break;
        case 0x213:
            processStatusCurrentTunerStatus(data.m_field);
            break;
        case 0x400:
            processStatusAnnouncementFilterRU();
            break;
        case 0x402:
            processStatusAnnouncementStatusRU();
            break;
        case 0xf0c:
            processStatusDRC();
            break;
        case 0xf05:
            processStatusRadioText();
            break;
        case 0x430:
            processStatusFrequencyTable();
            break;
        case 0x500:
            processStatusEnsembleList(id, 0);
            break;
        case 0x510:
            processStatusAudioServiceList(id, 0);
            break;
        case 0x520:
            processStatusAudioComponentList(id, 0);
            break;
        case 0xf06:
            processStatusEngineeringQualityInfoRU(id);
            break;
        case 0xf07:
            processStatusEngineeringForegroundModuleRU();
            break;
        case 0xf08:
            processStatusLinkingRU();
            break;
        case 0xf0a:
            processStatusLinkingDelay();
            break;
        case 0xf0b:
            processStatusEngineeringFrequencyListRU(id, 0);
            break;
        case 0xf0d:
            processStatusLinkingTuner();
            break;
        case 0xf12:
            processStatusMOTDecoder(id, 0);
            break;
        case 0xc02:
            processStatusProgramTypes();
            break;
        case 0xf13:
            processStatusUserAppListRU(id, data.m_field, 0);
            break;
        case 0xfa0:
            processStatusTunerOccupiedStateRU();
            break;
        }
    } else if (data.getInstance() == m_followingMaster->getInstance()) {
        switch (data.m_functionId) {
        case 0x200:
            processStatusFollowingMasterControl();
            break;
        case 0x201:
            processStatusFollowingMasterState();
            break;
        case 0xf00:
            processStatusFollowingMasterSettings();
            break;
        case 0xf01:
            processStatusFollowingMasterFMQuality();
            break;
        case 0xf02:
            processStatusFollowingMasterDABQuality();
            break;
        }
    }
}
