/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strncpy=0x0804b1ac _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CTmcIdListD1Ev=0x0804d504 _ZN19CTmcStorageIdUpdateC1Eiii=0x080f8880 _ZN20CTmcStorageIdUpdatesC1Ev=0x080f84ec _ZN20CTmcStorageIdUpdatesD1Ev=0x080f84b4 _ZN13CTmcEventPartC1Ev=0x080f7c6c _ZN15CTmcEventPhraseC1Ev=0x080f7d0c _ZN15CTmcStretchListC1Ev=0x080d47d4 _ZN15CTmcStretchListD1Ev=0x080d5254 _ZN11CTmcStretchC1Ev=0x080f7e24 _ZN18CTmcQuantifierListC1Ev=0x080d47b4 _ZN18CTmcQuantifierListD1Ev=0x080d522c _ZN14CTmcQuantifierC1Ev=0x080f7dac _ZN18CHBConvertedStringC1EPKcPK8CHBCodeci=0x081b0848 _ZN18CHBConvertedStringD1Ev=0x081b086c _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "CGTmcMsgQueueManager.h"
#include "CTmcStorageIdUpdates.h"
#include "tmcMsgs.h"

extern "C" void *memcpy(void *, const void *, unsigned);
extern void *clearMemory(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

extern "C" char *strncpy(char *, const char *, unsigned);

struct CTmcSourceSettingData {
    enum { FIRST = 1, LAST = 2, HEADER_SIZE = 20 };

    char m_flags;
    int m_selMask;
    int m_sourceMask;
    char m_uni;
    char m_sourceTmc[3];
    char m_decTmc[3];
    char m_para[257];
};

class CHBCodec;

class CHBConvertedString : public CHBString {
public:
    CHBConvertedString(const char *text, const CHBCodec *codec, int flags);
    ~CHBConvertedString();

private:
    const CHBCodec *m_codec;
};

class CHBTimerEvent {
public:
    const CHBTimer *timer() const { return m_timer; }

private:
    int m_0[5];
    const CHBTimer *m_timer;
};

extern const CHBCodec *tmcTextCodec __asm__("d_09a328e4");
extern int tmcPendingMsgs __asm__("d_09a31924");
extern const CHBTraceInfo traceSend __asm__("d_09a6c9a0");
extern const CHBTraceInfo traceReadUpdates __asm__("d_09a6c9d0");
extern const CHBTraceInfo traceReadNewMsgs __asm__("d_09a6c9dc");
extern const char s_storingFailed[] __asm__("s_093e5bf0");
extern const char s_readingMessages[] __asm__("s_093e5c18");
extern const char s_pendingMsgs[] __asm__("s_093e5c4c");
extern const char s_sharedMemoryParameter[] __asm__("s_093e5c84");
extern const char s_messageStream[] __asm__("s_093e5cb0");
extern const char s_commandResult[] __asm__("s_093e5ce0");
extern const char s_stop[] __asm__("s_093e5d10");
extern const char s_continue[] __asm__("s_093e5d18");
extern const char s_languageChange[] __asm__("s_093e5d24");
extern const char s_metricChange[] __asm__("s_093e5d34");
extern const char s_messageDetail[] __asm__("s_093e5d44");
extern const char s_location[] __asm__("s_093e5d78");
extern const char s_event[] __asm__("s_093e5da8");
extern const char s_positionInformation[] __asm__("s_093e5dd4");
extern const char s_affectedLocations[] __asm__("s_093e5e10");
extern const char s_routeInformation[] __asm__("s_093e5e48");
extern const char s_sourceInformation[] __asm__("s_093e5e80");
extern const char s_currentRouteId[] __asm__("s_093e5ebc");
extern const char s_receptionInformation[] __asm__("s_093e5ef4");
extern const char s_availableSources[] __asm__("s_093e5f34");
extern const char s_sourceEvent[] __asm__("s_093e5f68");
extern const char s_siriusState[] __asm__("s_093e5f98");
extern const char s_error[] __asm__("s_093e5fcc");
extern const char s_unknownType[] __asm__("s_093e5ff4");
extern int isSameTimer(const CHBTimer *a, const CHBTimer *b) __asm__("FUN_080949b0");
extern void onTmcQueueEvent(CTmcMsgQueue *queue, int event, int error) __asm__("FUN_080eac6c");

int CGTmcMsgQueueManager::initialize(CTmcDataFSM *fsm)
{
    if (!fsm)
        return 0;
    m_fsm = fsm;
    m_incoming = CTmcMsgQueue::incoming();
    m_outgoing = CTmcMsgQueue::outgoing();
    if (!m_incoming && CTmcMsgQueue::isValid(0) && !m_outgoing && CTmcMsgQueue::isValid(0))
        return 0;
    if (m_incoming)
        m_incoming->setCallback(onTmcQueueEvent);
    readNewMsgs();
    return 1;
}

void CGTmcMsgQueueManager::onTimer(CHBTimerEvent *event)
{
    if (m_incoming || !CTmcMsgQueue::isValid(0) || m_outgoing || !CTmcMsgQueue::isValid(0)) {
        if (isSameTimer(event->timer(), &m_timer)) {
            CTmcMsgQueue *queue = CTmcMsgQueue::incoming();
            if (queue) {
                queue->setCallback(onTmcQueueEvent);
                readNewMsgs();
            }
        }
    }
}

int CGTmcMsgQueueManager::send(int type, int jobId, const void *data, int size)
{
    CHBTrace trace(&traceSend);
    char *message = new char[size + 8];
    memcpy(message, &jobId, 4);
    memcpy(message + 4, &type, 4);
    memcpy(message + 8, data, size);
    int result = m_outgoing->put(message, size + 8);
    if (result < 0)
        trace.info(s_storingFailed, jobId, size + 8);
    delete[] message;
    return result;
}

int CGTmcMsgQueueManager::requestDetails(const int &msgId, const int &details, int &jobId)
{
    int data[3];
    clearMemory(data, 0, sizeof data);
    jobId = m_jobId;
    data[0] = msgId;
    data[1] = details | 128;
    return send(CTmcMsg::MESSAGE_DETAIL, m_jobId++, data, sizeof data);
}

void CGTmcMsgQueueManager::selectTmcSources(const int &tmcSources)
{
    int data[1];
    clearMemory(data, 0, sizeof data);
    data[0] = tmcSources;
    send(CTmcMsg::SELECT_SOURCES, m_jobId++, data, sizeof data);
}

int CGTmcMsgQueueManager::setTmcSourceTable(const CTmcSourceTable &table)
{
    CTmcSourceSettingData data;
    int result = -7;
    for (int i = 0; i < table.count(); i++) {
        const CTmcSourceSetting &setting = table[i];
        clearMemory(&data, 0, sizeof data);
        data.m_decTmc[0] = setting.m_decTmc[0];
        data.m_decTmc[1] = setting.m_decTmc[1];
        data.m_decTmc[2] = setting.m_decTmc[2];
        data.m_sourceTmc[0] = setting.m_sourceTmc[0];
        data.m_sourceTmc[1] = setting.m_sourceTmc[1];
        data.m_sourceTmc[2] = setting.m_sourceTmc[2];
        data.m_flags = (i == 0 ? CTmcSourceSettingData::FIRST : 0) | (i == table.count() - 1 ? CTmcSourceSettingData::LAST : 0);
        strncpy(data.m_para, setting.m_para.c_str(), setting.m_para.length());
        data.m_selMask = setting.m_selMask;
        data.m_sourceMask = setting.m_sourceMask;
        data.m_uni = setting.m_uni;
        unsigned size = setting.m_para.length() + CTmcSourceSettingData::HEADER_SIZE;
        if (size > sizeof data)
            size = sizeof data;
        result = send(CTmcMsg::SOURCE_SETTING, m_jobId++, &data, size);
        if (result < 0)
            break;
    }
    return result;
}

void CGTmcMsgQueueManager::readUpdates(const CTmcMsgStream *stream, CTmcStorageIdUpdates &updates)
{
    CHBTrace trace(&traceReadUpdates);
    if (!stream)
        return;
    int count = stream->m_count;
    trace.info(s_readingMessages, count);
    for (int i = 0; i < count; i++) {
        int change = CTmcStorageIdUpdate::UNKNOWN;
        if (stream->m_entries[i].m_change == CTmcMsgStream::INSERT)
            change = CTmcStorageIdUpdate::INSERT;
        else if (stream->m_entries[i].m_change == CTmcMsgStream::REMOVE)
            change = CTmcStorageIdUpdate::UPDATE;
        else if (stream->m_entries[i].m_change == CTmcMsgStream::UPDATE)
            change = CTmcStorageIdUpdate::REMOVE;
        if (stream->m_entries[i].m_storageId || stream->m_entries[i].m_newStorageId)
            updates.append(CTmcStorageIdUpdate(change, stream->m_entries[i].m_storageId,
                                               stream->m_entries[i].m_newStorageId));
    }
}

void CGTmcMsgQueueManager::readNewMsgs()
{
    CHBTrace trace(&traceReadNewMsgs);
    tmcPendingMsgs = pendingMsgs();
    trace.info(s_pendingMsgs, tmcPendingMsgs);
    while (tmcPendingMsgs > 0) {
        tmcPendingMsgs--;
        const CTmcMsg *msg = nextMsg();
        if (!msg)
            break;
        switch (msg->m_type) {
        case CTmcMsg::SHARED_MEMORY_PARAMETER: {
            const CTmcMsgSharedMemory *parameter = static_cast<const CTmcMsgSharedMemory *>(msg);
            trace.info(s_sharedMemoryParameter);
            m_fsm->onInit(parameter->m_path, parameter->m_pid, parameter->m_length, parameter->m_offset,
                          parameter->m_address);
            break;
        }
        case CTmcMsg::MESSAGE_STREAM: {
            trace.info(s_messageStream);
            CTmcStorageIdUpdates updates;
            readUpdates(static_cast<const CTmcMsgStream *>(msg), updates);
            m_fsm->onUpdate(updates);
            break;
        }
        case CTmcMsg::CURRENT_COUNTRY: {
            const CTmcMsgCurrentCountry *country = static_cast<const CTmcMsgCurrentCountry *>(msg);
            m_fsm->onCurrentCountry(country->m_country, country->m_countryCode);
            break;
        }
        case CTmcMsg::LOCATION_TABLE: {
            const CTmcMsgLocationTable *table = static_cast<const CTmcMsgLocationTable *>(msg);
            m_fsm->onLocationTable(table->m_countryCode, table->m_tableNumber, table->m_ccalpha2, table->m_countryName,
                                   table->m_countDown);
            break;
        }
        case CTmcMsg::COMMAND_RESULT:
            trace.info(s_commandResult);
            switch (static_cast<const CTmcMsgCommandResult *>(msg)->m_command) {
            case CTmcMsgCommandResult::STOP:
                trace.info(s_stop);
                m_fsm->onStopNC();
                break;
            case CTmcMsgCommandResult::CONTINUE:
                trace.info(s_continue);
                m_fsm->onContinueNC();
                break;
            case CTmcMsgCommandResult::LANGUAGE_CHANGE:
                trace.info(s_languageChange);
                m_fsm->onLangMetricChange();
                break;
            case CTmcMsgCommandResult::METRIC_CHANGE:
                trace.info(s_metricChange);
                m_fsm->onLangMetricChange();
                break;
            }
            break;
        case CTmcMsg::MESSAGE_DETAIL_RESULT: {
            const CTmcMsgDetail *detail = static_cast<const CTmcMsgDetail *>(msg);
            trace.info(s_messageDetail);
            m_fsm->onMsgDetails(detail->m_messageId, detail->m_jobId, detail->m_error);
            break;
        }
        case CTmcMsg::LOCATION: {
            const CTmcMsgText *location = static_cast<const CTmcMsgText *>(msg);
            trace.info(s_location);
            CTmcEventPart data;
            data.m_kind = location->m_kind;
            data.m_text = CHBConvertedString(location->m_text, tmcTextCodec, 0);
            data.m_group = location->m_code;
            m_fsm->onLocationDetails(data, location->m_countDown, location->m_messageId, location->m_jobId);
            break;
        }
        case CTmcMsg::EVENT: {
            const CTmcMsgText *event = static_cast<const CTmcMsgText *>(msg);
            trace.info(s_event);
            CTmcEventPhrase data;
            data.m_text = CHBConvertedString(event->m_text, tmcTextCodec, 0);
            data.m_code = event->m_code;
            data.m_kind = event->m_kind;
            m_fsm->onEventDetails(data, event->m_countDown, event->m_messageId, event->m_jobId);
            break;
        }
        case CTmcMsg::POSITION_INFORMATION: {
            const CTmcMsgPositionInformation *position = static_cast<const CTmcMsgPositionInformation *>(msg);
            trace.info(s_positionInformation);
            CTmcStretchList stretches;
            CTmcStretch stretch;
            for (int i = 0; i < position->m_count; i++) {
                stretch.m_end = position->m_end[i];
                stretch.m_begin = position->m_begin[i];
                stretches.append(stretch);
            }
            m_fsm->onPositionInformationDetails(stretches, position->m_messageId, position->m_jobId);
            break;
        }
        case CTmcMsg::AFFECTED_LOCATIONS: {
            const CTmcMsgAffectedLocations *affected = static_cast<const CTmcMsgAffectedLocations *>(msg);
            trace.info(s_affectedLocations);
            CTmcQuantifierList locations;
            CTmcQuantifier location;
            for (int i = 0; i < affected->m_count; i++) {
                location.m_code = affected->m_locations[i].m_code;
                location.m_value = affected->m_locations[i].m_value;
                locations.append(location);
            }
            m_fsm->onAffectedLocationDetails(locations, affected->m_messageId, affected->m_jobId);
            break;
        }
        case CTmcMsg::ROUTE_INFORMATION: {
            const CTmcMsgRouteInformation *route = static_cast<const CTmcMsgRouteInformation *>(msg);
            trace.info(s_routeInformation);
            m_fsm->onRouteInformationDetails(route->m_routeId, route->m_expectedDelay, route->m_expectedVelocity,
                                             route->m_startDistance, route->m_endDistance, route->m_lastExitPosition,
                                             route->m_messageId, route->m_jobId);
            break;
        }
        case CTmcMsg::SOURCE_INFORMATION: {
            const CTmcMsgSourceInformation *source = static_cast<const CTmcMsgSourceInformation *>(msg);
            trace.info(s_sourceInformation);
            CHBConvertedString provider(source->m_provider, tmcTextCodec, 0);
            m_fsm->onSourceInformationDetails(provider, source->m_source, source->m_messageId, source->m_jobId);
            break;
        }
        case CTmcMsg::CURRENT_ROUTE_ID:
            trace.info(s_currentRouteId);
            m_fsm->onCurrentRouteId(static_cast<const CTmcMsgCurrentRouteId *>(msg)->m_routeId);
            break;
        case CTmcMsg::RECEPTION_INFORMATION: {
            const CTmcMsgReceptionInformation *reception = static_cast<const CTmcMsgReceptionInformation *>(msg);
            trace.info(s_receptionInformation);
            m_fsm->onReceptionInformationDetails(reception->m_firstRx, reception->m_lastRx, reception->m_expire,
                                                 reception->m_localTime, reception->m_messageId, reception->m_jobId);
            break;
        }
        case CTmcMsg::AVAILABLE_SOURCES:
            trace.info(s_availableSources);
            m_fsm->onAvailableTmcSources(static_cast<const CTmcMsgSources *>(msg)->m_sources);
            break;
        case CTmcMsg::SOURCE_EVENT:
            trace.info(s_sourceEvent);
            m_fsm->onTmcSourceEvent(static_cast<const CTmcMsgSourceEvent *>(msg)->m_event);
            break;
        case CTmcMsg::SIRIUS_STATE: {
            const CTmcMsgSiriusState *sirius = static_cast<const CTmcMsgSiriusState *>(msg);
            trace.info(s_siriusState);
            if (sirius->m_state == CTmcMsgSiriusState::ACTIVE)
                m_fsm->onTmcSiriusStateEvent(2);
            else if (sirius->m_state == CTmcMsgSiriusState::NO_SUBSCRIPTION)
                m_fsm->onTmcSiriusStateEvent(1);
            else
                m_fsm->onTmcSiriusStateEvent(0);
            break;
        }
        case CTmcMsg::SELECTED_SOURCES:
            m_fsm->onSelectedTmcSources(static_cast<const CTmcMsgSources *>(msg)->m_sources);
            break;
        case CTmcMsg::ERROR: {
            const CTmcMsgError *error = static_cast<const CTmcMsgError *>(msg);
            trace.info(s_error, error->m_orderType);
            m_fsm->onReceivedError(error->m_orderType);
            break;
        }
        case CTmcMsg::SELECT_SOURCES_RESULT:
        case 5112:
        case 5114:
        case 5117:
            break;
        default:
            trace.info(s_unknownType, msg->m_type);
            break;
        }
        if (releaseMsg() < 0)
            break;
    }
}
