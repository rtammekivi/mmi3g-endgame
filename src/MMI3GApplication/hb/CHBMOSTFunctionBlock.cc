/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBFunctionEventC1Eittix=0x0809a89c _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBFunctionEntryC1ERKS_=0x0808ef2c */
#include "CHBMOSTFunctionBlock.h"

CHBFunctionEntry::CHBFunctionEntry(const CHBFunctionEntry &other) : m_functionId(other.m_functionId), m_function(other.m_function)
{
}

CHBMOSTDeviceProxy *CHBMOSTFunctionBlock::proxyFor(const void *address)
{
    CHBMOSTDeviceProxy *found = 0;
    for (int i = 0; i < m_proxies.count(); i++) {
        CHBMOSTDeviceProxy *proxy = m_proxies.at(i).m_proxy;
        if (proxy->accepts(address)) {
            found = proxy;
            break;
        }
    }
    return found;
}

void CHBMOSTFunctionBlock::unregisterClient(CHBEventHandler *client)
{
    for (int i = 0; i < m_functions.count(); i++)
        m_functions.at(i).m_function->unregisterClient(client);
}

void CHBMOSTFunctionBlock::registerClient(CHBEventHandler *client)
{
    for (int i = 0; i < m_functions.count(); i++)
        m_functions.at(i).m_function->registerClient(client);
}

void CHBMOSTFunctionBlock::notifyListeners(const CHBFunctionEvent *event)
{
    for (int i = m_listeners.count() - 1; i != -1; i--) {
        CHBFunctionBlockEvent *message = CHBFunctionBlockEvent::create(event);
        message->m_receiver = m_listeners.at(i);
        message->send();
    }
}

void CHBMOSTFunctionBlock::setInstanceId(unsigned char instanceId)
{
    CHBFunctionEvent event(EVENT_INSTANCE_CHANGED, instanceId | m_fblockId << 8, 0, 0, 0xffff);
    notifyListeners(&event);
    m_instanceId = instanceId;
}

void CHBMOSTFunctionBlock::setRegistered()
{
    if (m_state != BLOCK_REGISTERED) {
        CHBFunctionEvent event(EVENT_BLOCK_REGISTERED, address(), 0, 0, 0xffff);
        notifyListeners(&event);
        m_state = BLOCK_REGISTERED;
    }
}

void CHBMOSTFunctionBlock::addFunction(CHBFunctionBase *function)
{
    hbSetFunctionBlock(function, this);
    m_functions.add(hbFunctionId(function), function);
}

void CHBMOSTFunctionBlock::cancelRequests()
{
    int i;
    for (i = 0; i < m_proxies.count(); i++) {
        CHBMOSTDeviceProxy *proxy = m_proxies.proxy(i);
        if (proxy)
            proxy->cancel(0);
    }
    for (i = 0; i < methodCount(); i++) {
        CHBFunctionBase *function = method(i);
        if (function)
            function->vf3c();
    }
    for (i = 0; i < m_functions.count(); i++)
        m_functions.function(i)->vf3c();
}
