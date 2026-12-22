/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN14CHBThreadAgentC2Ev=0x08073b84 _ZN14CHBThreadAgentD2Ev=0x08073ba8 _ZN17CHBMOSTDispatcherC1ER14CHBLogDevAdminR17CHBMOSTDeviceMaps=0x0808c7ec _ZN17CHBMOSTDispatcherD1Ev=0x0808c794 _ZN14CHBLogDevAdminC1EPK14CHBMOSTDevices=0x08067070 _ZN14CHBLogDevAdminD1Ev=0x08066fdc _ZN17CHBMOSTDeviceMapsC1EPK14CHBMOSTDevices=0x080688d4 _ZN17CHBMOSTDeviceMapsD1Ev=0x08068b20 _ZTV14CHBMOSTManager=0x093d37fc _ZdlPv=0x0807e414 _ZN14CHBMOSTManagerC1Ev=0x08063b70 _ZN14CHBMOSTManagerD1Ev=0x08063c28 _ZN14CHBMOSTManagerD0Ev=0x08063cb8 _ZN16CHBMOSTAddressesC1Ev=0x08063668 _ZN16CHBMOSTAddressesD1Ev=0x080624a4 */
#include "CHBMOSTManager.h"

CHBMOSTManager::CHBMOSTManager()
    : m_dispatcher(m_logDevAdmin, m_deviceMaps), m_logDevAdmin(m_dispatcher.devices()),
      m_deviceMaps(m_dispatcher.devices())
{
    m_instances.m_devices = m_dispatcher.devices();
    m_instances.m_ids = m_dispatcher.ids();
    mostManager.set(this);
    start();
}

CHBMOSTManager::~CHBMOSTManager()
{
    mostManager.set(0);
}

void CHBMOSTManager::attach(CHBObject *object)
{
    CHBMOSTClient *client;
    if (object == 0 || (client = CHBMOSTClient::cast(object, mostClientType)) == 0) {
        hbAssertFailed(56, mostManagerFile);
        return;
    }
    client->connect();
    m_dispatcher.add(client);
}

CHBMOSTManager *CHBMOSTManager::current()
{
    if (0 == mostManager) {
        mostManager.set(static_cast<CHBMOSTManager *>(CHBThreadAgent::current()));
        if (0 == mostManager)
            hbFatal(70, mostManagerFile, notMostCapable);
    }
    return mostManager.get();
}
