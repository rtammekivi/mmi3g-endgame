/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBMOSTMessageRouter.h"

class CHBMOSTConfiguration;

CHBMOSTConfiguration *mostConfiguration() __asm__("FUN_0855666c");
CHBEventHandlerList &eventHandlers(CHBMOSTConfiguration *configuration) __asm__("FUN_0808d77e");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbThreadId() __asm__("FUN_08083014");
extern const char routerFile[] __asm__("s_093d7364");

static inline int isEither(unsigned control, unsigned first, unsigned second)
{
    return control == first || control == second;
}

static inline int isTransferError(unsigned control)
{
    return control == 1 || control == 2 || control == 4 || isEither(control, 3, 18) || isEither(control, 19, 17) ||
           isEither(control, 16, 33) || isEither(control, 34, 35) || isEither(control, 36, 39) || isEither(control, 40, 41);
}

void CHBMOSTMessageRouter::onMessage(const CHBMOSTMessage &message)
{
    bool failed = false;
    const CHBMOSTEventData &data = message.m_data;
    unsigned control = data.m_transferControl;
    if (isTransferError(control))
        failed = true;
    unsigned char operation = message.m_data.m_header.operation();
    CHBEventHandlerList &handlers = eventHandlers(mostConfiguration());
    if (!failed) {
        if (operation > 8) {
            m_clients->onMessage(message);
            for (int i = 0; i < handlers.count(); i++) {
                CHBEventHandler *handler = handlers.at(i);
                if (handler)
                    hbDispatchMOSTError(handler, message);
            }
        } else {
            m_providers->onMessage(message);
        }
    } else {
        if (operation > 8) {
            m_providers->onMessage(message);
        } else {
            m_clients->onMessage(message);
            if (handlers.count() > 0) {
                int i = 0;
                do {
                    CHBEventHandler *handler = handlers.at(i);
                    if (handler)
                        hbDispatchMOSTError(handler, message);
                    i++;
                } while (i < handlers.count());
            }
        }
    }
}

void CHBMOSTMessageRouter::updateRegistry()
{
    int i = 0;
    int j = 0;
    m_added.clear();
    m_removed.clear();
    while (m_registry.count() > i && m_newRegistry->count() > j) {
        if (m_registry.at(i).m_fblockKey == m_newRegistry->at(j).m_fblockKey) {
            i++;
            j++;
            continue;
        }
        bool added = m_registry.at(i).m_fblockKey > m_newRegistry->at(j).m_fblockKey;
        if (added)
            m_added.append(m_newRegistry->at(j++));
        else
            m_removed.append(m_registry.at(i++));
    }
    while (m_newRegistry->count() > j)
        m_added.append(m_newRegistry->at(j++));
    while (m_registry.count() > i)
        m_removed.append(m_registry.at(i++));
    m_clients->update(m_added, m_removed);
    m_providers->update(m_added, m_removed);
}

void CHBMOSTMessageRouter::onBrokerMessage(const CHBMOSTBrokerMessage &message)
{
    if (message.m_type == 514) {
        if (message.m_id == 0xc0000000) {
            m_brokerState = m_broker->m_registryState;
            if (m_brokerState != 2) {
                hbAssertFailed(66, routerFile);
            } else {
                updateRegistry();
                m_registry = *m_newRegistry;
            }
        } else if (message.m_id == 0xc0000001) {
            m_brokerState = m_broker->m_instanceState;
            const CHBMOSTInstanceChange &change = m_broker->m_attributes.m_instanceNotice.m_change;
            if (m_brokerState != 2) {
                hbAssertFailed(76, routerFile);
            } else if (change.m_address.m_deviceId == 0 && hbThreadId() == change.m_address.m_contextId) {
                if (m_providers->changeInstance(change.m_address.m_fblockKey, change.m_instance))
                    m_broker->instanceChanged(change.m_address, change.m_instance);
            }
        } else if (message.m_id == 0xc0000006) {
            m_brokerState = m_broker->m_powerState;
            if (m_brokerState != 2)
                hbAssertFailed(92, routerFile);
        }
    }
}
