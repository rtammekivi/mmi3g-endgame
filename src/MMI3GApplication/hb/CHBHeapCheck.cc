/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 pthread_join=0x0804d0a0 */
#include "CHBHeap.h"

extern "C" int pthread_join(int thread, void **result);

void stopHeapCheck() __asm__("FUN_0807e600");

enum { INTERRUPTED = 4 };

void stopHeapCheck()
{
    CHBHeap *heap = CHBHeap::instance();
    if ((hbHeapFlags() >> 3 & 1) != 0) {
        if (heap->m_thread != 0) {
            int result = 0;
            heap->m_running = result;
            heap->m_semaphore.unlock();
            do {
                result = pthread_join(heap->m_thread, 0);
            } while (result == INTERRUPTED);
            heap->m_thread = 0;
        }
        CHBHeapSemaphore &semaphore = heap->m_semaphore;
        semaphore.destroy();
        semaphore.reset();
    }
}
