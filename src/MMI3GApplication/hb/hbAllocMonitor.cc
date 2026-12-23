/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcmp=0x0804b44c pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#include "CHBHeap.h"

extern "C" int memcmp(const void *a, const void *b, size_t size);
extern "C" int pthread_mutex_lock(int *mutex);
extern "C" int pthread_mutex_unlock(int *mutex);

extern const char sBoundChecker[] __asm__("s_093d5964");
extern const char sCheckBegin[] __asm__("s_093d5974");
extern const char sStartTagDestroyed[] __asm__("s_093d5990");
extern const char sStartTagFormat[] __asm__("s_093d59b8");
extern const char sEndTagDestroyed[] __asm__("s_093d59f4");
extern const char sEndTagFormat[] __asm__("s_093d5a18");
extern const char sCheckFinish[] __asm__("s_093d5a54");

void hbSetThreadName(const char *name) __asm__("FUN_08080ad4");
int hbKernelTrace(unsigned short code, const char *text) __asm__("FUN_0807f7f0");
void hbLog(int module, int level, const char *format, ...) __asm__("FUN_08082e60");
void *hbAllocMonitor(void *data) __asm__("FUN_0807e0fc");

void *hbAllocMonitor(void *)
{
    hbSetThreadName(sBoundChecker);
    if (hbHeap == 0)
        return 0;
    unsigned interval = hbHeapInterval();
    if (interval <= 99)
        interval = 100;
    while (hbHeap->m_running) {
        if (hbHeap != 0 && hbHeap->m_first != 0) {
            pthread_mutex_lock(hbHeap->m_mutex);
            hbKernelTrace(17, sCheckBegin);
            for (CHBHeapBlock *block = hbHeap->m_first; block != 0; block = block->m_next) {
                int *info = &block->m_size;
                int startTag = info[1];
                volatile unsigned char *endTag = (volatile unsigned char *)info + block->m_size + 8;
                if (hbHeap->m_startTag != startTag) {
                    hbKernelTrace(17, sStartTagDestroyed);
                    hbLog(0, 1, sStartTagFormat, startTag, hbHeap->m_startTag, &startTag);
                }
                if (memcmp(&hbHeap->m_endTag, (void *)endTag, 4) != 0) {
                    hbKernelTrace(17, sEndTagDestroyed);
                    hbLog(0, 1, sEndTagFormat, endTag[0] | endTag[1] << 8 | endTag[2] << 16 | endTag[3] << 24,
                          hbHeap->m_endTag, endTag);
                }
            }
            hbKernelTrace(17, sCheckFinish);
            pthread_mutex_unlock(hbHeap->m_mutex);
        }
        hbHeap->m_semaphore.lock(interval);
    }
    return 0;
}
