/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CSyncDeviceClient=0x0940e5ec _ZN17CSyncDeviceClientC2EiRK17CSyncDeviceConfigi=0x081cbac4 _ZN16CMostEventClientC2Ev=0x08182f60 */
#include "CNavDeviceSourceSinkCtrl.h"

CSyncDeviceClient::CSyncDeviceClient(int id, const CSyncDeviceConfig &config, int listen)
    : m_config(&config), m_fblock(config.createFblock(id, this))
{
    if (listen)
        m_fblock->registerClient(this);
    m_fblock->property(184).registerClient(this);
    m_fblock->property(632).registerClient(this);
    m_fblock->property(1104).registerClient(this);
    m_fblock->property(1484).registerClient(this);
    m_fblock->property(1888).registerClient(this);
    m_fblock->property(2360).registerClient(this);
    m_fblock->property(2740).registerClient(this);
    m_fblock->property(3260).registerClient(this);
    m_fblock->property(3688).registerClient(this);
    m_fblock->property(4208).registerClient(this);
    m_fblock->property(4636).registerClient(this);
}
