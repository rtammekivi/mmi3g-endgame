/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[549];
    void *f2196;
    void *f2200;
};

extern long long Tts_memory __asm__("d_08180fd0");
extern int DSR_initialized __asm__("d_0817f764");

int StarRecSession_IsClosed(void *session) __asm__("FUN_080a90e6");
void StarRecSession_Close(void *session) __asm__("FUN_080a90d0");
int Srec_StopTraining(void *srec) __asm__("FUN_080b3950");
void Srec_Reset(void *srec) __asm__("FUN_080b3718");
void Srec_Free(void **handle) __asm__("FUN_080b524c");
void SearchTask_Free(void *task) __asm__("FUN_080b2090");
void SearchTask_Destroy(void **task) __asm__("FUN_080b20f8");
void Rps_Free(void **handle) __asm__("FUN_08104460");
int DsrLists_Free(struct Dsr *dsr, int all) __asm__("FUN_080abb38");
long long Tts_FreeMemory(long long memory) __asm__("FUN_080cd2d4");
int Tts_Release(long long *memory, int *block) __asm__("FUN_080cd30e");
void DsrParam_FreeMutex(void) __asm__("FUN_08105264");
void DsrParam_Lock(void) __asm__("FUN_08105284");
void DsrParam_Unlock(void) __asm__("FUN_081052a0");
void StarRecMutex_Free(void *mutex) __asm__("FUN_08105314");
void DsrF_FreeBuffers(int handle) __asm__("FUN_080abf04");

#define DSR_FREE(p) (internStarRec_PAL_free(p), (p) = 0)

void DsrF_FreeBuffers(int handle)
{
    int empty;
    int i;

    DsrParam_Lock();
    if (DSR_handles[handle]->memory != 0)
        Tts_Release(&Tts_memory, &DSR_handles[handle]->memory);
    if (StarRecSession_IsClosed(DSR_handles[handle])) {
        DSR_handles[handle]->state = DSR_handles[handle]->lastState;
        StarRecSession_Close(DSR_handles[handle]);
    }
    switch (DSR_handles[handle]->state) {
    case 3:
    case 4:
    case 11:
    case 13:
        Srec_StopTraining(DSR_handles[handle]->srec);
        SearchTask_Free(DSR_handles[handle]->search);
    case 2:
        Srec_Reset(DSR_handles[handle]->srec);
    }
    if (DSR_handles[handle]->config != 0) {
        if (DSR_handles[handle]->config->f2196 != 0)
            DSR_FREE(DSR_handles[handle]->config->f2196);
        if (DSR_handles[handle]->config->f2200 != 0)
            DSR_FREE(DSR_handles[handle]->config->f2200);
    }
    Rps_Free(&DSR_handles[handle]->param);
    DSR_FREE(DSR_handles[handle]->f1336);
    Srec_Free(&DSR_handles[handle]->srec);
    SearchTask_Destroy(&DSR_handles[handle]->search);
    DsrLists_Free(DSR_handles[handle], 1);
    if (DSR_handles[handle]->mutex != 0) {
        StarRecMutex_Free(DSR_handles[handle]->mutex);
        DSR_handles[handle]->mutex = 0;
    }
    DSR_FREE(DSR_handles[handle]->config);
    DSR_FREE(DSR_handles[handle]);
    empty = 1;
    for (i = 0; i < 64; i++) {
        if (DSR_handles[i] != 0)
            empty = 0;
    }
    if (empty)
        Tts_memory = Tts_FreeMemory(Tts_memory);
    DsrParam_Unlock();
    if (empty) {
        DsrParam_FreeMutex();
        DSR_initialized = 0;
    }
}
