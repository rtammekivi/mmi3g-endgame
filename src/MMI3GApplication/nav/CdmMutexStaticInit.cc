/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SCdmMutexStorage {
    void *m_mutex;
};

extern SCdmMutexStorage cdmMutex __asm__("d_09bdeb40");
void destroyCdmMutex(SCdmMutexStorage *mutex) __asm__("FUN_08cc4900");

void staticInitCdmMutex(int initialize, int priority) __asm__("FUN_08236e74");

void staticInitCdmMutex(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        cdmMutex.m_mutex = 0;
    if (int now = priority == 0xffff && initialize == 0)
        destroyCdmMutex(&cdmMutex);
}
