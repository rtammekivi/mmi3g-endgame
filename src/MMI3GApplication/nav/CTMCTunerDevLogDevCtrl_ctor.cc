/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CTMCTunerDevLogDevCtrl=0x0940927c _ZN22CTMCTunerDevLogDevCtrlC1Ev=0x081b115c _ZN15CMostDeviceBaseC2Ev=0x080b44a4 _ZN20CTMCTunerEventBrokerC1EP15CTMCTunerFblock=0x081b1518 */
#include "CTMCTunerDevLogDevCtrl.h"

class CLogDevFactory;
class CLogDevRegistry;

CLogDevFactory *logDevFactory() __asm__("FUN_08182038");
CLogDevRegistry *logDevRegistry() __asm__("FUN_08182058");
CTMCTunerFblock *getTMCTunerFblock(CLogDevFactory *factory, CLogDevRegistry *registry, CMostDeviceBase *handler, int instance)
    __asm__("FUN_081b0f68");
CTMCTunerFblock *getSecondTMCTunerFblock(int instance, CMostDeviceBase *handler, int flags) __asm__("FUN_081b1050");

CTMCTunerDevLogDevCtrl::CTMCTunerDevLogDevCtrl()
    : m_first(getTMCTunerFblock(logDevFactory(), logDevRegistry(), this, 0)), m_second(getSecondTMCTunerFblock(200, this, 0)),
      m_broker(m_first), m_active(0), m_firstConnected(0), m_secondConnected(0), m_secondAddress(m_second->address()),
      m_firstAddress(m_first->address()), m_priority(0)
{
    m_first->addFunctionHandler((CHBEventHandler *)this);
    m_second->addFunctionHandler((CHBEventHandler *)this);
}
