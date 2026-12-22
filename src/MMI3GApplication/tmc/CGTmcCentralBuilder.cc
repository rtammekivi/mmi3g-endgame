/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -fcheck-new */
/* asmtree-syms: _ZN28CGTmcShmDevCtrlCmdCtrlClientnwEj=0x0807e738 _ZN18CGTmcWindowHandlernwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN13CTmcAllocatednwEj=0x0807e738 _ZN16CGTmcDataHandlernwEj=0x0807e738 _ZN16CGTmcDataHandlerC1EP19CGTmcCentralBuilder=0x080dd5a8 _ZN23CGTmcCentralBuilderBaseC2Ev=0x080dee40 _ZN23CGTmcCentralBuilderBaseD2Ev=0x080deedc _ZTV23CGTmcCentralBuilderBase=0x093e3c54 _ZN19CGTmcCentralBuilderC1EP16CTmcDataListenerP16CSGTmcWndCmdStubP11CPTmcConfig=0x080df690 _ZTV19CGTmcCentralBuilder=0x093e3cfc _ZN11CTmcWindowsC1Ev=0x080df284 _ZN11CTmcWindowsD1Ev=0x080df50c _ZN23CTmcWindowConfigurationC1Ev=0x080f3fc4 _ZN23CTmcWindowConfigurationD1Ev=0x080f3fde _ZN28CGTmcShmDevCtrlCmdCtrlClientC1EP16CSGTmcWndCmdStubP19CGTmcCentralBuilder=0x080e1be0 _ZN18CGTmcWindowHandlerC1ERK9CHBStringP8CTmcTaskiiP16CGTmcDataHandleriP11CPTmcConfig=0x080e08a8 */
#include "CGTmcWindowHandler.h"
#include "CHBTrace.h"

enum { TRACE_WARNING = 32, TRACE_DEBUG = 64 };

void traceNotice(CHBTrace *trace, const char *format, ...) __asm__("FUN_08079ae4");

extern const CHBTraceInfo traceBase __asm__("d_09a6c874");
extern const CHBTraceInfo traceBuilder __asm__("d_09a6c880");

extern const char s_baseCreated[] __asm__("s_093e3c84");
extern const char s_createWindow[] __asm__("s_093e3d2c");
extern const char s_created[] __asm__("s_093e3d60");
extern const char s_noFilter[] __asm__("s_093e3d78");

CGTmcCentralBuilderBase::CGTmcCentralBuilderBase()
    : m_isAttached(0), m_dataHandler(0), m_memory(0), m_task(0), m_address(0), m_length(0), m_pid(0), m_offset(0)
{
    CHBTrace trace(&traceBase);
    m_dataHandler = new CGTmcDataHandler((CGTmcCentralBuilder *)this);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_baseCreated);
}

void CGTmcCentralBuilderBase::initializeTask()
{
    if (m_task)
        m_task->memInit(m_address, m_length, m_pid, m_path, m_offset);
}

CGTmcCentralBuilder::CGTmcCentralBuilder(CTmcDataListener *listener, CSGTmcWndCmdStub *stub, CPTmcConfig *config)
    : m_config(config), m_country(0), m_state(0), m_windowCount(0)
{
    CHBTrace trace(&traceBuilder);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_created);
    if (listener)
        listener->setDataHandler(m_dataHandler);
    if (m_dataHandler)
        m_dataHandler->setConfig(m_config);
    m_client = new CGTmcShmDevCtrlCmdCtrlClient(stub, this);
}

int CGTmcCentralBuilder::createWindowHandler(const CHBString &name, int id, int size)
{
    CHBTrace trace(&traceBuilder);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_createWindow, name.c_str(), id);
    int created = 1;
    if (m_isAttached && m_task) {
        CGTmcWindowHandler *handler =
            new CGTmcWindowHandler(name, m_task, id, m_windowCount++, m_dataHandler, size, m_config);
        if (handler->initialize()) {
            handler->setSource((CTmcSource *)m_memory, id);
        } else {
            created = 0;
            delete handler;
            m_windowCount--;
        }
        m_task->setState(m_state);
    }
    return created;
}

void CGTmcCentralBuilder::setCountry(unsigned short country)
{
    if (m_dataHandler) {
        if (m_isAttached && m_country != country) {
            m_dataHandler->clear();
            delete m_task;
            m_task = 0;
        }
        m_country = country;
        if (!m_task)
            createTask(1);
    }
}

void CGTmcCentralBuilder::createTask(int refresh)
{
    CHBTrace trace(&traceBuilder);
    m_task = 0;
    m_config->createTasks(m_country, m_memory, &m_task);
    if (!m_task) {
        if (trace.isEnabled(TRACE_WARNING))
            traceNotice(&trace, s_noFilter);
        return;
    }
    setConfiguration(m_configuration);
    if (m_dataHandler)
        m_dataHandler->setTask(m_task);
    if (m_client)
        m_client->setTask(m_task);
    for (int i = 0; i < m_windows.count(); i++) {
        CTmcWindow &window = m_windows[i];
        createWindowHandler(window.name(), window.id(), window.size());
    }
    if (refresh)
        m_dataHandler->setTmcData_Refresh(1);
    initializeTask();
}
