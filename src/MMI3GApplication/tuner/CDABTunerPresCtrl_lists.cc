/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CDABListI12CDABEnsembleEixEi=0x088b2da4 _ZN8CDABListI11CDABServiceEixEi=0x088b274c _ZN8CDABListI15CDABDataServiceEixEi=0x088b3010 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceCurrentEnsemble __asm__("d_09d007cc");
extern const char msgNoEnsemble[] __asm__("s_096951ac");
extern const CHBTraceInfo traceRemoveURLs __asm__("d_09d006a0");

extern const CHBString emptyString __asm__("d_09a6b4c0");

void CDABTunerPresCtrl::updateServiceCountOfEnsemble()
{
    unsigned short ensembleId = CSPHDABTunerStub::getSelectedEnsemble().getId();
    unsigned char ecc = CSPHDABTunerStub::getSelectedEnsemble().getEcc();
    int count = 0;
    if (ensembleId) {
        CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
        for (int i = 0; i < list.count(); i++) {
            CDABService &service = list[i];
            if (service.getId() == ensembleId && service.getEcc() == ecc) {
                count++;
            } else if (count > 0) {
                updateServiceCount(count);
                return;
            }
        }
    }
    updateServiceCount(count);
}

void CDABTunerPresCtrl::updateLists()
{
    if (!m_listUpdateTimer.isRunning() && !m_ensembleListTimer.isRunning() && !m_serviceListTimer.isRunning() &&
        !m_componentListTimer.isRunning()) {
        printEnsembleList();
        CSPHDABTunerStub::notify(0xc0000004);
        printServiceList();
        CSPHDABTunerStub::notify(0xc0000005);
        updateSupportedAnnouncementTypes();
        updateServiceCountOfEnsemble();
        printComponentList();
        CSPHDABTunerStub::notify(0xc0000006);
    }
}

void CDABTunerPresCtrl::processStatusCurrentEnsemble(int tag)
{
    CHBTrace trace(&traceCurrentEnsemble);
    m_ensembleTag = tag;
    if (!isMethodRunning()) {
        CDABCurrentEnsemble &attribute = m_device->getCurrentEnsemble();
        int ensembleId = attribute.getId(1);
        if (attribute.isValidTag(tag) == 1 && ensembleId) {
            CSPHDABTunerStub::getSelectedEnsemble().set(attribute.getId(1), attribute.getEcc(1), 0, emptyString);
            if (attribute.hasLabel(1) == 1)
                CSPHDABTunerStub::getSelectedEnsemble().setLabel(attribute.getLabel(1), attribute.getLabelMask(1));
        } else if (m_ensembleId) {
            CSPHDABTunerStub::getSelectedEnsemble().set(m_ensembleId, m_ecc, 0, emptyString);
        } else {
            trace.warning(msgNoEnsemble);
            return;
        }
        printEnsemble(0, CSPHDABTunerStub::getSelectedEnsemble());
        CSPHDABTunerStub::notify(0xc0000000);
        updateServiceCountOfEnsemble();
    }
}

void CDABTunerPresCtrl::updateServiceIndexInEnsemble()
{
    CDABService &selected = CSPHDABTunerStub::getSelectedService();
    unsigned short ensembleId = selected.getId();
    unsigned char ecc = selected.getEcc();
    unsigned sid = selected.getSid();
    if (ensembleId) {
        CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
        for (int i = 0, index = 0; i < list.count(); i++) {
            CDABService &service = list[i];
            if (service.getId() == ensembleId && service.getEcc() == ecc) {
                if (service.getSid() == sid) {
                    updateServiceIndex(index);
                    return;
                }
                index++;
            }
        }
    }
    updateServiceIndex(255);
}

int CDABTunerPresCtrl::selectServiceByIndex(int index)
{
    unsigned short ensembleId = CSPHDABTunerStub::getSelectedEnsemble().getId();
    if (!ensembleId) {
        responseSelectService(6);
        return 0;
    }
    CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
    for (int i = 0, n = 0; i < list.count(); i++) {
        if (list[i].getId() == ensembleId) {
            if (n == index) {
                m_selectRequest.set(0, 2, list[i].getSid(), 0, list[i].getId(), list[i].getEcc());
                return 1;
            }
            n++;
        }
    }
    responseSelectService(7);
    return 0;
}

void CDABTunerPresCtrl::storeLastEnsemble()
{
    CDABList<CDABEnsemble> &list = CSPHDABTunerStub::getEnsembleList();
    m_storedEnsemble.clear();
    for (int i = 0; i < list.count(); i++) {
        CDABEnsemble &ensemble = list[i];
        if ((short)ensemble.getId() == (short)m_lastService.m_ensembleId) {
            if ((char)ensemble.getEcc() == (char)m_lastService.m_ecc) {
                m_storedEnsemble = ensemble;
                return;
            }
        }
    }
}

void CDABTunerPresCtrl::removeURLs()
{
    CHBTrace trace(&traceRemoveURLs);
    int removed = 0;
    CDABList<CDABDataService> &list = CSPHDABTunerStub::getDataServiceList();
    for (int i = 0; i < list.count(); i++) {
        CDABDataService &service = list[i];
        if (!service.m_url.isEmpty()) {
            service.m_url = emptyString;
            removed = 1;
        }
    }
    if (removed == 1) {
        printDataServiceList();
        CSPHDABTunerStub::notify(0xc0000007);
    }
}
