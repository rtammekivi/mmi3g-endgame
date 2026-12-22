/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListD1Ev=0x0808588c _ZN9CSdtpDataC1Ev=0x08e4afb0 _ZN9CSdtpDataD1Ev=0x08e4afd0 */
#include "CSDARSTmcEventBroker.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo brokerTrace __asm__("d_09a75e50");
extern const char brokerFile[] __asm__("s_0940a498");
extern const char motherEvent[] __asm__("s_0940a4c0");
extern const char motherCreate[] __asm__("s_0940a508");
extern const char motherFunction[] __asm__("s_0940a550");
extern const char motherSink[] __asm__("s_0940a590");
extern const char motherTagTrace[] __asm__("s_0940a5c8");
extern const char motherTag[] __asm__("s_0940a600");
extern const char motherRemove[] __asm__("s_0940a630");
extern const char channelTag[] __asm__("s_0940a6a8");
extern const char channelHandles[] __asm__("s_0940a6e8");
extern const char channelActivated[] __asm__("s_0940a740");
extern const char removedTag[] __asm__("s_0940a754");
extern const char removedHandles[] __asm__("s_0940a794");
extern const char channelListEmpty[] __asm__("s_0940a7dc");
extern const char dataChannelListText[] __asm__("s_0940a80c");
extern const char serviceProviderText[] __asm__("s_0940a820");
extern const char configStateText[] __asm__("s_0940a834");
extern const char signalQualityText[] __asm__("s_0940a84c");
extern const char unknownStatus[] __asm__("s_0940a85c");
extern const char unknownStatusTrace[] __asm__("s_0940a888");
extern const char errorEvent[] __asm__("s_0940ab14");
extern const char serviceMappingText[] __asm__("s_0940ab3c");
extern const char filterPSIText[] __asm__("s_0940ab58");
extern const char filterRateText[] __asm__("s_0940ab70");
extern const char unknownError[] __asm__("s_0940ab88");
extern const char unknownErrorTrace[] __asm__("s_0940abbc");
extern const char serviceMappingResult[] __asm__("s_0940ac08");
extern const char filterPSIResult[] __asm__("s_0940ac44");
extern const char filterRateResult[] __asm__("s_0940ac7c");
extern const char unknownResult[] __asm__("s_0940acb4");
extern const char unknownResultTrace[] __asm__("s_0940ace8");
extern const char eventText[] __asm__("s_0940ad30");
extern const char errorReason[] __asm__("s_0940ad60");
extern const char unknownReason[] __asm__("s_0940ad9c");

void CSDARSTmcEventBroker::processMotherDataChannelEvent(const CSdarsEvent &event, CHBEventHandler *handler)
{
    CHBTrace trace(&brokerTrace);
    trace.info(motherEvent, event.m_notification.m_functionId, event.m_notification.m_reason);
    if (m_tuner) {
        switch (event.m_notification.m_reason) {
        case 22: {
            trace.info(motherCreate);
            CSdarsDataFunction *function = m_tuner->dataChannels()->function(m_view);
            if (function) {
                function->addHandler(handler);
                int functionId = function->functionId();
                trace.info(motherFunction, functionId);
                m_sinkHandle = functionId;
                CSdarsChannelTable &channels = m_tuner->m_channels;
                m_logger.info(2, motherSink, functionId, channels.size());
                if (channels.size() && channels.tagAt(0) != 0xffff) {
                    int tag = m_tag;
                    channels.setActive(tag, 1);
                    channels.startNotificationCheck();
                    trace.info(motherTagTrace, tag);
                    m_logger.info(2, motherTag, tag);
                }
            }
            break;
        }
        case 23:
            trace.info(motherRemove);
            break;
        }
    }
}

unsigned short CSDARSTmcEventBroker::findTag()
{
    unsigned short result = 0xffff;
    if (m_tuner && m_sinkHandle) {
        CSdarsChannelTable &channels = m_tuner->m_channels;
        int size = channels.size();
        if (size > 0 && channels.tagAt(0) != 0xffff) {
            for (int i = 0; i < size; i++) {
                result = channels.tagAt(i);
                if (result != 0xffff) {
                    int sinkHandle = channels.sinkHandle(result);
                    if (m_lastSinkHandle && m_lastSinkHandle == sinkHandle && channels.isActive(result))
                        m_sinkHandle = m_lastSinkHandle;
                    if (m_sinkHandle == sinkHandle)
                        break;
                    result = 0xffff;
                }
            }
        }
    }
    return result;
}

void CSDARSTmcEventBroker::processDataChannelList()
{
    if (m_tuner) {
        CSdarsChannelTable &channels = m_tuner->m_channels;
        if (channels.size()) {
            unsigned short found = findTag();
            if (found != 0xffff) {
                m_tag = found;
                int tag = m_tag;
                m_logger.info(2, channelTag, tag, channels.tagAt(0), channels.isActive(tag));
                m_logger.info(2, channelHandles, channels.sinkHandle(tag), channels.motherDataChannel(tag),
                              channels.deviceId(tag));
                if (channels.isActive(tag)) {
                    responseGetDataChannel(m_sinkHandle);
                } else {
                    channels.setActive(tag, 1);
                    if (!channels.startNotificationCheck())
                        hbAssertFailed(318, brokerFile);
                    else
                        m_logger.info(2, channelActivated);
                }
            } else {
                int removed = channels.tagAt(0);
                if (removed != 0xffff) {
                    m_logger.info(2, removedTag, removed, channels.tagAt(0), channels.isActive(removed));
                    m_logger.info(2, removedHandles, channels.sinkHandle(removed), channels.motherDataChannel(removed),
                                  channels.deviceId(removed));
                }
            }
        } else {
            m_logger.error(2, channelListEmpty);
        }
    }
}

void CSDARSTmcEventBroker::processSignalQuality()
{
    if (m_tuner) {
        int quality = m_tuner->qualityFunction()->m_quality.value() - 1;
        quality = quality < 0 ? 0 : quality;
        updateReceiving(quality);
    }
}

void CSDARSTmcEventBroker::processFilterPSI(unsigned short session, int error)
{
    if (m_tuner) {
        CSdarsFilterPSIMethod *method = m_tuner->filterPSIMethod();
        int code = 0;
        if (error)
            code = (unsigned char)method->errorCode();
        responseSetFilterPSI(code);
        if (session != 0xffff)
            method->removeSession(session);
    }
}

void CSDARSTmcEventBroker::processFilterRate(unsigned short session, int error)
{
    if (m_tuner) {
        CSdarsFilterRateMethod *method = m_tuner->filterRateMethod();
        int code = 0;
        if (error)
            code = (unsigned char)method->errorCode();
        responseSetFilterRate(code);
        if (session != 0xffff)
            method->removeSession(session);
    }
}

void CSDARSTmcEventBroker::processData(unsigned short functionId)
{
    if (m_tuner) {
        CSdtpData data;
        if (isDataFunction(functionId))
            data.m_channel = functionId;
        CSdarsDataFunction *function = m_tuner->dataChannels()->function(m_view);
        if (function) {
            if (functionId != function->functionId())
                hbAssertFailed(457, brokerFile);
            data.m_data = function->m_data.value();
        }
        updateData(data);
    }
}

void CSDARSTmcEventBroker::processStatusEvent(unsigned short functionId)
{
    CHBTrace trace(&brokerTrace);
    switch (functionId) {
    case 2053:
        m_logger.info(2, dataChannelListText);
        processDataChannelList();
        break;
    case 533:
        m_logger.info(2, serviceProviderText);
        processServiceProvider();
        break;
    case 2178:
        m_logger.info(2, configStateText);
        processConfigState();
        break;
    case 3842:
        m_logger.info(3, signalQualityText);
        processSignalQuality();
        break;
    default:
        if (isDataFunction(functionId)) {
            processData(functionId);
        } else {
            m_logger.info(2, unknownStatus, functionId);
            trace.info(unknownStatusTrace, functionId);
        }
        break;
    }
}

void CSDARSTmcEventBroker::processServiceMapping(unsigned short session, int error)
{
    if (m_tuner) {
        CSdarsServiceMappingMethod *method = m_tuner->serviceMappingMethod();
        unsigned short usi = 0;
        int size = 0;
        if (!error) {
            usi = method->usi(session);
            size = method->services(session).m_size;
        }
        CChannelList services(size);
        if (!error)
            services.insert(0, size, streamData(method->services(session)));
        responseServiceMapping(usi, services);
        if (session != 0xffff)
            method->removeSession(session);
    }
}

void CSDARSTmcEventBroker::processErrorEvent(unsigned short functionId, unsigned short session)
{
    CHBTrace trace(&brokerTrace);
    m_logger.info(2, errorEvent, functionId, session);
    switch (functionId) {
    case 2179:
        m_logger.info(2, serviceMappingText);
        processServiceMapping(session, 1);
        break;
    case 2177:
        m_logger.info(2, filterPSIText);
        processFilterPSI(session, 1);
        break;
    case 2050:
        m_logger.info(2, filterRateText);
        processFilterRate(session, 1);
        break;
    default:
        m_logger.info(2, unknownError, functionId, session);
        trace.info(unknownErrorTrace, functionId, session);
        break;
    }
}

void CSDARSTmcEventBroker::processResultEvent(unsigned short functionId, unsigned short session)
{
    CHBTrace trace(&brokerTrace);
    switch (functionId) {
    case 2179:
        m_logger.info(2, serviceMappingText);
        processServiceMapping(session, 0);
        trace.info(serviceMappingResult);
        break;
    case 2177:
        m_logger.info(2, filterPSIText);
        processFilterPSI(session, 0);
        trace.info(filterPSIResult);
        break;
    case 2050:
        m_logger.info(2, filterRateText);
        processFilterRate(session, 0);
        trace.info(filterRateResult);
        break;
    default:
        m_logger.info(2, unknownResult, functionId, session);
        trace.info(unknownResultTrace, functionId, session);
        break;
    }
}

void CSDARSTmcEventBroker::processEvent(const CSdarsEvent &event)
{
    CHBTrace trace(&brokerTrace);
    unsigned short functionId = event.m_notification.m_functionId;
    trace.info(eventText, functionId);
    switch (event.m_notification.m_reason) {
    case 2:
        processResultEvent(functionId, event.m_notification.m_handle);
        break;
    case 1:
        processStatusEvent(functionId);
        break;
    case 4:
        processErrorEvent(functionId, 0xffff);
        break;
    case 0: {
        const CSdarsNotification &notification = event.m_notification;
        m_logger.info(2, errorReason, functionId, (unsigned short)notification.m_handle);
        processErrorEvent(functionId, notification.m_handle);
        break;
    }
    default:
        trace.info(unknownReason, event.m_notification.m_reason);
        break;
    }
}
