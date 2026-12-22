/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN19CTmcDataServiceBaseC2Ev=0x080ef744 _ZN19CTmcDataServiceBaseD2Ev=0x080ef778 _ZN16CTmcDataRequestsC1Ev=0x080dd2b4 _ZN16CTmcDataRequestsD1Ev=0x080dd1d8 _ZN17CTmcEventCodeListC1Ei=0x080dd584 _ZN17CTmcEventCodeListD1Ev=0x080dd418 _ZN15CTmcDataRequestC1ERK19CTmcMessageRequestsP16CTmcDataListenerii=0x080dd364 _ZN15CTmcDataRequestD1Ev=0x080dd1bc _ZN16CGTmcDataHandlerC1EP19CGTmcCentralBuilder=0x080dd5a8 _ZN16CGTmcDataHandlerD1Ev=0x080dd4e0 _ZN16CGTmcDataHandlerD0Ev=0x080dd430 _ZTV16CGTmcDataHandler=0x093e3720 memcpy=0x08049910 */
#include "CGTmcDataHandler.h"
#include "CHBTrace.h"
#include "CTmcSharedMemory.h"

enum { TRACE_LINES = 8, TRACE_DEBUG = 64 };

class CTmcStorageIdUpdate {
public:
    enum { INSERT, REMOVE, UPDATE };

    int type() const __asm__("FUN_080f8418");
    int count() const __asm__("FUN_080f8428");
    int storageId(int index) const __asm__("FUN_080f8598");
};

class CTmcStorageIdUpdates {
public:
    int count() const __asm__("FUN_080f8448");
    CTmcStorageIdUpdate &operator[](int index) __asm__("FUN_080f8538");
    void updateUsecounts(CTmcSharedMemory *memory, int insert, const CHBString &path) __asm__("FUN_080f85c0");
};

class CGTmcCentralBuilder {
public:
    void attach(const int &address, const int &length, const int &pid, const CHBString &path, const int &offset)
        __asm__("FUN_080df088");
};

unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");

extern const CHBTraceInfo traceLifecycle __asm__("d_09a6c820");
extern const CHBTraceInfo traceUseCounts __asm__("d_09a6c82c");
extern const CHBTraceInfo traceTiming __asm__("d_09a6c838");
extern const CHBTraceInfo traceResponse __asm__("d_09a6c850");
extern const CHBTraceInfo traceRequest __asm__("d_09a6c85c");

extern const char s_memInit[] __asm__("s_093e3778");
extern const char s_forceUpdate[] __asm__("s_093e37c4");
extern const char s_destroyed[] __asm__("s_093e384c");
extern const char s_created[] __asm__("s_093e3860");
extern const char s_details[] __asm__("s_093e3874");
extern const char s_detailsLine[] __asm__("s_093e38a8");
extern const char s_deleted[] __asm__("s_093e38cc");
extern const char s_deletedUnknown[] __asm__("s_093e38e0");
extern const char s_dumping[] __asm__("s_093e38f8");
extern const char s_useCount[] __asm__("s_093e390c");
extern const char s_useCountUnknown[] __asm__("s_093e3918");
extern const char s_update[] __asm__("s_093e3928");
extern const char s_insertLine[] __asm__("s_093e3948");
extern const char s_deleteLine[] __asm__("s_093e3954");
extern const char s_updateLine[] __asm__("s_093e3960");
extern const char s_updatePath[] __asm__("s_093e3974");

CGTmcDataHandler::CGTmcDataHandler(CGTmcCentralBuilder *builder)
    : m_builder(builder), m_task(0), m_memory(0), m_startTime(0), m_messageCount(0), m_minimumTime(-1),
      m_maximumTime(0), m_averageTime(0), m_useCounts(0), m_eventCodes(0)
{
    CHBTrace trace(&traceLifecycle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_created);
    m_task = 0;
    m_isPending = 0;
}

CGTmcDataHandler::~CGTmcDataHandler()
{
    CHBTrace trace(&traceLifecycle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_destroyed);
    m_builder = 0;
    m_task = 0;
    m_memory = 0;
}

void CGTmcDataHandler::requestTmcData_MemInit(const int &address, const int &length, const int &pid, const CHBString &path,
                                              const int &offset)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_memInit, address, length, pid, path.c_str(), offset);
    if (m_builder)
        m_builder->attach(address, length, pid, path, offset);
}

void CGTmcDataHandler::requestTmcData_ForceUpdate()
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_forceUpdate);
    if (m_task)
        m_task->forceUpdate();
}

void CGTmcDataHandler::sendNext()
{
    if (!m_isPending && m_requests.count()) {
        m_isPending = 1;
        const CTmcDataRequest &request = m_requests[0];
        responseTmcData_Details(request.requests(), 0);
    }
}

void CGTmcDataHandler::responseTmcData_Details(const CTmcMessageRequests &requests, const int &clientId)
{
    {
        CHBTrace trace(&traceTiming);
        if (trace.isEnabled(TRACE_LINES))
            m_startTime = hbClockTime(0);
    }
    CHBTrace trace(&traceResponse);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_details, clientId, requests.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < requests.count(); i++) {
            CTmcMessageRequest request = requests[i];
            trace.info(s_detailsLine, request.storageId(), request.messageId(), request.details());
        }
    }
    CTmcDataServiceBase::responseTmcData_Details(requests, clientId);
}

void CGTmcDataHandler::updateUseCounts(CTmcStorageIdUpdates &updates)
{
    CHBTrace trace(&traceUseCounts);
    if (!m_memory)
        return;
    if (trace.isEnabled(TRACE_LINES)) {
        int i;
        for (i = 0; i < updates.count(); i++) {
            switch (updates[i].type()) {
            case CTmcStorageIdUpdate::INSERT:
                for (int j = 0; j < updates[i].count(); j++)
                    m_useCounts.insert(updates[i].storageId(j));
                break;
            case CTmcStorageIdUpdate::REMOVE:
                for (int j = 0; j < updates[i].count(); j++) {
                    int index = m_useCounts.index(updates[i].storageId(j));
                    if (index != -1) {
                        const int *useCount = (const int *)m_memory->at(m_useCounts[index]);
                        if (useCount)
                            trace.info(s_deleted, m_useCounts[index], *useCount);
                        else
                            trace.info(s_deletedUnknown, m_useCounts[index]);
                        m_useCounts.remove(index, index);
                    }
                }
                break;
            case CTmcStorageIdUpdate::UPDATE:
                if (updates[i].count() == 2) {
                    int index = m_useCounts.index(updates[i].storageId(0));
                    if (index != -1) {
                        const int *useCount = (const int *)m_memory->at(m_useCounts[index]);
                        if (useCount)
                            trace.info(s_deleted, m_useCounts[index], *useCount);
                        else
                            trace.info(s_deletedUnknown, m_useCounts[index]);
                        m_useCounts.remove(index, index);
                    }
                    m_useCounts.insert(updates[i].storageId(1));
                }
                break;
            }
        }
        trace.info(s_dumping);
        for (i = 0; i < m_useCounts.count(); i++) {
            const int *useCount = (const int *)m_memory->at(m_useCounts[i]);
            if (useCount)
                trace.info(s_useCount, m_useCounts[i], *useCount);
            else
                trace.info(s_useCountUnknown, m_useCounts[i]);
        }
    }
}

void CGTmcDataHandler::requestTmcData_Update(CTmcStorageIdUpdates &updates)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_update, updates.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < updates.count(); i++) {
            switch (updates[i].type()) {
            case CTmcStorageIdUpdate::INSERT:
                trace.info(s_insertLine, updates[i].storageId(0));
                if (updates[i].storageId(1))
                    trace.info(s_insertLine, updates[i].storageId(1));
                break;
            case CTmcStorageIdUpdate::REMOVE:
                trace.info(s_deleteLine, updates[i].storageId(0));
                if (updates[i].storageId(1))
                    trace.info(s_deleteLine, updates[i].storageId(1));
                break;
            case CTmcStorageIdUpdate::UPDATE:
                trace.info(s_updateLine, updates[i].storageId(0), updates[i].storageId(1));
                break;
            }
        }
    }
    if (m_task)
        m_task->onUpdate(updates);
    updates.updateUsecounts(m_memory, 0, s_updatePath);
    updateUseCounts(updates);
}

void CGTmcDataHandler::clear()
{
    for (int i = 0; i < m_requests.count(); i++)
        m_requests[i].cancel();
    m_requests.clear();
    m_isPending = 0;
}

void CGTmcDataHandler::requestMessages(const CTmcMessageRequests &requests, CTmcDataListener *listener, int context, int mode)
{
    m_requests.append(CTmcDataRequest(requests, listener, context, mode));
    sendNext();
}
