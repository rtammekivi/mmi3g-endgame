/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
#include "CHBHeap.h"

extern "C" int memcmp(const void *a, const void *b, size_t size);
extern "C" int pthread_mutex_lock(int *mutex);
extern "C" int pthread_mutex_unlock(int *mutex);

extern const char sBoundChecker[] __asm__("s_08077074");
extern const char sCheckBegin[] __asm__("s_08077084");
extern const char sStartTagDestroyed[] __asm__("s_080770a0");
extern const char sStartTagFormat[] __asm__("s_080770c8");
extern const char sEndTagDestroyed[] __asm__("s_08077104");
extern const char sEndTagFormat[] __asm__("s_08077128");
extern const char sCheckFinish[] __asm__("s_08077164");

void hbSetThreadName(const char *name) __asm__("FUN_08057418");
int hbKernelTrace(unsigned short code, const char *text) __asm__("FUN_08056178");
void hbLog(int module, int level, const char *format, ...) __asm__("FUN_08059664");
void *hbAllocMonitor(void *data) __asm__("FUN_08054ac8");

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
