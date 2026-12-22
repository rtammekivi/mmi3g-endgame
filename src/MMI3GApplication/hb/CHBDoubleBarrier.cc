/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: atomic_sub_value=0x0804aac8 atomic_add=0x0804992c */
#include "CHBDoubleBarrier.h"

extern "C" unsigned atomic_sub_value(volatile unsigned *location, unsigned value);
extern "C" void atomic_add(volatile unsigned *location, unsigned value);

inline int isShared(volatile unsigned &count)
{
    return atomic_sub_value(&count, 1) != 1;
}

void CHBDoubleBarrier::wait()
{
    Gate *gate = m_gates;
    if (m_active)
        gate++;
    if (gate && gate->total > 1) {
        if (!isShared(gate->missing)) {
            swap();
            gate->missing = gate->total;
            for (unsigned i = 1; i < gate->total; i++)
                gate->semaphore.post();
        } else {
            gate->semaphore.wait(-1);
        }
    }
}

void CHBDoubleBarrier::releaseAll()
{
    Gate *gate = m_gates;
    if (m_active)
        gate++;
    swap();
    if (gate) {
        while (gate->missing < gate->total) {
            atomic_add(&gate->missing, 1);
            gate->semaphore.post();
        }
    }
}
