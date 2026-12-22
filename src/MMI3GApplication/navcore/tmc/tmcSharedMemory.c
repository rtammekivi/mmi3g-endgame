/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 strcpy=0x08048cd0 malloc=0x0805e5e0 */
#include "tmcDataManager.h"

extern const char s_noCommand[] __asm__("s_0942d098");
extern const char s_noBss[] __asm__("s_0942d0bc");
extern const char s_noMemory[] __asm__("s_0942d0c8");
extern const char s_heap[] __asm__("s_0942d104");
extern const char s_unknown[] __asm__("s_0942d10c");
extern const char s_memory[] __asm__("s_0942d118");
extern const char s_smaller[] __asm__("s_0942d14c");
extern const char s_noParameter[] __asm__("s_0942d188");
extern const char s_notSet[] __asm__("s_0942d1ac");

typedef struct TmcReceiverState {
    int m_data[2];
    int m_state;
} TmcReceiverState;

typedef struct TmcMemoryJob {
    int m_request;
    int m_type;
    int m_process;
    char *m_memory;
    unsigned m_size;
    char m_path[256];
    unsigned m_offset;
    unsigned m_length;
} TmcMemoryJob;

enum { TMC_JOB_MEMORY = 0x1483, TMC_JOB_MEMORY_COMMAND = 0x1485 };

extern TmcReceiverState *tmcActiveReceiver __asm__("d_09874968");

const char *tmcStaticMemoryPath(int *offset) __asm__("FUN_08261ba4");
void tmcSetListShared(TmcMessageStorage *storage, int list, int shared) __asm__("FUN_08d65b30");
int tmcProcessId(void) __asm__("FUN_08e87fdc");
int tmcSetUpLists(TmcMessageStorage *storage, char *memory, unsigned size) __asm__("FUN_08d64f14");
void *malloc(unsigned size);
unsigned textLength(const char *text) __asm__("strlen");

void tmcMemoryCommand(TmcMessageStorage *const storage, const int command)
{
    TmcValueJob job;
    switch (command) {
    case 1:
        tmcReportMemoryState(storage, 3);
        break;
    case 2:
        tmcReportMemoryState(storage, 4);
        break;
    default:
        return;
    }
    memset(&job, 0, sizeof(job));
    job.m_request = 0;
    job.m_type = TMC_JOB_MEMORY_COMMAND;
    job.m_value = command;
    if (sendJob(storage->m_queue, &job, sizeof(job.m_value), 1))
        tmcTrace(&tmcTraceWarning, s_noCommand, command);
}

void tmcUseStaticMemory(TmcMessageStorage *const storage, char *memory, const unsigned used, const unsigned size,
                        unsigned *const reserved)
{
    int offset;
    const char *path;
    unsigned needed;
    *reserved = 0;
    if (tmcConfiguration.m_memoryMode != 1)
        return;
    needed = tmcConfiguration.m_memorySize;
    if (used + needed > size)
        return;
    *reserved = needed;
    if (storage->m_mode)
        return;
    if (storage->m_memory)
        return;
    storage->m_memory = memory + used;
    storage->m_size = needed;
    storage->m_path = 0;
    storage->m_offset = 0;
    storage->m_memoryName = s_noBss;
    path = tmcStaticMemoryPath(&offset);
    if (path && offset >= 0) {
        storage->m_path = path;
        storage->m_offset = offset + used;
    }
}

static __inline__ const char *nameOf(const char *const name)
{
    const char *result = s_unknown;
    if (name)
        result = name;
    return result;
}

int tmcAllocateMemory(TmcMessageStorage *const storage)
{
    if (!storage->m_mode) {
    if (!storage->m_memory) {
        if (tmcConfiguration.m_memoryMode == 3) {
            const char *const path = tmcConfiguration.m_memoryPath;
            const unsigned size = tmcConfiguration.m_memorySize;
            if (!tmcOpenMemory(storage, path, size))
                tmcTrace(&tmcTraceWarning, s_noMemory, path, size);
        }
        if (!storage->m_memory) {
            storage->m_size = tmcConfiguration.m_memorySize;
            storage->m_memory = malloc(storage->m_size);
            storage->m_path = 0;
            storage->m_offset = 0;
            storage->m_memoryName = s_heap;
        }
    }
    if (!storage->m_memory) {
        tmcReportMemoryState(storage, 5);
        return 0;
    }
    tmcReportMemoryState(storage, 1);
    tmcTrace(&tmcTraceInfo, s_memory, nameOf(storage->m_memoryName), storage->m_memory,
             storage->m_size, nameOf(storage->m_path), storage->m_offset);
    if (storage->m_size < tmcConfiguration.m_memorySize)
        tmcTrace(&tmcTraceInfo, s_smaller, storage->m_size, tmcConfiguration.m_memorySize);
    }
    return 1;
}

int tmcAnnounceMemory(TmcMessageStorage *const storage)
{
    int result = 1;
    if (storage->m_mode == 1) {
        TmcMemoryJob job;
        if (tmcActiveReceiver->m_state == 2) {
            int list;
            for (list = 0; list < 12; list++)
                tmcSetListShared(storage, list, 0);
            tmcSetListShared(storage, 0, 1);
            tmcSetListShared(storage, 4, 1);
            tmcSetListShared(storage, 5, 1);
            tmcSetListShared(storage, 6, 1);
            tmcSetListShared(storage, 7, 1);
        }
        result = tmcSetMemory(storage, storage->m_memory, storage->m_size);
        if (result == 1) {
            memset(&job, 0, sizeof(job));
            job.m_request = 0;
            job.m_type = TMC_JOB_MEMORY;
            job.m_process = tmcProcessId();
            job.m_memory = storage->m_memory;
            job.m_size = storage->m_size;
            if (storage->m_path && textLength(storage->m_path) <= 255) {
                strcpy(job.m_path, storage->m_path);
                job.m_offset = storage->m_offset;
                job.m_length = storage->m_size;
            }
            if (sendJob(storage->m_queue, &job, sizeof(job) - sizeof(TmcJob), 1)) {
                tmcTrace(&tmcTraceWarning, s_noParameter);
                result = 0;
            }
        } else {
            tmcTrace(&tmcTraceWarning, s_notSet);
        }
    }
    return result;
}

int tmcSetMemory(TmcMessageStorage *const storage, char *const memory, const unsigned size)
{
    storage->m_singleLists = 0;
    if (!storage->m_listUsed[8] || !storage->m_listUsed[9] || !storage->m_listUsed[10] || !storage->m_listUsed[11])
        storage->m_singleLists = 1;
    storage->m_shortEntries = !storage->m_listUsed[3] || !storage->m_listUsed[1];
    return tmcSetUpLists(storage, memory, size);
}
