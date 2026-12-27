/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tmc -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGTmcCentralBuilder4SGTmcnwEj=0x0807e738 _ZN25CGTmcCentralBuilder4SGTmcC1EP21CGTmcShm2SGTmcDevCtrl=0x080debf0 _ZN21CGTmcShm2SGTmcDevCtrlC1EP17CTmcDevCtrlConfig=0x080d58bc _ZN21CGTmcShm2SGTmcDevCtrlD1Ev=0x080d5744 _ZN21CGTmcShm2SGTmcDevCtrlD0Ev=0x080d5544 _ZTV21CGTmcShm2SGTmcDevCtrl=0x093e27ec _ZTV16CTmcDataListener=0x093e2408 _ZdlPv=0x0807e414 _ZN17CSGTmcDevCtrlStubC2Ev=0x0810d814 _ZN17CSGTmcDevCtrlStubD2Ev=0x0810d7c0 _ZN14CGTmcComponentC2Ev=0x08075388 _ZN14CGTmcComponentD2Ev=0x080753b4 _ZN23CSGTmcCmdCtrlClientBaseC2EPv=0x080f1750 _ZN23CSGTmcCmdCtrlClientBaseD2Ev=0x080f17bc _ZN16CTmcDataListenerD2Ev=0x080d2f20 _ZN15CGTmcNavDevCtrlC2Ei=0x080f90e4 _ZN15CGTmcNavDevCtrlD2Ev=0x080d4320 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN19CTmcBuilderListenerC2Ev=0x080d4348 _ZN19CTmcBuilderListenerD2Ev=0x080d4360 _ZN21CTmcReferenceProviderC2Ev=0x080f8f2c _ZN16CTmcSourceHandleC1Ev=0x080d4244 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN18CTmcRequestHandlesC1Ev=0x08099b5c _ZN18CTmcRequestHandlesD1Ev=0x080728e0 _ZN13CTmcDirectoryC1Ev=0x080d5024 _ZN13CTmcDirectoryD1Ev=0x080d509c _ZN19CTmcSourceSelectionC1Ev=0x080d4ce8 _ZN20CTmcSourceSelectionsC1Ev=0x080d4dbc _ZN20CTmcSourceSelectionsD1Ev=0x080d50c4 _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN15CTmcSourceEntryC1Ev=0x080d4d00 _ZN17CTmcSourceEntriesC1Ev=0x080d4d3c _ZN17CTmcSourceEntriesD1Ev=0x080d5120 _ZN19CTmcMessageDataListC1Ev=0x080d5a44 _ZN19CTmcMessageDataListD1Ev=0x080d53f4 _ZN9CTmcEventC1Ev=0x080f454c _ZN9CTmcEventD1Ev=0x080d5454 _ZN15CTmcMessageDataC1EiiiitRK9CHBStringS2_S2_RK17CTmcEventPartListRK19CTmcEventPhraseListRK18CTmcQuantifierListRK15CTmcStretchListRK17CTmcReceptionInfoS2_ittiii=0x080f6c5c _ZN15CTmcMessageDataD1Ev=0x080d538c */
#include "CGTmcShm2SGTmcDevCtrl.h"

enum { TRACE_LINES = 8, TRACE_DEBUG = 64, ATTRIBUTE_VALID = 2, UPDATE_INTERVAL = 1000, MINIMUM_DISTANCE = 1000 };

enum {
    FLAG_ON_ROUTE = 128,
    FLAG_EXTREMELY_URGENT = 64,
    FLAG_URGENT = 32,
    FLAG_ROUTE_CALCULATION = 16,
    FLAG_BOTH_DIRECTIONS = 8
};

extern const CHBTraceInfo traceDevice __asm__("d_09a6c7f0");
extern const CHBTraceInfo traceClient __asm__("d_09a6c7fc");
extern const CHBTraceInfo traceStub __asm__("d_09a6c808");
extern const CHBTraceInfo traceRequest __asm__("d_09a6c814");

extern const char s_alive[] __asm__("s_093e2ed8");
extern const char s_clientName[] __asm__("s_093e306c");
extern const char s_shutdown[] __asm__("s_093e3050");
extern const char s_requestSources[] __asm__("s_093e2ef0");
extern const char s_currentCountry[] __asm__("s_093e2f28");
extern const char s_countryUpdate[] __asm__("s_093e2f70");
extern const char s_stateUpdate[] __asm__("s_093e2f98");
extern const char s_noTmcList[] __asm__("s_093e301c");
extern const char s_dumpList[] __asm__("s_093e3034");
extern const char s_storageId[] __asm__("s_093e304c");
extern const char s_messageDirectory[] __asm__("s_093e307c");
extern const char s_directoryEntry[] __asm__("s_093e30a0");
extern const char s_responseSourceTable[] __asm__("s_093e30dc");
extern const char s_line[] __asm__("s_093e3100");
extern const char s_tablesUpdate[] __asm__("s_093e3104");
extern const char s_tableLine[] __asm__("s_093e313c");
extern const char s_locationTables[] __asm__("s_093e3144");
extern const char s_responseMessages[] __asm__("s_093e3168");
extern const char s_messageLine[] __asm__("s_093e3198");
extern const char s_requestSourceTable[] __asm__("s_093e319c");
extern const char s_sourceTableSet[] __asm__("s_093e31c0");
extern const char s_setDetails[] __asm__("s_093e31f0");
extern const char s_messageStorageId[] __asm__("s_093e322c");
extern const char s_noDirectoryElement[] __asm__("s_093e323c");
extern const char s_invalidTimer[] __asm__("s_093e3328");
extern const char s_updateSize[] __asm__("s_093e3344");
extern const char s_insert[] __asm__("s_093e3358");
extern const char s_notInserted[] __asm__("s_093e3360");
extern const char s_replace[] __asm__("s_093e3374");
extern const char s_notFound[] __asm__("s_093e3388");
extern const char s_remove[] __asm__("s_093e33a0");
extern const char s_noOperation[] __asm__("s_093e33a8");
extern const char s_wrongType[] __asm__("s_093e33c4");

const char *const &telephonyDeviceNameRef() __asm__("FUN_0804d424");
void connectTmcClient(CSGTmcCmdCtrlClientBase &client, const CHBString &name, int hierarchy) __asm__("FUN_080d42ec");
void selectTmcSources(CSGTmcCmdCtrlClientBase &client, const CTmcSourceHandle &sources) __asm__("FUN_080d2f8c");
int setTmcSourceTable(CSGTmcCmdCtrlClientBase &client, const CTmcSourceTable &table) __asm__("FUN_080d2fc0");
CTmcSourceEntries toSourceTable(const CTmcSourceSelections &selections) __asm__("FUN_080d6da0");
CTmcSourceSelections toSourceSelections(const CTmcSourceTable &table) __asm__("FUN_080d70fc");

CGTmcShm2SGTmcDevCtrl::CGTmcShm2SGTmcDevCtrl(CTmcDevCtrlConfig *config)
    : CSGTmcCmdCtrlClientBase((void *)s_clientName), CGTmcNavDevCtrl(MINIMUM_DISTANCE), m_dataHandler(0), m_shmReader(0),
      m_tmcList(0), m_isUpdatePending(0), m_timer(this), m_isUpdateDelayed(0), m_isTimerRunning(0), m_details(0),
      m_useDataHandler(config->useDataHandler()), m_maximumCount(config->maximumCount())
{
    m_tmcList = config->tmcList();
    initialize();
}

CGTmcShm2SGTmcDevCtrl::~CGTmcShm2SGTmcDevCtrl()
{
    CHBTrace trace(&traceDevice);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_shutdown);
    delete m_builder;
    delete m_tmcList;
}

void CGTmcShm2SGTmcDevCtrl::initialize()
{
    CHBTrace trace(&traceDevice);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_alive);
    {
        CHBString name(telephonyDeviceNameRef());
        connectTmcClient(client(), name, -2);
    }
    m_builder = new CGTmcCentralBuilder4SGTmc(this);
    client().request(0xc0000000, 1);
    client().request(0xc0000002, 1);
    client().request(0xc0000003, 1);
    client().request(0xc0000006, 1);
    client().request(0xc0000001, 1);
}

void CGTmcShm2SGTmcDevCtrl::requestSetTmcSources(const int &sources)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_requestSources, sources);
    m_sources = tmcSourceHandle(sources);
    selectTmcSources(client(), m_sources);
}

void CGTmcShm2SGTmcDevCtrl::setCurrentCountry(unsigned short country)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_currentCountry, tmcCountryName(country).c_str());
    CSGTmcDevCtrlStub::setCurrentCountry(country);
}

void CGTmcShm2SGTmcDevCtrl::onCurrentCountryUpdate(const CTmcCountry &country, const int &state)
{
    CHBTrace trace(&traceClient);
    if (state == ATTRIBUTE_VALID) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_countryUpdate, tmcCountryName(country.code()).c_str(), country.m_name.c_str());
        if (m_builder)
            m_builder->setCurrentCountry(country.code());
        setCurrentCountry(country.code());
        setCountryName(country.m_name);
    }
}

void CGTmcShm2SGTmcDevCtrl::onStateUpdate(const char &value, const int &state)
{
    CHBTrace trace(&traceClient);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_stateUpdate, value);
    if (state == ATTRIBUTE_VALID) {
        switch (value) {
        case 0:
            setState(0);
            break;
        case 1:
        case 2:
            setState(1);
            break;
        }
    }
}

int CGTmcShm2SGTmcDevCtrl::getMessageDirectoryElement(const int &storageId, CTmcDirectoryEntry &entry) const
{
    if (!m_shmReader)
        return 0;
    int messageId = m_shmReader->messageId(storageId);
    if (!messageId)
        return 0;
    entry.m_messageId = messageId;
    unsigned short table;
    m_shmReader->readLocationTable(storageId, table);
    unsigned short kind;
    m_shmReader->readKind(storageId, kind);
    entry.m_generalArea = table << 8 | kind;
    unsigned short changeCount = 0;
    m_shmReader->readChangeCount(storageId, changeCount);
    entry.m_changeCount = changeCount;
    int isSet;
    int flags = 0;
    m_shmReader->readOnRoute(storageId, isSet);
    if (isSet)
        flags = FLAG_ON_ROUTE;
    m_shmReader->readExtremelyUrgent(storageId, isSet);
    if (isSet)
        flags |= FLAG_EXTREMELY_URGENT;
    m_shmReader->readUrgent(storageId, isSet);
    if (isSet)
        flags |= FLAG_URGENT;
    m_shmReader->readRouteCalculationAffected(storageId, isSet);
    if (isSet)
        flags |= FLAG_ROUTE_CALCULATION;
    m_shmReader->readOppositeDirection(storageId, isSet);
    if (isSet)
        flags |= FLAG_BOTH_DIRECTIONS;
    entry.m_flags = flags;
    return 1;
}

void CGTmcShm2SGTmcDevCtrl::dumpTmcList()
{
    CHBTrace trace(&traceDevice);
    if (!m_tmcList) {
        trace.error(s_noTmcList);
        return;
    }
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_dumpList, m_tmcList->count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < m_tmcList->count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_storageId, m_tmcList->storageIdAt(i));
        }
    }
}

void CGTmcShm2SGTmcDevCtrl::setMessageDirectory(const CTmcDirectory &directory)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_messageDirectory, directory.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < directory.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_directoryEntry, i, directory[i].messageId(), directory[i].generalArea(), directory[i].changeCount(), directory[i].flags());
        }
    }
    CSGTmcDevCtrlStub::setMessageDirectory(directory);
}

void CGTmcShm2SGTmcDevCtrl::responseSetTmcSourceTable(const CTmcSourceSelections &selections)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_responseSourceTable, selections.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < selections.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_line, selections[i].toString().c_str());
        }
    }
    CSGTmcDevCtrlStub::responseSetTmcSourceTable(selections);
}

void CGTmcShm2SGTmcDevCtrl::onAvailableLocationTablesUpdate(const CTmcLocationTables &tables, const int &state)
{
    CHBTrace trace(&traceClient);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_tablesUpdate, tables.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < tables.count(); i++)
            trace.info(s_tableLine, tables[i].toString().c_str());
    }
    if (state == ATTRIBUTE_VALID)
        setAvailableLocationTables(tables);
}

void CGTmcShm2SGTmcDevCtrl::setAvailableLocationTables(const CTmcLocationTables &tables)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_locationTables, tables.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < tables.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_line, tables[i].toString().c_str());
        }
    }
    CSGTmcDevCtrlStub::setAvailableLocationTables(tables);
}

void CGTmcShm2SGTmcDevCtrl::responseGetMessages(const CTmcMessageDataList &messages)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_responseMessages, messages.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < messages.count(); i++) {
            if (trace.isEnabled(TRACE_LINES)) {
                int written = 0;
                CTmcStringList lines;
                messages[i].dump(lines);
                for (int line = 0; line < lines.count(); line++) {
                    trace.info(s_messageLine, lines[line].c_str());
                    written++;
                }
            } else {
                bool isDone = false;
                while (!isDone) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_messageLine, messages[i].toString().c_str());
                    isDone = true;
                }
            }
        }
    }
    CSGTmcDevCtrlStub::responseGetMessages(messages);
}

CTmcSourceEntries toSourceTable(const CTmcSourceSelections &selections)
{
    CTmcSourceSelection selection;
    CTmcSourceEntry entry;
    CTmcSourceEntries entries;
    for (int i = 0; i < selections.count(); i++) {
        selection = selections[i];
        entry.m_decoder[0] = selection.m_decoder[0];
        entry.m_decoder[1] = selection.m_decoder[1];
        entry.m_decoder[2] = selection.m_decoder[2];
        entry.m_parameter = selection.m_parameter;
        entry.m_selectionMask = selection.m_selectionMask;
        entry.m_sourceMask = selection.m_sourceMask;
        entry.m_source[0] = selection.m_source[0];
        entry.m_source[1] = selection.m_source[1];
        entry.m_source[2] = selection.m_source[2];
        entry.m_isUnicode = selection.m_isUnicode;
        entries.append(entry);
    }
    return entries;
}

CTmcSourceSelections toSourceSelections(const CTmcSourceTable &table)
{
    CTmcSourceEntry entry;
    CTmcSourceSelection selection;
    CTmcSourceSelections selections;
    for (int i = 0; i < table.count(); i++) {
        entry = table[i];
        selection.m_decoder[0] = entry.m_decoder[0];
        selection.m_decoder[1] = entry.m_decoder[1];
        selection.m_decoder[2] = entry.m_decoder[2];
        selection.m_parameter = entry.m_parameter;
        selection.m_selectionMask = entry.m_selectionMask;
        selection.m_sourceMask = entry.m_sourceMask;
        selection.m_source[0] = entry.m_source[0];
        selection.m_source[1] = entry.m_source[1];
        selection.m_source[2] = entry.m_source[2];
        selection.m_isUnicode = entry.m_isUnicode;
        selections.append(selection);
    }
    return selections;
}

void CGTmcShm2SGTmcDevCtrl::requestSetTmcSourceTable(const CTmcSourceSelections &selections)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_requestSourceTable, selections.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < selections.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_line, selections[i].toString().c_str());
        }
    }
    setTmcSourceTable(client(), toSourceTable(selections));
}

void CGTmcShm2SGTmcDevCtrl::responseTmcCmdCtrl_SetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceClient);
    trace.info(s_sourceTableSet, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_line, table[i].toString().c_str());
        }
    }
    responseSetTmcSourceTable(toSourceSelections(table));
}

void CGTmcShm2SGTmcDevCtrl::updateMessageDirectory()
{
    CHBTrace trace(&traceDevice);
    if (!m_tmcList) {
        trace.error(s_noTmcList);
        return;
    }
    if (m_isTimerRunning) {
        m_isUpdateDelayed = 1;
    } else {
        m_isUpdateDelayed = 0;
        CTmcDirectory directory;
        int count = m_maximumCount >= 0 ? (m_maximumCount < m_tmcList->count() ? m_maximumCount : m_tmcList->count()) : m_tmcList->count();
        for (int i = 0; i < count; i++) {
            CTmcDirectoryEntry entry;
            int storageId = m_tmcList->storageIdAt(i);
            if (getMessageDirectoryElement(storageId, entry))
                directory.append(entry);
            else
                trace.warning(s_noDirectoryElement);
        }
        setMessageDirectory(directory);
        dumpTmcList();
        m_timer.start(UPDATE_INTERVAL, 1);
        m_isTimerRunning = 1;
    }
}

void CGTmcShm2SGTmcDevCtrl::onTimer(const CHBTimerEvent &event)
{
    CHBTrace trace(&traceDevice);
    if (*event.m_timer == m_timer) {
        m_isTimerRunning = 0;
        if (m_isUpdateDelayed)
            updateMessageDirectory();
        return;
    }
    trace.warning(s_invalidTimer);
}

void CGTmcShm2SGTmcDevCtrl::onReferenceChanged(const CTmcReferencePosition &position)
{
    CHBTrace trace(&traceDevice);
    if (!m_tmcList) {
        trace.error(s_noTmcList);
        return;
    }
    m_position = position;
    m_tmcList->update(context());
    updateMessageDirectory();
}

void CGTmcShm2SGTmcDevCtrl::updateMsg(CTmcStorageIdUpdates &updates)
{
    CHBTrace trace(&traceDevice);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_updateSize, updates.count());
    if (!m_dataHandler || !m_tmcList || !m_shmReader)
        return;
    for (int i = 0; i < updates.count(); i++) {
        const CTmcStorageIdUpdate &update = updates[i];
        switch (update.type()) {
        case CTmcStorageIdUpdate::INSERT:
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                if (storageId) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_insert, storageId);
                    if (m_tmcList->insert(storageId, context())) {
                        if (m_maximumCount > -1) {
                            if (m_maximumCount > m_tmcList->find(storageId))
                                m_isUpdatePending = 1;
                        } else {
                            m_isUpdatePending = 1;
                        }
                    } else {
                        trace.warning(s_notInserted, storageId);
                    }
                }
            }
            break;
        case CTmcStorageIdUpdate::UPDATE: {
            int storageId = update.storageId(0);
            int newStorageId = update.storageId(1);
            bool isValid = storageId != 0 & newStorageId != 0;
            if (isValid) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_replace, storageId, newStorageId);
                int position = m_tmcList->find(storageId);
                if (position >= 0) {
                    m_tmcList->erase(position);
                    if (m_maximumCount > -1) {
                        if (m_maximumCount > position)
                            m_isUpdatePending = 1;
                    } else {
                        m_isUpdatePending = 1;
                    }
                } else {
                    trace.warning(s_notFound, storageId);
                }
                if (m_tmcList->insert(newStorageId, context())) {
                    if (m_maximumCount > -1) {
                        if (m_maximumCount > m_tmcList->find(newStorageId))
                            m_isUpdatePending = 1;
                    } else {
                        m_isUpdatePending = 1;
                    }
                } else {
                    trace.warning(s_notInserted, newStorageId);
                }
            }
            break;
        }
        case CTmcStorageIdUpdate::REMOVE:
            for (int j = 0; j < update.count(); j++) {
                int storageId = update.storageId(j);
                if (storageId) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_remove, storageId);
                    int position = m_tmcList->find(storageId);
                    if (position >= 0) {
                        m_tmcList->erase(position);
                        if (m_maximumCount > -1) {
                            if (m_maximumCount > position)
                                m_isUpdatePending = 1;
                        } else {
                            m_isUpdatePending = 1;
                        }
                    } else {
                        trace.warning(s_notFound, storageId);
                    }
                }
            }
            break;
        case CTmcStorageIdUpdate::UNKNOWN:
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_noOperation);
            break;
        default:
            trace.warning(s_wrongType, update.type());
            break;
        }
    }
    if (m_isUpdatePending) {
        m_isUpdatePending = 0;
        updateMessageDirectory();
    }
}

void CGTmcShm2SGTmcDevCtrl::onMessages(const CTmcEventList &events, const CTmcIdList &storageIds)
{
    CHBTrace trace(&traceDevice);
    if (trace.isEnabled(TRACE_DEBUG)) {
        int count = events.size();
        int idCount = storageIds.count();
        int request = m_requests[0];
        trace.debug(s_setDetails, count, idCount, request);
    }
    CTmcMessageDataList messages;
    CTmcEvent message;
    CTmcDirectoryEntry entry;
    for (int i = 0; i < events.size(); i++) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_messageStorageId, storageIds[i]);
        bool isShort = true;
        if (trace.isEnabled(TRACE_LINES)) {
            isShort = false;
            CTmcStringList lines;
            events[i].dump(lines);
            for (int line = 0; line < lines.count(); line++)
                trace.info(s_messageLine, lines[line].c_str());
        }
        if (isShort && trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_messageLine, events[i].toString().c_str());
        message = events[i];
        int storageId = storageIds[i];
        if (!getMessageDirectoryElement(storageId, entry))
            trace.warning(s_noDirectoryElement);
        unsigned short country = message.countryCode();
        CHBString countryName = tmcCountryName(country);
        CTmcMessageData data(entry.m_messageId, entry.m_generalArea, entry.m_changeCount, entry.m_flags,
                             message.countryCode(), countryName, message.areaName(), message.roadName(),
                             message.parts(), message.phrases(), message.quantifiers(), message.stretches(),
                             message.receptionInfo(), message.providerName(), message.routeId(), message.length(),
                             message.averageSpeed(), message.distance(), message.distanceToEnd(),
                             message.lastExit());
        messages.append(data);
    }
    releaseRequestHandle(m_requests[0]);
    responseGetMessages(messages);
    m_requests.erase(0, 0);
}
