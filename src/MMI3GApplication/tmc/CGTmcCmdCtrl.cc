/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN14CGTmcComponentD2Ev=0x080753b4 _ZN17CSGTmcCmdCtrlStubD2Ev=0x080f1f14 _ZN21ITmcDataActionHandlerD2Ev=0x080e568c _ZN11CTmcClientsD1Ev=0x0805f374 _ZN9CTmcNamesD1Ev=0x0804d4b0 _ZN20CGTmcMsgQueueManagerD1Ev=0x080e9e64 _ZN21CTmcLocationTableListD1Ev=0x080e40d4 _ZN16CTmcDetailsQueueD1Ev=0x080e8cd4 _ZN20CTmcStorageIdUpdatesC1Ev=0x080f84ec _ZN20CTmcStorageIdUpdatesD1Ev=0x080f84b4 _ZN9CGTmcDatanwEj=0x0807e738 _ZN9CGTmcDataC1ERK9CHBStringP11CTmcDataFSM=0x080eb02c _ZN22CTmcLocationTableEntryC1Ev=0x080e3ae8 _ZZN12CGTmcCmdCtrl18doAddLocationTableERKaS1_RKsRK9CHBStringRKiE5entry=0x09a6c954 _ZGVZN12CGTmcCmdCtrl18doAddLocationTableERKaS1_RKsRK9CHBStringRKiE5entry=0x09a6c94c __tcf_0=0x080e3b20 atexit=0x0804bfac _ZN12CGTmcCmdCtrlD1Ev=0x080e4890 _ZN12CGTmcCmdCtrlD0Ev=0x080e474c _ZTV12CGTmcCmdCtrl=0x093e4678 _ZN14CGTmcComponentC2Ev=0x08075388 _ZN21ITmcDataActionHandlerC2Ev=0x080e5670 _ZN11CTmcDataFSMC1EP21ITmcDataActionHandler=0x080e5b38 _ZN14CTmcMemoryInfoC1Ev=0x080e3484 _ZN17CTmcMessageMemoryC1Ev=0x080f82fc _ZN16CTmcDetailsQueueC1EP20CGTmcMsgQueueManagerP11CTmcDataFSM=0x080e8ff8 _ZN12CGTmcCmdCtrlC1Ev=0x080e414c _ZN9CTmcNamesC1Ev=0x080642b0 _ZN11CTmcClientsC1Ev=0x080e412c _ZN20CGTmcMsgQueueManagerC1Ev=0x080e9f0c _ZN17CSGTmcCmdCtrlStubC2Ev=0x080f1f50 _ZN11CTmcDataFSMnwEj=0x0807e738 _ZN21CTmcLocationTableListC1Ev=0x080e3b00 */
#include "CGTmcCmdCtrl.h"

enum { TRACE_LINES = 8, NO_SUCH_FILE = 2 };
enum { READ_WRITE = 2, ALL_ACCESS = 0777, PROTECTION_READ_WRITE = 0x300, SHARED = 1 };

enum {
    MESSAGE_DETAIL_LOCATION = 5257,
    MESSAGE_DETAIL_EVENT = 5259,
    MESSAGE_DETAIL_POSITION_INFORMATION = 5261,
    MESSAGE_DETAIL_AFFECTED_LOCATION = 5263,
    MESSAGE_DETAIL_ROUTE_INFORMATION = 5265,
    MESSAGE_DETAIL_RECEPTION_INFORMATION = 5268,
    MESSAGE_DETAIL_SOURCE_INFORMATION = 5270
};

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0") __attribute__((const));
extern "C" const char *errorText(int error) __asm__("FUN_080491bc");
extern "C" int openSharedMemory(const char *path, int flags, int mode) __asm__("FUN_080493d0");
extern "C" void *mapMemory(void *address, unsigned length, int protection, int flags, int file, int offset)
    __asm__("FUN_0804a240");
int hbGetPid() __asm__("FUN_0808085c");
int hbLastError() __asm__("FUN_08080a04");

extern int g_messageCount __asm__("d_09a31918");

extern const CHBTraceInfo traceSubscription __asm__("d_09a6c8bc");
extern const CHBTraceInfo traceError __asm__("d_09a6c8c8");
extern const CHBTraceInfo tracePause __asm__("d_09a6c8d4");
extern const CHBTraceInfo traceContinue __asm__("d_09a6c8e0");
extern const CHBTraceInfo traceConnect __asm__("d_09a6c8ec");
extern const CHBTraceInfo traceAddClient __asm__("d_09a6c8f8");
extern const CHBTraceInfo traceUseCount __asm__("d_09a6c904");
extern const CHBTraceInfo traceInit __asm__("d_09a6c910");
extern const CHBTraceInfo traceRefresh __asm__("d_09a6c91c");
extern const CHBTraceInfo traceUpdate __asm__("d_09a6c928");
extern const CHBTraceInfo traceStub __asm__("d_09a6c934");
extern const CHBTraceInfo traceRequest __asm__("d_09a6c940");

extern const char s_currentCountry[] __asm__("s_093e48ec");
extern const char s_notExisting[] __asm__("s_093e49a8");
extern const char s_openFailed[] __asm__("s_093e49d0");
extern const char s_memoryOpened[] __asm__("s_093e49f8");
extern const char s_memoryFailed[] __asm__("s_093e4a28");
extern const char s_increment[] __asm__("s_093e4a60");
extern const char s_incrementPath[] __asm__("s_093e4aa4");
extern const char s_locationReceived[] __asm__("s_093e4ac4");
extern const char s_eventReceived[] __asm__("s_093e4af4");
extern const char s_positionReceived[] __asm__("s_093e4b20");
extern const char s_affectedReceived[] __asm__("s_093e4b5c");
extern const char s_routeReceived[] __asm__("s_093e4b94");
extern const char s_sourceReceived[] __asm__("s_093e4bcc");
extern const char s_receptionReceived[] __asm__("s_093e4c04");
extern const char s_notAvailable[] __asm__("s_093e4c40");
extern const char s_available[] __asm__("s_093e4c54");
extern const char s_valid[] __asm__("s_093e4c64");
extern const char s_notSubscribed[] __asm__("s_093e4c70");
extern const char s_subscribed[] __asm__("s_093e4c88");
extern const char s_newData[] __asm__("s_093e4c9c");
extern const char s_doUpdate[] __asm__("s_093e4cc0");
extern const char s_insertMessage[] __asm__("s_093e4cdc");
extern const char s_insertPath[] __asm__("s_093e4cf4");
extern const char s_updateMessage[] __asm__("s_093e4d1c");
extern const char s_updatePath[] __asm__("s_093e4d34");
extern const char s_removeMessage[] __asm__("s_093e4d5c");
extern const char s_total[] __asm__("s_093e4d74");
extern const char s_locationTables[] __asm__("s_093e4d9c");
extern const char s_line[] __asm__("s_093e4dcc");
extern const char s_responseSourceTable[] __asm__("s_093e4dd0");
extern const char s_requestSourceTable[] __asm__("s_093e4e00");

CGTmcCmdCtrl::~CGTmcCmdCtrl()
{
    for (int i = 0; i < m_clients.count(); i++)
        delete m_clients[i];
    delete m_fsm;
    m_fsm = 0;
}

void CGTmcCmdCtrl::setCurrentCountry(const CTmcCountry &country)
{
    CHBTrace trace(&traceStub);
    trace.info(s_currentCountry, tmcCountryName(country.m_code).c_str(), country.m_name.c_str());
    CSGTmcCmdCtrlStub::setCurrentCountry(country);
}

void CGTmcCmdCtrl::doInit(const CHBString &path, const int &pid, const int &length, const int &offset, const int &address)
{
    CHBTrace trace(&traceInit);
    m_memoryInfo.m_length = length;
    m_memoryInfo.m_offset = offset;
    m_memoryInfo.m_pid = pid;
    m_memoryInfo.m_path = path;
    m_memoryInfo.m_address = address;
    void *memory = (void *)address;
    if (pid != hbGetPid()) {
        int file = openSharedMemory(path.c_str(), READ_WRITE, ALL_ACCESS);
        if (file != -1) {
            memory = mapMemory(0, length, PROTECTION_READ_WRITE, SHARED, file, 0);
        } else {
            if (hbLastError() == NO_SUCH_FILE)
                trace.warning(s_notExisting, path.c_str());
            else
                trace.warning(s_openFailed, path.c_str(), errorText(*__get_errno_ptr()));
            return;
        }
    }
    if (m_memory.initialize(memory, length)) {
        trace.info(s_memoryOpened);
        m_fsm->setMemoryValid(1);
    } else {
        trace.info(s_memoryFailed);
        m_fsm->setMemoryValid(0);
    }
    m_fsm->post(CTmcDataFSM::INITIALIZED);
}

void CGTmcCmdCtrl::doContinue()
{
    CHBTrace trace(&traceContinue);
    if (m_newClients.count())
        m_fsm->post(CTmcDataFSM::NEW_CLIENT);
    if (m_refreshClients.count())
        m_fsm->post(CTmcDataFSM::REFRESH_CLIENT);
}

void CGTmcCmdCtrl::doPause()
{
    CHBTrace trace(&tracePause);
    m_queueManager.requestStop();
}

void CGTmcCmdCtrl::incrementUseCount(const int &storageId, int increment)
{
    CHBTrace trace(&traceUseCount);
    trace.info(s_increment, storageId, increment);
    do {
        m_memory.inserted(storageId, s_incrementPath);
    } while (--increment > 0);
}

void CGTmcCmdCtrl::doReportError(const int &event)
{
    CHBTrace trace(&traceError);
    switch (event) {
    case MESSAGE_DETAIL_LOCATION:
        trace.info(s_locationReceived);
        break;
    case MESSAGE_DETAIL_EVENT:
        trace.info(s_eventReceived);
        break;
    case MESSAGE_DETAIL_POSITION_INFORMATION:
        trace.info(s_positionReceived);
        break;
    case MESSAGE_DETAIL_AFFECTED_LOCATION:
        trace.info(s_affectedReceived);
        break;
    case MESSAGE_DETAIL_ROUTE_INFORMATION:
        trace.info(s_routeReceived);
        break;
    case MESSAGE_DETAIL_SOURCE_INFORMATION:
        trace.info(s_sourceReceived);
        break;
    case MESSAGE_DETAIL_RECEPTION_INFORMATION:
        trace.info(s_receptionReceived);
        break;
    }
}

void CGTmcCmdCtrl::doSetAvailability(const signed char &availability)
{
    int state = -1;
    CHBTrace trace(&traceSubscription);
    switch (availability) {
    case 0:
        trace.info(s_notAvailable);
        break;
    case 1:
        trace.info(s_available);
        state = 0;
        break;
    case 2:
        trace.info(s_valid);
        state = 1;
        break;
    }
    setState(state);
}

void CGTmcCmdCtrl::doSetSubscription(const signed char &subscription)
{
    int reception = 0;
    CHBTrace trace(&traceSubscription);
    switch (subscription) {
    case 0:
        trace.info(s_notSubscribed);
        break;
    case 1:
        trace.info(s_subscribed);
        reception = 1;
        break;
    case 2:
        trace.info(s_newData);
        reception = 2;
        break;
    }
    setReception(reception);
}

void CGTmcCmdCtrl::doUnregisterClients()
{
    for (int i = 0; i < m_clients.count(); i++)
        m_clients[i]->unregisterClient();
}

void CGTmcCmdCtrl::doRequestDetails(const CTmcMessageRequests &requests, const CHBString &name, const int &clientId)
{
    for (int i = 0; i < m_clients.count(); i++) {
        if (m_clients[i]->name() == name)
            m_details.request(m_clients[i], clientId, requests);
    }
}

void CGTmcCmdCtrl::doUpdate(CTmcStorageIdUpdates &updates)
{
    int i = 0;
    CHBTrace trace(&traceUpdate);
    trace.info(s_doUpdate);
    if (!updates.count())
        return;
    for (; i < updates.count(); i++) {
        switch (updates[i].type()) {
        case CTmcStorageIdUpdate::INSERT:
            if (updates[i].storageId(0)) {
                trace.info(s_insertMessage, m_memory.messageId(updates[i].storageId(0)));
                incrementUseCount(updates[i].storageId(0), m_clients.count());
                g_messageCount++;
                m_memory.erased(updates[i].storageId(0), s_insertPath);
            }
            if (updates[i].storageId(1)) {
                trace.info(s_insertMessage, m_memory.messageId(updates[i].storageId(1)));
                incrementUseCount(updates[i].storageId(1), m_clients.count());
                g_messageCount++;
                m_memory.erased(updates[i].storageId(1), s_insertPath);
            }
            break;
        case CTmcStorageIdUpdate::UPDATE:
            if (updates[i].storageId(1)) {
                trace.info(s_updateMessage, m_memory.messageId(updates[i].storageId(1)));
                incrementUseCount(updates[i].storageId(1), m_clients.count());
                m_memory.erased(updates[i].storageId(1), s_updatePath);
            }
            break;
        case CTmcStorageIdUpdate::REMOVE:
            if (updates[i].storageId(0)) {
                trace.info(s_removeMessage, m_memory.messageId(updates[i].storageId(0)));
                g_messageCount--;
            }
            if (updates[i].storageId(1)) {
                trace.info(s_removeMessage, m_memory.messageId(updates[i].storageId(1)));
                g_messageCount--;
            }
            break;
        }
    }
    setMessageCount(g_messageCount);
    trace.info(s_total, g_messageCount);
    for (i = 0; i < m_clients.count(); i++)
        m_clients[i]->update(updates);
}

void CGTmcCmdCtrl::doRefreshAll()
{
    CHBTrace trace(&traceRefresh);
    CGTmcData *client = m_clients.last();
    client->memInit(m_memoryInfo.m_address, m_memoryInfo.m_length, m_memoryInfo.m_pid, m_memoryInfo.m_path,
                    m_memoryInfo.m_offset);
    CTmcStorageIdUpdates updates;
    m_memory.collect(updates);
    m_clients.last()->update(updates);
    m_queueManager.requestContinue();
}

void CGTmcCmdCtrl::doRefreshClient()
{
    CGTmcData *client = 0;
    for (int i = 0; i < m_clients.count(); i++) {
        if (m_clients[i]->name() == m_refreshClients.last()) {
            client = m_clients[i];
            m_refreshClients.removeLast();
            break;
        }
    }
    if (client) {
        CTmcStorageIdUpdates updates;
        m_memory.collect(updates);
        client->update(updates);
        m_queueManager.requestContinue();
    } else {
        m_refreshClients.removeLast();
        m_queueManager.requestContinue();
    }
}

void CGTmcCmdCtrl::setAvailableLocationTables(const CTmcLocationTables &tables)
{
    CHBTrace trace(&traceStub);
    trace.info(s_locationTables, tables.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < tables.count(); i++)
            trace.info(s_line, tables[i].toString().c_str());
    }
    CSGTmcCmdCtrlStub::setAvailableLocationTables(tables);
}

void CGTmcCmdCtrl::responseSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceStub);
    trace.info(s_responseSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    CSGTmcCmdCtrlStub::responseSetTmcSourceTable(table);
}

void CGTmcCmdCtrl::requestSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceRequest);
    trace.info(s_requestSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    m_fsm->onSetTmcSourceTable(table);
    responseSetTmcSourceTable(table);
}

void CGTmcCmdCtrl::doAddClient(const CHBString &name)
{
    CHBTrace trace(&traceAddClient);
    if (m_newClients.find(name) == -1) {
        m_newClients.append(name);
        ITmcDataActionHandler::post(CTmcDataFSM::REGISTER_CLIENT);
    }
}

void CGTmcCmdCtrl::doAddLocationTable(const signed char &country, const signed char &table, const short &version,
                                      const CHBString &name, const int &isMoreFollowing)
{
    static CTmcLocationTableEntry entry;
    entry.m_country = country;
    entry.m_table = table;
    entry.m_version = version;
    entry.m_name = name;
    m_locationTables.append(entry);
    if (!isMoreFollowing) {
        setAvailableLocationTables(m_locationTables);
        if (m_locationTables.count())
            setMessageDirectory(1);
        m_locationTables.clear();
    }
}

void CGTmcCmdCtrl::doConnectClient()
{
    CHBTrace trace(&traceConnect);
    m_clients.append(new CGTmcData(m_newClients.last(), m_fsm));
    m_newClients.removeLast();
}

extern const char s_empty[] __asm__("s_093e4cbc");

static inline CTmcDataFSM *createFSM(ITmcDataActionHandler *handler)
{
    CTmcDataFSM *fsm = new CTmcDataFSM(handler);
    while (0) {
    }
    return fsm;
}

CGTmcCmdCtrl::CGTmcCmdCtrl() : m_fsm(createFSM(this)), m_details(&m_queueManager, m_fsm)
{
    m_memoryInfo.m_length = 0;
    m_memoryInfo.m_offset = 0;
    m_memoryInfo.m_pid = 0;
    m_memoryInfo.m_path = s_empty;
    m_memoryInfo.m_address = 0;
    m_fsm->initialize();
    m_queueManager.initialize(m_fsm);
}
