/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CGNavRouteMemoryRequestsC2Ev=0x08075388 _ZN20CGNavRouteMemoryStubC2Ev=0x0817cb54 _ZTV22CGNavPersistenceClient=0x093fdb8c _ZTV20CGNavRouteMemoryImpl=0x093fda38 _ZN16CGNavRouteMemoryC1EPK22CGNavRouteMemoryConfig=0x0815ab10 _ZN20CGNavRouteMemoryImpl15setIsPersistentEi=0x08152144 _ZN20CGNavRouteMemoryImplC1EPK22CGNavRouteMemoryConfig=0x08156d2c _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN9CHBStringC1EPKc=0x08078040 _ZN20CGNavSegmentIdVectorC1Ev=0x08151a48 */
#include "CGNavRouteMemoryImpl.h"

extern const char s_093fed24[] __asm__("s_093fed24");
extern const char s_093fed28[] __asm__("s_093fed28");
const char **currentProcess() __asm__("FUN_0804d424");
CSGNavAppProxy *navProxy(const char *name) __asm__("FUN_08105b7c");

static inline const char *processName()
{
    return *currentProcess();
}

CGNavRouteMemoryImpl::CGNavRouteMemoryImpl(const CGNavRouteMemoryConfig *config)
    : m_config(config),
      m_memory(config),
      m_persistence(config->createPersistence(m_persistentRoutes, this)),
      m_icon(0),
      m_isVisible(1),
      m_title(s_093fed24),
      m_index(0),
      m_result(0),
      m_id(0),
      m_name(processName()),
      m_lastCalled(LC_UNDEFINED),
      m_deleteIfTrailNotExist(0),
      m_navDevCtrl(navProxy(s_093fed28)),
      m_isStarted(1)
{
    m_lastCalled = LC_Startup;
    setIsPersistent(0);
    start();
}
