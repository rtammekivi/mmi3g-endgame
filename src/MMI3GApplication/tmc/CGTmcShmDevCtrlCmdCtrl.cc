/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN25CGTmcShmDevCtrlDataClientnwEj=0x0807e738 _ZN25CGTmcShmDevCtrlDataClientC1ERK9CHBStringP16CGTmcDataHandlerP16CTmcSharedMemory=0x080e2d6c _ZN15CTmcClientEntryC1ERK9CHBStringi=0x080e2094 _ZN15CTmcClientEntryD1Ev=0x080e20d4 */
#include "CGTmcShmDevCtrlCmdCtrl.h"
#include "CGTmcShmDevCtrlDataClient.h"

enum { TRACE_LINES = 8 };

extern const CHBTraceInfo traceStub __asm__("d_09a6c8a4");
extern const CHBTraceInfo traceRequest __asm__("d_09a6c8b0");

extern const char s_currentCountry[] __asm__("s_093e4360");
extern const char s_locationTables[] __asm__("s_093e441c");
extern const char s_line[] __asm__("s_093e444c");
extern const char s_responseSourceTable[] __asm__("s_093e4450");
extern const char s_requestSourceTable[] __asm__("s_093e4480");
extern const char s_registerListener[] __asm__("s_093e44ac");

void CGTmcShmDevCtrlCmdCtrl::setCurrentCountry(const CTmcCountry &country)
{
    CHBTrace trace(&traceStub);
    trace.info(s_currentCountry, tmcCountryName(country.m_code).c_str(), country.m_name.c_str());
    CSGTmcCmdCtrlStub::setCurrentCountry(country);
}

void CGTmcShmDevCtrlCmdCtrl::setTask(CTmcTask *task)
{
    m_task = task;
    for (int i = 0; i < m_clients.count(); i++) {
        CTmcClientEntry &entry = m_clients[i];
        m_task->insert(entry.hierarchy(), new CGTmcShmDevCtrlDataClient(entry.name(), m_dataHandler, m_task->memory()));
    }
}

void CGTmcShmDevCtrlCmdCtrl::setAvailableLocationTables(const CTmcLocationTables &tables)
{
    CHBTrace trace(&traceStub);
    trace.info(s_locationTables, tables.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < tables.count(); i++)
            trace.info(s_line, tables[i].toString().c_str());
    }
    CSGTmcCmdCtrlStub::setAvailableLocationTables(tables);
}

void CGTmcShmDevCtrlCmdCtrl::responseSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceStub);
    trace.info(s_responseSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    CSGTmcCmdCtrlStub::responseSetTmcSourceTable(table);
}

void CGTmcShmDevCtrlCmdCtrl::requestSetTmcSourceTable(const CTmcSourceTable &table)
{
    CHBTrace trace(&traceRequest);
    if (!m_client)
        return;
    trace.info(s_requestSourceTable, table.count());
    if (trace.isEnabled(TRACE_LINES)) {
        for (int i = 0; i < table.count(); i++)
            trace.info(s_line, table[i].toString().c_str());
    }
    m_client->requestSetTmcSourceTable(table);
}

void CGTmcShmDevCtrlCmdCtrl::requestRegisterClientListener(const CHBString &name, const int &hierarchy)
{
    CHBTrace trace(&traceRequest);
    trace.info(s_registerListener, name.c_str(), hierarchy);
    if (m_task)
        m_task->insert(hierarchy, new CGTmcShmDevCtrlDataClient(name, m_dataHandler, m_task->memory()));
    m_clients.append(CTmcClientEntry(name, hierarchy));
}
