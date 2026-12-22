/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN15CTmcStorageBaseC2Ev=0x080d45b8 _ZN15CTmcStorageBaseD2Ev=0x080d45d4 _ZN28CSGTmcWindowClientClientBaseC2EPv=0x080eb530 _ZN28CSGTmcWindowClientClientBaseD2Ev=0x080eb59c _ZN16CTmcDataListenerD2Ev=0x080d2f20 _ZTV16CTmcDataListener=0x093e2408 _ZN19CTmcMessageRequestsC1Ev=0x080d3984 _ZN19CTmcMessageRequestsD1Ev=0x080d3768 _ZN15CTmcWindowPanesC1Ev=0x080e05a0 _ZN15CTmcWindowPanesD1Ev=0x080e05c0 _ZN10CTmcIdListC1Ev=0x08073e7c _ZN10CTmcIdListD1Ev=0x0804d504 _ZN17CTmcEventCodeListC1Ei=0x080dd584 _ZN17CTmcEventCodeListD1Ev=0x080dd418 _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN13CTmcEventListC1Ev=0x080dd394 _ZN13CTmcEventListD1Ev=0x080dd230 _ZN14CTmcWindowPaneC1EiiRK10CTmcIdList=0x080e061c _ZN11CTmcMessageC1Ev=0x080f814c _ZN11CTmcMessageD1Ev=0x080d45aa _ZN15CTmcWindowItemsC1Ei=0x080e0994 _ZN15CTmcWindowItemsD1Ev=0x080e0528 _ZN14CTmcWindowItemC1ERK10CTmcIdListRK14CTmcMessageIdsRK9CTmcEvent=0x080f42bc _ZN14CTmcWindowItemD1Ev=0x080f419c _ZN18CGTmcWindowHandlerC1ERK9CHBStringP8CTmcTaskiiP16CGTmcDataHandleriP11CPTmcConfig=0x080e08a8 _ZN18CGTmcWindowHandlerD1Ev=0x080e0798 _ZN18CGTmcWindowHandlerD0Ev=0x080e065c _ZTV18CGTmcWindowHandler=0x093e3f40 */
#include "CGTmcWindowHandler.h"
#include "CHBTrace.h"
#include "CTmcSharedMemory.h"

enum { TRACE_LINES = 8, TRACE_DEBUG = 64, MAXIMUM_STORAGE_IDS = 3 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceWindow __asm__("d_09a6c898");
extern const char s_file[] __asm__("s_093e403c");
extern const char s_destroyed[] __asm__("s_093e40c0");
extern const char s_noStorage[] __asm__("s_093e40d8");
extern const char s_dumping[] __asm__("s_093e40f8");
extern const char s_line[] __asm__("s_093e4120");
extern const char s_windowPane[] __asm__("s_093e4124");
extern const char s_setWindow[] __asm__("s_093e4140");
extern const char s_messageId[] __asm__("s_093e4180");

int CSGTmcWindowClientClientBase::setWindowPane(const CTmcEventList &events, int first, int offset, int count)
{
    if (m_broker)
        return m_broker->setWindowPane(this, events, first, offset, count);
    hbAssertFailed(250, s_file);
    return 0;
}

CGTmcWindowHandler::CGTmcWindowHandler(const CHBString &name, CTmcTask *task, int id, int index,
                                       CGTmcDataHandler *dataHandler, int size, CPTmcConfig *config)
    : CSGTmcWindowClientClientBase((void *)name.c_str()), m_offset(0), m_size(0), m_storage(0), m_index(index),
      m_dataHandler(dataHandler), m_isChanged(0), m_memory(0), m_context(0), m_paneOffset(0), m_isDetailed(size),
      m_config(config), m_eventCodes(0)
{
    if (task)
        m_storage = task->createStorage(id, this);
}

CGTmcWindowHandler::~CGTmcWindowHandler()
{
    CHBTrace trace(&traceWindow);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_destroyed);
    delete m_storage;
    m_storage = 0;
    m_memory = 0;
    m_dataHandler = 0;
}

void CGTmcWindowHandler::setSource(CTmcSource *source, int position)
{
    if (m_storage) {
        m_storage->setSource(source, position);
        m_memory = (CTmcSharedMemory *)source;
    }
}

int CGTmcWindowHandler::insert(const int &storageId, int context)
{
    if (m_storage) {
        int inserted = m_storage->insert(storageId, context);
        if (inserted)
            m_isChanged = 1;
        return inserted;
    }
    return 0;
}

int CGTmcWindowHandler::update(int context)
{
    if (m_storage) {
        int updated = m_storage->update(context);
        if (updated)
            m_isChanged = 1;
        return updated;
    }
    return 0;
}

void CGTmcWindowHandler::items(int first, int count, CTmcEntryList &result, int context)
{
    if (m_storage) {
        int maximum = m_config->maximumMessages();
        if (maximum == -1) {
            m_storage->items(first, count, result, context);
        } else if (first < maximum) {
            if (first + count > maximum)
                count = maximum - first;
            m_storage->items(first, count, result, context);
        }
    }
}

void CGTmcWindowHandler::clear()
{
    if (m_storage)
        m_storage->clear();
    m_isChanged = 1;
}

bool CGTmcWindowHandler::erase(int position)
{
    if (m_storage) {
        bool erased = m_storage->erase(position);
        if (erased)
            m_isChanged = 1;
        return erased;
    }
    return 0;
}

int CGTmcWindowHandler::eraseId(const int &storageId)
{
    if (m_storage) {
        int erased = m_storage->eraseId(storageId);
        if (erased)
            m_isChanged = 1;
        return erased;
    }
    return 0;
}

int CGTmcWindowHandler::eraseAll(const CTmcIdList &storageIds)
{
    for (int i = 0; i < storageIds.count(); i++) {
        const int &storageId = ((CTmcIdList &)storageIds)[i];
        eraseId(storageId);
    }
    return m_isChanged;
}

int CGTmcWindowHandler::updateOffset()
{
    int position = 0;
    int found = -1;
    for (int i = 0; i < m_messageIds.count(); i++) {
        const int &messageId = m_messageIds[i];
        if (positionOf(messageId, position)) {
            found = m_messageIds[i];
            break;
        }
    }
    m_offset = position + m_paneOffset;
    if (m_offset < 0)
        m_offset = 0;
    return found;
}

void CGTmcWindowHandler::onMessages(const CTmcEventList &events, const CTmcIdList &storageIds)
{
    CHBTrace trace(&traceWindow);
    if (!m_storage) {
        trace.info(s_noStorage);
        return;
    }
    int first = -1;
    if (events.size() != m_visible.count())
        first = updateOffset();
    setWindowPane(events, first, m_offset, count());
}

void CGTmcWindowHandler::setWindow(int size, int offset, const CTmcIdList &messageIds)
{
    CHBTrace trace(&traceWindow);
    if (!m_dataHandler)
        return;
    m_messageIds = messageIds;
    m_paneOffset = offset;
    updateOffset();
    if (trace.isEnabled(TRACE_LINES)) {
        CTmcStringList lines;
        dump((CHBStringList &)lines);
        trace.info(s_dumping, position(), lines.count());
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_line, lines[i].c_str());
    }
    m_visible.clear();
    items(m_offset, size, m_visible, m_context);
    m_size = size;
    if (m_visible.count()) {
        m_dataHandler->requestMessages(m_visible, this, (int)this, 0);
    } else {
        setWindowPane(CTmcEventList(), 0, 0, 0);
    }
}

void CGTmcWindowHandler::onWindowPane()
{
    CHBTrace trace(&traceWindow);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_windowPane);
    if (m_panes.count()) {
        m_panes.remove(0, 0);
        if (m_panes.count()) {
            CTmcWindowPane &pane = m_panes[0];
            setWindow(pane.size(), pane.offset(), pane.messageIds());
        }
    }
}

void CGTmcWindowHandler::collectStorageIds(CTmcIdList &storageIds, const CTmcMessageRequest &request)
{
    int position = 0;
    positionOf(request.messageId(), position);
    CTmcMessageRequests requests;
    items(position, request.count() > MAXIMUM_STORAGE_IDS - 1 ? MAXIMUM_STORAGE_IDS : request.count(), requests, m_context);
    for (int i = 0; i < requests.count(); i++)
        storageIds.append(requests[i].messageId());
}

void CGTmcWindowHandler::onChanged(int changed)
{
    sendCount(count());
    CTmcMessageRequests current;
    if (m_isChanged) {
        m_isChanged = 0;
        CTmcMessageRequests visible;
        items(m_offset, m_size, visible, m_context);
        if (visible.count() != m_visible.count()) {
            changed = 1;
        } else {
            for (int i = 0; i < visible.count(); i++) {
                if (visible[i].messageId() != m_visible[i].messageId()) {
                    changed = 1;
                    break;
                }
                if (visible[i].storageId() != m_visible[i].storageId()) {
                    changed = 1;
                    break;
                }
            }
        }
        if (m_isDetailed) {
            CTmcMessage message;
            collect(message, current, (int)&m_eventCodes);
            current.append(message);
        }
    }
    if (changed)
        sendChanged();
    changed = 0;
    if (m_isDetailed && m_dataHandler && current.count() > 0) {
        if (current.count() == m_requested.count() && (current == m_requested) == 1) {
            for (int i = 0; i < current.count(); i++) {
                if (current[i].count() != m_requested[i].count() || current[i].messageId() != m_requested[i].messageId())
                    changed = 1;
            }
        } else {
            changed = 1;
        }
        if (changed) {
            m_requested.clear();
            m_requested = current;
            m_dataHandler->requestMessages(m_requested, this, 0, 1);
        }
    }
}

void CGTmcWindowHandler::onSetWindow(int size, int offset, const CTmcIdList &messageIds)
{
    CHBTrace trace(&traceWindow);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_setWindow, position(), size, offset);
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < messageIds.count(); i++) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_messageId, messageIds[i]);
        }
    }
    if (!m_panes.count())
        setWindow(size, offset, messageIds);
    else
        m_panes.append(CTmcWindowPane(size, offset, messageIds));
}

void CGTmcWindowHandler::onDetails(const CTmcEventList &events, const CTmcIdList &storageIds)
{
    if (!m_memory)
        return;
    CTmcWindowItems items(events.size());
    for (int i = 0; i < storageIds.count(); i++) {
        int found = 0;
        for (int j = 0; j < m_requested.count(); j++) {
            if (storageIds[i] == m_requested[j].storageId()) {
                found = j;
                break;
            }
        }
        const CTmcMessageRequest &request = m_requested[found];
        CTmcEvent &event = (CTmcEvent &)events[i];
        unsigned short country = 0;
        const int &storageId = storageIds[i];
        m_memory->readCountryCode(storageId, country);
        event.setCountryCode(country);
        CTmcIdList ids;
        collectStorageIds(ids, request);
        items.append(CTmcWindowItem(ids, (const CTmcMessageIds &)request, event));
    }
    sendDetails(items);
}
