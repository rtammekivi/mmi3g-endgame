/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CSDARSTmcDevLogDevCtrl=0x0940a158 _ZN22CSDARSTmcDevLogDevCtrlC1Ev=0x081b6f1c _ZN15CMostDeviceBaseC2Ev=0x080b44a4 _ZN20CSDARSTmcEventBrokerC1EP17CSDARSTunerFblock=0x081b70fc */
#include "CSDARSTmcDevLogDevCtrl.h"

class CLogDevFactory;
class CLogDevRegistry;

CLogDevFactory *logDevFactory() __asm__("FUN_08182078");
CLogDevRegistry *logDevRegistry() __asm__("FUN_08182098");
CSDARSTunerFblock *getSDARSTunerFblock(CLogDevFactory *factory, CLogDevRegistry *registry, CMostDeviceBase *handler, int instance)
    __asm__("FUN_081b6d28");
CSDARSTunerFblock *getSecondSDARSTunerFblock(int instance, CMostDeviceBase *handler, int flags) __asm__("FUN_081b6e10");

CSDARSTmcDevLogDevCtrl::CSDARSTmcDevLogDevCtrl()
    : m_first(getSDARSTunerFblock(logDevFactory(), logDevRegistry(), this, 0)), m_second(getSecondSDARSTunerFblock(200, this, 0)),
      m_broker(m_first), m_active(0), m_firstConnected(0), m_secondConnected(0), m_secondAddress(m_second->address()),
      m_firstAddress(m_first->address()), m_priority(0)
{
    m_first->addFunctionHandler((CHBEventHandler *)this);
    m_second->addFunctionHandler((CHBEventHandler *)this);
    m_first->dataChannels()->addListener(this);
    m_second->dataChannels()->addListener(this);
    m_first->m_channels.addListener(this);
    m_second->m_channels.addListener(this);
}
