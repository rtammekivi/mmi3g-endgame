/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 pthread_join=0x0804d0a0 */
#include "CHBHeap.h"

struct pthread_attr_t {
    int m_0[19];
};

struct sched_param {
    int sched_priority;
    int m_4[9];
};

extern "C" int pthread_join(int thread, void **result);
int *errnoLocation() __asm__("FUN_0804acc0");
int pthread_attr_init(pthread_attr_t *attributes) __asm__("FUN_08049210");
int pthread_attr_destroy(pthread_attr_t *attributes) __asm__("FUN_08049088");
int pthread_attr_getschedparam(const pthread_attr_t *attributes, sched_param *param) __asm__("FUN_0804d164");
int pthread_attr_setschedparam(pthread_attr_t *attributes, const sched_param *param) __asm__("FUN_0804ce8c");
int pthread_attr_setinheritsched(pthread_attr_t *attributes, int inherit) __asm__("FUN_0804aa58");
int pthread_attr_setschedpolicy(pthread_attr_t *attributes, int policy) __asm__("FUN_0804caf0");
int pthread_attr_setstacksize(pthread_attr_t *attributes, unsigned size) __asm__("FUN_0804b078");
int pthread_create(int *thread, const pthread_attr_t *attributes, void *(*run)(void *), void *data)
    __asm__("FUN_0804914c");
void *checkHeap(void *data) __asm__("FUN_0807e0fc");

void startHeapCheck() __asm__("FUN_0807e4a8");
void stopHeapCheck() __asm__("FUN_0807e600");

enum { INTERRUPTED = 4 };

static inline int rejected(int error)
{
    return error != 0;
}

void startHeapCheck()
{
    CHBHeap *heap = CHBHeap::instance();
    if (hbHeapFlags() >> 3 & 1) {
        heap->m_semaphore.create(0, 1, 0);
        pthread_attr_t attributes;
        sched_param param;
        pthread_attr_init(&attributes);
        int result;
        pthread_attr_getschedparam(&attributes, &param);
        param.sched_priority = hbHeapPriority();
        bool error = false;
        if (rejected(result = pthread_attr_setschedparam(&attributes, &param)) ||
            (result = pthread_attr_setinheritsched(&attributes, 2)) != 0)
            error = true;
        bool second = false;
        if (error || (result = pthread_attr_setschedpolicy(&attributes, 2)) != 0)
            second = true;
        error = false;
        if (second || (result = pthread_attr_setstacksize(&attributes, 0x1000)) != 0)
            error = true;
        heap->m_running = 1;
        do {
            result = pthread_create(&heap->m_thread, &attributes, checkHeap, 0);
        } while (result == INTERRUPTED);
        if (error || result) {
            *errnoLocation() = result;
            heap->m_running = 0;
            heap->m_semaphore.unlock();
            heap->m_semaphore.destroy();
        }
        pthread_attr_destroy(&attributes);
        heap->m_semaphore.reset();
    }
}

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
