/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK8CDABListI12CDABEnsembleEixEi=0x088b25c8 _ZNK8CDABListI13CDABComponentEixEi=0x088b2368 _ZNK8CDABListI15CDABDataServiceEixEi=0x088b2198 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ei=0x0807dc60 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKc=0x08078040 _ZN17CInterfaceVersionC1Ess=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZNK8CDABListI11CDABServiceEixEi=0x088b2524 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintDataService __asm__("d_09d005bc");
extern const char msgDataService[] __asm__("s_09695008");
extern const CHBTraceInfo tracePrintStream __asm__("d_09d00568");
extern const char msgStreamSize[] __asm__("s_09695050");
extern const char formatByte[] __asm__("s_09695060");
extern const char formatLine[] __asm__("s_09695068");
extern const CHBTraceInfo traceWriteDataServices __asm__("d_09d0061c");
extern const char msgWriteDataServices[] __asm__("s_09695134");
extern const CHBTraceInfo traceWriteComponents __asm__("d_09d00628");
extern const char msgWriteComponents[] __asm__("s_09695154");
extern const CHBTraceInfo traceWriteEnsembles __asm__("d_09d00640");
extern const char msgWriteEnsembles[] __asm__("s_09695174");
extern const CHBTraceInfo traceStorePersistency __asm__("d_09d0085c");
extern const char msgStoreLists[] __asm__("s_096953b0");
extern const CHBTraceInfo traceGeneralData __asm__("d_09d00868");
extern const char msgNotificationTime[] __asm__("s_096958e4");
extern const char msgLoadLists[] __asm__("s_09695904");
extern const char msgTimerRunning[] __asm__("s_09695920");
extern const char textNo[] __asm__("s_09695268");
extern const char textYes[] __asm__("s_0969526c");
extern const char msgListSizes[] __asm__("s_09695958");
extern const char msgStartImmediately[] __asm__("s_09695988");
extern const char msgStartTimer[] __asm__("s_096959b0");

extern const unsigned defaultNotificationTime __asm__("s_096986cc");

void CDABTunerPresCtrl::printDataService(int index, const CDABDataService &service)
{
    CHBTrace trace(&tracePrintDataService);
    if (trace.isEnabled(64))
        trace.debug(msgDataService, index, service.getId(), service.getEcc(), service.getSid(), service.getScidi(),
                    service.getType(), service.getLabel().c_str(), service.getShortLabel().c_str(),
                    service.getComponentLabel().c_str(), service.getShortComponentLabel().c_str(), service.getUrl().c_str(),
                    service.getState());
}

void CDABTunerPresCtrl::printStream(const CHBByteStream &stream)
{
    CHBTrace trace(&tracePrintStream);
    const char *data = stream.data();
    CHBString byte;
    CHBString line;
    if (trace.isEnabled(64))
        trace.debug(msgStreamSize, stream.size());
    unsigned i;
    for (i = 0; i < stream.size(); i++) {
        byte.format(formatByte, (unsigned char)data[i]);
        line.append(byte);
        if ((i + 1) % 20 == 0) {
            if (trace.isEnabled(64))
                trace.debug(formatLine, line.c_str());
            line.truncate(0);
        }
    }
    if (i && i % 20 != 0) {
        if (trace.isEnabled(64))
            trace.debug(formatLine, line.c_str());
    }
}

void CDABTunerPresCtrl::writeDataServicesToStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceWriteDataServices);
    const CDABList<CDABDataService> &list = CSPHDABTunerStub::getDataServiceList();
    CHBOutputStream &buffer = stream;
    buffer << (unsigned char)list.count();
    if (trace.isEnabled(64))
        trace.debug(msgWriteDataServices, list.count());
    for (int i = 0; i < list.count(); i++) {
        const CDABDataService &service = list[i];
        buffer << (unsigned short)service.getId();
        buffer << (unsigned char)service.getEcc();
        buffer << (unsigned)service.getSid();
        buffer << (unsigned short)service.getScidi();
        buffer << (int)service.getType();
        buffer << (unsigned short)service.getLabelMask();
        buffer << service.getLabel();
        buffer << (unsigned short)service.m_componentLabelMask;
        buffer << service.getComponentLabel();
    }
}

void CDABTunerPresCtrl::writeComponentsToStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceWriteComponents);
    const CDABList<CDABComponent> &list = CSPHDABTunerStub::getComponentList();
    CHBOutputStream &buffer = stream;
    buffer << (unsigned char)list.count();
    if (trace.isEnabled(64))
        trace.debug(msgWriteComponents, list.count());
    for (int i = 0; i < list.count(); i++) {
        const CDABComponent &component = list[i];
        buffer << (unsigned short)component.getId();
        buffer << (unsigned char)component.getEcc();
        buffer << (unsigned)component.getSid();
        buffer << (unsigned short)component.getScidi();
        buffer << (unsigned short)component.getLabelMask();
        buffer << component.getLabel();
        buffer << (unsigned char)(component.m_secondary != 0);
    }
}

void CDABTunerPresCtrl::writeEnsemblesToStream(CHBByteStream &stream)
{
    CHBTrace trace(&traceWriteEnsembles);
    const CDABList<CDABEnsemble> &list = CSPHDABTunerStub::getEnsembleList();
    CHBOutputStream &buffer = stream;
    buffer << (unsigned char)list.count();
    if (trace.isEnabled(64))
        trace.debug(msgWriteEnsembles, list.count());
    for (int i = 0; i < list.count(); i++) {
        const CDABEnsemble &ensemble = list[i];
        buffer << (unsigned short)ensemble.getId();
        buffer << (unsigned char)ensemble.getEcc();
        buffer << (unsigned short)ensemble.getLabelMask();
        buffer << ensemble.getLabel();
    }
}

void CDABTunerPresCtrl::requestStoreGeneralPersistency(const CHBString &name)
{
    CHBTrace trace(&traceStorePersistency);
    if (m_ensembleListReceived == 1 && m_serviceListReceived == 1 && m_componentListReceived == 1 && m_dataServiceListReceived == 1) {
        CHBByteStream stream(4096);
        if (m_notificationTimeRead == 1)
            stream << m_notificationTime;
        else
            stream << defaultNotificationTime;
        writeEnsemblesToStream(stream);
        writeServicesToStream(stream);
        writeComponentsToStream(stream);
        writeDataServicesToStream(stream);
        trace.info(msgStoreLists);
        CDABTunerPresCtrl *owner = this;
        CPersistencyAdminListener *listener = owner;
        m_persistencyAdmin->requestStore(listener, CHBString(m_persistencyName), 1, CInterfaceVersion(1, 0), stream, PERSISTENCY_GENERAL,
                                         PERSISTENCY_STORE);
        printStream(stream);
    } else {
        CPersistence::responseStoreGeneralPersistency(CHBString(m_persistencyName));
    }
}

void CDABTunerPresCtrl::requestGeneralData(const char &valid, const CInterfaceVersion &version, CHBByteStream &data)
{
    CHBTrace trace(&traceGeneralData);
    printStream(data);
    int accepted = valid == 1 && version == CInterfaceVersion(1, 0) && !m_persistencyRead;
    if (accepted) {
        m_persistencyRead = 1;
        data.rewind();
        if (data.remaining() > 2) {
            m_notificationTimeRead = 1;
            data >> m_notificationTime;
            trace.info(msgNotificationTime, m_notificationTime);
            if (!m_ensembleListReceived) {
                trace.info(msgLoadLists);
                readEnsemblesFromStream(data);
                readServicesFromStream(data);
                readComponentsFromStream(data);
                readDataServicesFromStream(data);
            }
        }
        if (!m_ensembleListReceived && m_deviceAvailable == 1) {
            if (trace.isEnabled(64))
                trace.debug(msgTimerRunning, m_notificationTime,
                            !m_listNotificationTimer.isRunning() ? textNo : textYes);
            if (trace.isEnabled(64))
                trace.debug(msgListSizes, CSPHDABTunerStub::getEnsembleList().count(),
                            CSPHDABTunerStub::getServiceList().count());
            if ((m_notificationTime <= 999 && m_listNotificationTimer.isRunning() == 1) ||
                !CSPHDABTunerStub::getEnsembleList().count() || !CSPHDABTunerStub::getServiceList().count()) {
                trace.info(msgStartImmediately);
                m_listNotificationTimer.stop();
                enableListNotifications();
            } else {
                trace.info(msgStartTimer, m_notificationTime);
                m_listNotificationTimer.start(m_notificationTime, 1);
            }
        }
    }
}
