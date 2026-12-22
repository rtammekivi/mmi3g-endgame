/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSmsItemListD1Ev=0x0895dadc _ZN12CSmsItemListC1Ev=0x0895dabc */
#include "CSmsPresCntrlActionHandler.h"

extern const CHBTraceInfo traceNamesReceived __asm__("d_09d05880");
extern const CHBTraceInfo traceDisconnectDevice __asm__("d_09d05898");
extern const CHBTraceInfo tracePrepareDevice __asm__("d_09d058a4");
extern const char sCSmsPresCntrlActionHandlerDisconnectDeviceSystemShuttingDown[] __asm__("s_096eda20");

void CSmsPresCntrlActionHandler::namesReceived(const CStringList &names)
{
    CHBTrace trace(&traceNamesReceived);
    CSmsItemList items;
    m_controller->copyNames(names, items);
    m_controller->updateLists();
    if (m_controller->connected()) {
        for (int i = 0; i < items.count(); ++i) {
            const int &storage = items[i].m_storage;
            const int &index = items[i].m_index;
            const int &status = items[i].m_status;
            const CHBString &data = items[i].m_data;
            const CHBString &name = items[i].m_name;
            m_controller->entryChanged(4, storage, index, status, data, name);
        }
    }
    m_controller->updateBusy(1);
    m_controller->updateMode(1);
}

void CSmsPresCntrlActionHandler::disconnectDevice()
{
    CHBTrace trace(&traceDisconnectDevice);
    for (int i = 0; i < m_controller->storages().count(); ++i)
        m_controller->storages()[i].m_objects.clear();
    m_controller->storages().clear();
    m_controller->clear();
    if (m_controller->isShutdown()) {
        trace.error(sCSmsPresCntrlActionHandlerDisconnectDeviceSystemShuttingDown);
        m_controller->responseShutdown(3);
        m_controller->shutdownComplete(0);
    }
    m_controller->fsm().setActive(0);
}

void CSmsPresCntrlActionHandler::prepareDevice()
{
    CHBTrace trace(&tracePrepareDevice);
    m_controller->fsm().setActive(1);
    for (int i = 0; i < m_controller->storages().count(); ++i)
        m_controller->storages()[i].m_objects.clear();
    m_controller->storages().clear();
}
