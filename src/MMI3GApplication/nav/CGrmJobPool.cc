/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CNavSemaphore.h"

struct SGrmJobSlot {
    int m_job;
    int m_used;
};

class CGrmJobPool {
public:
    SGrmJobSlot *acquire() __asm__("FUN_0820ba8c");
    void release(SGrmJobSlot *slot) __asm__("FUN_0820bb44");

private:
    enum { NumberOfSlots = 4 };

    SGrmJobSlot m_slots[NumberOfSlots];
    CNavSemaphore m_semaphore;
};

void CGrmJobPool::release(SGrmJobSlot *slot)
{
    if (m_semaphore.enter()) {
        for (int i = 0; i < NumberOfSlots; i++) {
            if (m_slots[i].m_used && slot == &m_slots[i]) {
                m_slots[i].m_used = 0;
                break;
            }
        }
        m_semaphore.leave();
    }
}

SGrmJobSlot *CGrmJobPool::acquire()
{
    SGrmJobSlot *slot = 0;
    if (__builtin_expect(m_semaphore.enter(), 1)) {
        for (int i = 0; i < NumberOfSlots; i++) {
            if (!m_slots[i].m_used) {
                m_slots[i].m_used = 1;
                slot = &m_slots[i];
                break;
            }
        }
        m_semaphore.leave();
    }
    return slot;
}
