/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBEventC1Eii=0x08084800 _ZN15CHBCleanupStackC1Ev=0x08084ad8 memcpy=0x08049910 */
#include "CHBThread.h"

extern const CHBSemaphoreData emptySemaphore __asm__("d_093d5ec0");

inline int initialCount(int signalled)
{
    if (signalled != 0)
        return 1;
    return 0;
}

CHBEvent::CHBEvent(int signalled, int shared)
{
    m_data = emptySemaphore;
    create(initialCount(signalled), 1, shared);
}

void CHBCleanupStack::runAll()
{
    unsigned count = m_count;
    for (unsigned i = 0; i < count; i++) {
        top()();
        pop();
    }
}
