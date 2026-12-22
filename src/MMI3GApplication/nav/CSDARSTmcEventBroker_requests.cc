/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ei=0x0807dc60 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CSDARSTmcEventBroker.h"

extern const CHBTraceInfo brokerTrace __asm__("d_09a75e50");
extern const char activateText[] __asm__("s_0940a68c");
extern const char deleteNotificationsText[] __asm__("s_0940a8d4");
extern const char clearViewText[] __asm__("s_0940a90c");
extern const char setNotificationsText[] __asm__("s_0940a954");
extern const char deleteViewText[] __asm__("s_0940a988");
extern const char filterRateRequested[] __asm__("s_0940a9e0");
extern const char serviceMappingRequested[] __asm__("s_0940aa88");
extern const char dataChannelResponded[] __asm__("s_0940aabc");
extern const char dataChannelRequested[] __asm__("s_0940aaf4");
extern const char filterPSIRequested[] __asm__("s_0940add4");

void CSDARSTmcEventBroker::activate(CSDARSTunerFblock *tuner)
{
    m_tuner = tuner;
    if (tuner)
        m_logger.info(2, activateText, tuner->address());
}

void CSDARSTmcEventBroker::deleteNotifications()
{
    if (m_active && m_tuner) {
        if (m_tuner->isConnected()) {
            m_tuner->clearNotifications(2178, 3842, 4095, 4095);
            m_logger.info(2, deleteNotificationsText, m_tuner->address());
        }
        m_logger.info(2, clearViewText, (unsigned short)m_view);
        closeView(m_tuner);
    }
}

void CSDARSTmcEventBroker::setNotifications()
{
    if (m_active && m_tuner) {
        if (m_tuner->isConnected()) {
            m_tuner->setNotifications(2178, 3842, 4095, 4095);
            CSdarsConfigFunction *function = m_tuner->configFunction();
            function->selectAll();
            function->send(1);
            openView(m_tuner);
            m_logger.info(2, setNotificationsText, m_tuner->address());
        } else {
            m_logger.info(2, deleteViewText, (unsigned short)m_view);
            closeView(m_tuner);
        }
    }
}

void CSDARSTmcEventBroker::requestSetFilterRate(const unsigned short &channel, const unsigned short &rate, const unsigned short &filter)
{
    CHBTrace trace(&brokerTrace);
    if (!m_active)
        activateRequests();
    CSDARSTunerFblock *tuner = m_tuner;
    if (tuner) {
        int requested = channel;
        if (requested) {
            int sink = m_sinkHandle;
            if (isDataFunction(requested))
                sink = requested;
            CSdarsFilterRateMethod *method = tuner->filterRateMethod();
            int session = method->createSession();
            if (method->setSink(session, sink) && method->setFilter(session, filter)) {
                method->setRate(session, rate);
                method->selectResultParams(session);
                if (method->sendAck(session))
                    m_logger.info(2, filterRateRequested, channel, session, sink, rate, filter);
            }
        }
    }
}

void CSDARSTmcEventBroker::requestServiceMapping(const unsigned short &usi)
{
    if (!m_active)
        activateRequests();
    if (m_tuner && m_sinkHandle) {
        CSdarsServiceMappingMethod *method = m_tuner->serviceMappingMethod();
        int session = method->createSession();
        if (method->setSink(session, m_sinkHandle) && method->setUsi(session, usi)) {
            method->selectResultParams(session);
            if (method->sendAck(session))
                m_logger.info(2, serviceMappingRequested, session, m_sinkHandle, usi);
        }
    }
}

void CSDARSTmcEventBroker::requestGetDataChannel(const int &request)
{
    if (!m_active)
        activateRequests();
    int tag = findTag();
    if (tag != 0xffff && m_tuner->m_channels.isActive(tag)) {
        responseGetDataChannel(m_sinkHandle);
        m_logger.info(2, dataChannelResponded, request, m_sinkHandle);
    } else {
        m_logger.info(2, dataChannelRequested, request);
    }
}

void CSDARSTmcEventBroker::requestSetFilterPSI(const unsigned short &channel, const CChannelList &filter)
{
    if (!m_active)
        activateRequests();
    CSDARSTunerFblock *tuner = m_tuner;
    if (tuner) {
        int requested = channel;
        if (requested) {
            int sink = m_sinkHandle;
            if (isDataFunction(requested))
                sink = requested;
            CSdarsFilterPSIMethod *method = tuner->filterPSIMethod();
            int session = method->createSession();
            if (method->setSink(session, sink)) {
                int size = filter.size();
                CHBMessageStream data(size);
                data.write(&filter.at(0), size);
                if (method->setFilter(session, data)) {
                    method->selectResultParams(session);
                    if (method->sendAck(session))
                        m_logger.info(2, filterPSIRequested, session, sink);
                }
            }
        }
    }
}
