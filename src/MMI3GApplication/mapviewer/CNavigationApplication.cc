/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZTV22CNavigationApplication=0x0955bdc8 _ZN22CNavigationApplicationC1Ev=0x08558614 _ZN22CNavigationApplicationD1Ev=0x085586fc _ZN22CNavigationApplicationD0Ev=0x085587a0 _ZThn20_N22CNavigationApplicationD1Ev=0x085586f0 _ZThn20_N22CNavigationApplicationD0Ev=0x08558794 _ZThn128_N22CNavigationApplicationD1Ev=0x085586e4 _ZThn128_N22CNavigationApplicationD0Ev=0x08558788 _ZThn156_N22CNavigationApplicationD1Ev=0x085586d4 _ZThn156_N22CNavigationApplicationD0Ev=0x08558778 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN14CPowerListenerC2EPKc=0x08df6444 _ZN14CPowerListenerD2Ev=0x08df64a0 _ZN24CSGPersistencyClientStubC2Ev=0x08527134 _ZN24CSGPersistencyClientStubD2Ev=0x08527160 */
#include "CNavigationApplication.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceNavigationApplication __asm__("d_09ce0250");
extern const char s_navigationApplication[] __asm__("s_0955be6c");
extern CSGPersistencyContext *persistencyContext __asm__("d_09a37a5c");

int currentThread() __asm__("FUN_0807543c");
const char *const &threadName(const int &thread) __asm__("FUN_08074a88");

static inline const char *ownThreadName()
{
    int thread = currentThread();
    return threadName(thread);
}

CNavigationApplication::CNavigationApplication()
    : CPowerListener(s_navigationApplication), m_persistency(CSGPersistency::attach(persistencyContext)),
      m_threadName(ownThreadName()), m_state(0)
{
    CHBTrace trace(&traceNavigationApplication);
}

CNavigationApplication::~CNavigationApplication()
{
    CSGPersistency::detach(persistencyContext);
}
