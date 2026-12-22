/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN12CHBLogDevKeyC1ERKtRKP13CHBLogDevBase=0x08065ab0 _ZN12CHBLogDevKeyD1Ev=0x08065ac6 */
#include "CHBLogDevAdmin.h"

void CHBLogDevRegistry::update()
{
    m_receivers.clear();
    for (int i = m_logDevs.count(); i-- > 0;) {
        CHBLogDevBase *device = m_logDevs.addressAt(i).m_device;
        if (device && (device->isConnected() || device->address() == 0xffff || mostConfiguration()->vf64()))
            m_receivers.insert(CHBLogDevKey(device->address(), device));
    }
    for (int i = m_localDevs.count(); i-- > 0;) {
        CHBLogDevBase *device = m_localDevs.at(i).m_device;
        if (device && (device->isConnected() || device->address() == 0xffff || mostConfiguration()->vf64()))
            m_receivers.insert(CHBLogDevKey(device->address(), device));
    }
    for (int i = m_pendingDevs.count(); i-- > 0;) {
        CHBLogDevBase *device = m_pendingDevs.at(i).m_device;
        if (device && (device->isConnected() || device->address() == 0xffff))
            m_receivers.insert(CHBLogDevKey(device->address(), device));
    }
}
