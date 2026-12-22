/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDABEnsembleC1Ev=0x0907605c _ZN12CDABEnsembleD1Ev=0x088adbfc _ZN11CDABServiceC1Ev=0x09076a28 _ZN11CDABServiceD1Ev=0x088af6c4 _ZN13CDABComponentC1Ev=0x09076118 _ZN13CDABComponentD1Ev=0x088adbfc _ZN15CDABDataServiceC1Ev=0x090762d0 _ZN15CDABDataServiceD1Ev=0x088af8b8 _ZN9CHBStringD1Ev=0x08077774 _ZN8CDABListIcEC1Ev=0x0835cd10 _ZN8CDABListIcED1Ev=0x0835cd58 _ZN8CDABListIcE6resizeEiRKc=0x0837d72c _ZN8CDABListIcE6appendERKc=0x0832bf24 _ZN8CDABListIcEixEi=0x0835cd80 _ZN8CDABListI12CDABEnsembleE6appendERKS0_=0x088b4f90 _ZN8CDABListI12CDABEnsembleE5clearEv=0x088b4dec _ZN8CDABListI11CDABServiceE6appendERKS0_=0x088b5858 _ZN8CDABListI11CDABServiceE5clearEv=0x088b56b0 _ZN8CDABListI13CDABComponentE6appendERKS0_=0x088b62ac _ZN8CDABListI13CDABComponentE5clearEv=0x088b6104 _ZN8CDABListI15CDABDataServiceE6appendERKS0_=0x088b7550 _ZN8CDABListI15CDABDataServiceE5clearEv=0x088b73a8 _ZN8CDABListI12CDABEnsembleEixEi=0x088b2da4 _ZN8CDABListI11CDABServiceEixEi=0x088b274c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceRestoreEnsemble __asm__("d_09d00658");
extern const char msgEnsembleInList[] __asm__("s_096953f4");
extern const char msgRestoreEnsemble[] __asm__("s_09695414");
extern const CHBTraceInfo traceRestoreServices __asm__("d_09d0064c");
extern const char msgServiceInList[] __asm__("s_0969552c");
extern const char msgRestoreService[] __asm__("s_09695550");
extern const CHBTraceInfo traceEnsembleList __asm__("d_09d0076c");
extern const char msgEnsembleList[] __asm__("s_0969542c");
extern const char textNo[] __asm__("s_09694c88");
extern const char textYes[] __asm__("s_09694c8c");
extern const char msgEnsembleListComplete[] __asm__("s_09695468");
extern const char msgStartListUpdateTimer[] __asm__("s_096954b4");
extern const char msgEnsembleListRange[] __asm__("s_096954cc");
extern const CHBTraceInfo traceServiceList __asm__("d_09d00760");
extern const char msgServiceList[] __asm__("s_0969556c");
extern const char msgServiceListComplete[] __asm__("s_096955ac");
extern const char msgServiceIgnored[] __asm__("s_096955fc");
extern const char msgServiceListRange[] __asm__("s_09695648");
extern const CHBTraceInfo traceComponentList __asm__("d_09d00754");
extern const char msgComponentList[] __asm__("s_096956b0");
extern const char msgComponentListComplete[] __asm__("s_096956f4");
extern const char msgComponentIgnored[] __asm__("s_09695748");
extern const char msgComponentListRange[] __asm__("s_09695798");

extern const CHBString emptyString __asm__("d_09a6b4c0");

static inline int either(int a, int b)
{
    return a | b;
}

void CDABTunerPresCtrl::restoreCurrentEnsemble()
{
    CHBTrace trace(&traceRestoreEnsemble);
    CDABList<CDABEnsemble> &list = CSPHDABTunerStub::getEnsembleList();
    if (m_storedEnsemble.isValid() == 1) {
        for (int i = 0; i < list.count(); i++) {
            CDABEnsemble &ensemble = list[i];
            if (ensemble.getId() == m_storedEnsemble.getId()) {
                if (ensemble.getEcc() == m_storedEnsemble.getEcc()) {
                    if (trace.isEnabled(64))
                        trace.debug(msgEnsembleInList, m_storedEnsemble.getId(), m_storedEnsemble.getEcc());
                    return;
                }
            }
        }
        if (trace.isEnabled(64))
            trace.debug(msgRestoreEnsemble, m_storedEnsemble.getId(), m_storedEnsemble.getEcc());
        list.append(m_storedEnsemble);
    }
}

void CDABTunerPresCtrl::storeLastServices()
{
    CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
    m_storedServices.clear();
    for (int i = 0; i < list.count(); i++) {
        CDABService &service = list[i];
        if ((short)service.getId() == (short)m_lastService.m_ensembleId) {
            if ((char)service.getEcc() == (char)m_lastService.m_ecc)
                m_storedServices.append(service);
        }
    }
}

void CDABTunerPresCtrl::restoreCurrentServices()
{
    CHBTrace trace(&traceRestoreServices);
    CDABList<CDABService> &list = CSPHDABTunerStub::getServiceList();
    for (int i = 0; i < m_storedServices.count(); i++) {
        CDABService &stored = m_storedServices[i];
        for (int j = 0; j < list.count(); j++) {
            CDABService &service = list[j];
            if (service.m_id == stored.m_id) {
                if (service.m_ecc == stored.m_ecc) {
                    if (trace.isEnabled(64))
                        trace.debug(msgServiceInList, stored.getId(), stored.getEcc(), stored.getSid());
                    return;
                }
            }
        }
    }
    for (int i = 0; i < m_storedServices.count(); i++) {
        CDABService &stored = m_storedServices[i];
        if (trace.isEnabled(64))
            trace.debug(msgRestoreService, stored.getId(), stored.getEcc(), stored.getSid());
        list.append(stored);
    }
}

void CDABTunerPresCtrl::processStatusEnsembleList(int pos, int timeout)
{
    CHBTrace trace(&traceEnsembleList);
    if (pos >= -1 && pos <= 254) {
        int tag = m_device->getEnsembleList().isValidTag(pos);
        trace.info(msgEnsembleList, pos, tag, !timeout ? textNo : textYes);
        int complete = pos == -1;
        if (either(complete, timeout == 1) || tag == 0xffff) {
            CDABEnsembleTable &table = m_device->getEnsembleList();
            CDABEnsemble ensemble;
            if (complete > 0) {
                for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                    if (!table.getId(i))
                        m_ensembleFlags.clear(i);
                    else
                        m_ensembleFlags.set(i);
                }
            }
            trace.info(msgEnsembleListComplete, table.getCount());
            m_ensembleListReceived = 1;
            m_ensembleListTimer.stop();
            storeLastEnsemble();
            CSPHDABTunerStub::getEnsembleList().clear();
            for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                if (m_ensembleFlags.test(i) == 1) {
                    ensemble.set(table.getId(i), table.getEcc(i), 0, emptyString);
                    if (table.hasLabel(i) == 1)
                        ensemble.setLabel(table.getLabel(i), table.getLabelMask(i));
                    CSPHDABTunerStub::getEnsembleList().append(ensemble);
                }
            }
            restoreCurrentEnsemble();
            sortEnsembleList();
            trace.info(msgStartListUpdateTimer);
            m_listUpdateTimer.start(500, 1);
        } else {
            m_ensembleListTimer.start(5000, 1);
            if (!m_device->getEnsembleList().getId(pos))
                m_ensembleFlags.clear(pos);
            else
                m_ensembleFlags.set(pos);
        }
    } else {
        trace.warning(msgEnsembleListRange, pos);
    }
}

void CDABTunerPresCtrl::processStatusAudioServiceList(int pos, int timeout)
{
    CHBTrace trace(&traceServiceList);
    if (pos >= -1 && pos <= 254) {
        int tag = m_device->getAudioServiceList().isValidTag(pos);
        trace.info(msgServiceList, pos, tag, !timeout ? textNo : textYes);
        int complete = pos == -1;
        if (either(complete, timeout == 1) || tag == 0xffff) {
            CDABAudioServiceList &table = m_device->getAudioServiceList();
            CDABService service;
            CDABList<char> programTypes;
            if (complete > 0) {
                for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                    if (!table.getEnsembleId(i))
                        m_serviceFlags.clear(i);
                    else
                        m_serviceFlags.set(i);
                }
            }
            trace.info(msgServiceListComplete, table.getCount());
            m_serviceListReceived = 1;
            m_serviceListTimer.stop();
            storeLastServices();
            CSPHDABTunerStub::getServiceList().clear();
            for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                if (m_serviceFlags.test(i) == 1) {
                    if (table.getSid(i) <= 0xfffffff) {
                        readPTYCodes(table.getProgramTypes(i), programTypes);
                        service.set(table.getEnsembleId(i), table.getEcc(i), table.getSid(i), 0, emptyString, programTypes);
                        if (table.hasLabel(i) == 1)
                            service.setLabel(table.getLabel(i), table.getLabelMask(i));
                        CSPHDABTunerStub::getServiceList().append(service);
                    } else {
                        trace.warning(msgServiceIgnored, table.getSid(i));
                    }
                }
            }
            restoreCurrentServices();
            sortServiceList();
            trace.info(msgStartListUpdateTimer);
            m_listUpdateTimer.start(500, 1);
        } else {
            m_serviceListTimer.start(5000, 1);
            if (!m_device->getAudioServiceList().getEnsembleId(pos))
                m_serviceFlags.clear(pos);
            else
                m_serviceFlags.set(pos);
        }
    } else {
        trace.warning(msgServiceListRange, pos);
    }
}

void CDABTunerPresCtrl::processStatusAudioComponentList(int pos, int timeout)
{
    CHBTrace trace(&traceComponentList);
    if (pos >= -1 && pos <= 254) {
        int tag = m_device->getAudioComponentList().isValidTag(pos);
        trace.info(msgComponentList, pos, tag, !timeout ? textNo : textYes);
        int complete = pos == -1;
        if (either(complete, timeout == 1) || tag == 0xffff) {
            CDABAudioComponentTable &table = m_device->getAudioComponentList();
            CDABComponent component;
            if (complete > 0) {
                for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                    if (!table.getEnsembleId(i))
                        m_componentFlags.clear(i);
                    else
                        m_componentFlags.set(i);
                }
            }
            trace.info(msgComponentListComplete, table.getCount());
            m_componentListReceived = 1;
            m_componentListTimer.stop();
            CSPHDABTunerStub::getComponentList().clear();
            for (unsigned i = 0; i < table.getCount() && i <= 254; i++) {
                if (m_componentFlags.test(i) == 1) {
                    if (table.getSid(i) <= 0xfffffff) {
                        component.set(table.getEnsembleId(i), table.getEcc(i), table.getSid(i), table.getScidi(i), 0, emptyString,
                                      table.isPrimary(i) ^ 1);
                        if (table.hasLabel(i) == 1)
                            component.setLabel(table.getLabel(i), table.getLabelMask(i));
                        CSPHDABTunerStub::getComponentList().append(component);
                    } else {
                        trace.warning(msgComponentIgnored, table.getSid(i));
                    }
                }
            }
            sortComponentList();
            trace.info(msgStartListUpdateTimer);
            m_listUpdateTimer.start(500, 1);
        } else {
            m_componentListTimer.start(5000, 1);
            if (!m_device->getAudioComponentList().getEnsembleId(pos))
                m_componentFlags.clear(pos);
            else
                m_componentFlags.set(pos);
        }
    } else {
        trace.warning(msgComponentListRange, pos);
    }
}
