/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14CTmcStringListC1Ev=0x080642b0 _ZN14CTmcStringListD1Ev=0x0804d4b0 _ZN13CTmcAllocatednwEj=0x0807e738 _ZdlPv=0x0807e414 _ZN18CTmcMessageRequestC1Eiii=0x080f7fe6 _ZN19CTmcMessageRequestsC1Ev=0x080d3984 _ZN19CTmcMessageRequestsD1Ev=0x080d3768 _ZN16CTmcDataListenerD2Ev=0x080d2f20 _ZN19CGTmcCentralBuilderC1EP16CTmcDataListenerP16CSGTmcWndCmdStubP11CPTmcConfig=0x080df690 _ZN16CSGTmcWndCmdStubC2Ev=0x080ed690 _ZN16CSGTmcWndCmdStubD2Ev=0x080ed654 _ZN14CGTmcComponentC2Ev=0x08075388 _ZN14CGTmcComponentD2Ev=0x080753b4 _ZN15CGTmcShmDevCtrlC1EP11CPTmcConfig=0x080d3018 _ZN15CGTmcShmDevCtrlD0Ev=0x080d3190 _ZTV15CGTmcShmDevCtrl=0x093e2370 _ZTV16CTmcDataListener=0x093e2408 */
#include "CGTmcShmDevCtrl.h"

enum { TRACE_LINES = 8, TRACE_WARNING = 32, TRACE_DEBUG = 64, ATTRIBUTE_VALID = 2, DETAILS_MESSAGES = 0xef };

extern const CHBTraceInfo traceLifecycle __asm__("d_09a6c7c0");
extern const CHBTraceInfo traceStub __asm__("d_09a6c7cc");
extern const CHBTraceInfo traceRequest __asm__("d_09a6c7d8");

extern const char s_countryFormat[] __asm__("s_093e2424");
extern const char s_alive[] __asm__("s_093e2440");
extern const char s_registerClient[] __asm__("s_093e2460");
extern const char s_configuration[] __asm__("s_093e24a8");
extern const char s_currentCountry[] __asm__("s_093e24d4");
extern const char s_responseSourceTable[] __asm__("s_093e2598");
extern const char s_line[] __asm__("s_093e25c4");
extern const char s_requestSourceTable[] __asm__("s_093e25c8");
extern const char s_responseMessages[] __asm__("s_093e25f4");
extern const char s_messageLine[] __asm__("s_093e261c");
extern const char s_locationTables[] __asm__("s_093e2620");
extern const char s_requestDetails[] __asm__("s_093e2650");
extern const char s_id[] __asm__("s_093e2698");
extern const char s_noDataHandler[] __asm__("s_093e269c");
extern const char s_requestMessages[] __asm__("s_093e26b4");

void traceNotice(CHBTrace *trace, const char *format, ...) __asm__("FUN_08079ae4");

class CTmcStringList {
public:
    CTmcStringList();
    ~CTmcStringList();
    int count() const { return m_count; }
    const CHBString &operator[](int index) const __asm__("FUN_080643b4");

private:
    int m_count;
    int m_4[3];
};

void dumpTmcEventMessage(const CTmcEventMessage *message, CTmcStringList &lines) __asm__("FUN_080f54c4");

static inline int startIndex(int index)
{
    if (index)
        return 0;
    return 0;
}

CHBString tmcCountryName(const unsigned short &country)
{
    CHBString text;
    text.format(s_countryFormat, (signed char)(country >> 8), (signed char)country);
    return text;
}

CGTmcShmDevCtrl::CGTmcShmDevCtrl(CPTmcConfig *config) : m_builder(0), m_dataHandler(0)
{
    CHBTrace trace(&traceLifecycle);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_alive);
    m_builder = new CGTmcCentralBuilder(this, this, config);
    registerInstance();
}

CGTmcShmDevCtrl::~CGTmcShmDevCtrl()
{
    delete m_builder;
}

void CGTmcShmDevCtrl::requestRegisterWindowClient(const CHBString &name, const int &id, const int &size)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_registerClient, name.c_str(), id);
    if (m_builder) {
        m_builder->addWindow(name, id, size);
        if (m_builder->client()->attributes()->m_stateStatus == ATTRIBUTE_VALID) {
            const CTmcCmdCtrlAttributes *attributes = m_builder->client()->attributes();
            int status = attributes->m_stateStatus;
            int state = attributes->state();
            if (status == ATTRIBUTE_VALID)
                m_builder->setState(state);
        }
    }
}

void CGTmcShmDevCtrl::requestSetConfiguration(const CTmcWindowConfiguration &configuration)
{
    CHBTrace trace(&traceRequest);
    if (!m_builder)
        return;
    if (trace.isEnabled(TRACE_LINES)) {
        CHBString text;
        configuration.toString(text);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_configuration, text.c_str());
    }
    m_builder->setConfiguration(configuration);
}

void CGTmcShmDevCtrl::setCurrentCountry(unsigned short country)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_currentCountry, tmcCountryName(country).c_str());
    CSGTmcWndCmdStub::setCurrentCountry(country);
}

void CGTmcShmDevCtrl::responseSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_responseSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    CSGTmcWndCmdStub::responseSetTmcSourceTable(table);
}

void CGTmcShmDevCtrl::responseTmcMessages(const CTmcEventMessages &messages)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_responseMessages, messages.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < messages.count(); i++) {
            if (trace.isEnabled(TRACE_LINES)) {
                CTmcStringList lines;
                dumpTmcEventMessage(&messages[i], lines);
                int j = 0;
                if (startIndex(i) < lines.count()) {
                    do {
                        trace.info(s_messageLine, lines[j].c_str());
                        j++;
                    } while (j < lines.count());
                }
            } else {
                while (0) {}
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_messageLine, messages[i].toString().c_str());
            }
        }
    }
    CSGTmcWndCmdStub::responseTmcMessages(messages);
}

void CGTmcShmDevCtrl::requestSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceRequest);
    trace.info(s_requestSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    m_builder->client()->requestSetTmcSourceTable(table);
}

void CGTmcShmDevCtrl::setAvailableLocationTables(const CTmcLocationTables &tables)
{
    CHBTrace trace(&traceStub);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_locationTables, tables.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < tables.count(); i++)
            trace.info(s_line, tables[i].toString().c_str());
    }
    CSGTmcWndCmdStub::setAvailableLocationTables(tables);
}

void CGTmcShmDevCtrl::requestGetTmcMessagesDetails(const CTmcIdArray &ids, const unsigned &details)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_requestDetails, ids.count(), details);
    for (int i = 0; i < ids.count(); i++) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_id, ids[i]);
    }
    unsigned requested = details;
    unsigned flags = (requested & 1) | (requested >> 1 & 1 ? 2 : 0) | (requested >> 2 & 1 ? 4 : 0) |
                     (requested >> 3 & 1 ? 8 : 0) | (requested >> 4 & 1 ? 16 : 0) | (requested >> 5 & 1 ? 32 : 0) |
                     (requested >> 6 & 1 ? 64 : 0);
    if (m_dataHandler) {
        CTmcMessageRequests requests;
        for (int i = 0; i < ids.count(); i++)
            requests.append(CTmcMessageRequest(ids[i], 0, flags));
        m_dataHandler->requestMessages(requests, this, 0, 0);
    } else if (trace.isEnabled(TRACE_WARNING)) {
        traceNotice(&trace, s_noDataHandler);
    }
}

void CGTmcShmDevCtrl::requestGetTmcMessages(const CTmcIdArray &ids)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_requestMessages, ids.count());
    for (int i = 0; i < ids.count(); i++) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_id, ids[i]);
    }
    if (m_dataHandler) {
        CTmcMessageRequests requests;
        for (int i = 0; i < ids.count(); i++)
            requests.append(CTmcMessageRequest(ids[i], 0, DETAILS_MESSAGES));
        m_dataHandler->requestMessages(requests, this, 0, 0);
    } else if (trace.isEnabled(TRACE_WARNING)) {
        traceNotice(&trace, s_noDataHandler);
    }
}
