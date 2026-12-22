/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: atexit=0x0804bfac */
#include "tmcMessageStorage.h"
#include "tmcSourceDriver.h"

int atexit(void (*function)(void));

typedef struct TmcLimits {
    int m_reserved0[29];
    int m_mode;
    int m_reserved120[22];
    int m_memory;
} TmcLimits;

extern char s_created __asm__("d_09c8fa28");
extern TmcMessageStorage s_storage __asm__("d_09c8fa30");
extern TmcMessageStorage *s_activeStorage __asm__("d_09a32bd4");
extern TmcReceiver *const activeReceiver __asm__("d_09874968");
extern TmcJobQueue tmcQueue __asm__("d_09c906c0");
extern const int s_configuration[] __asm__("d_098749ac");
extern const TmcLimits s_limits __asm__("d_0987496c");

void tmcInitialiseStorage(TmcMessageStorage *storage, int hasHidden) __asm__("FUN_08258f98");
void tmcDeleteStorage(void) __asm__("FUN_08258bc0");
void tmcInitialiseLists(TmcMessageStorage *storage, int bits) __asm__("FUN_0825c400");
void tmcInitialiseSelection(TmcSourceSelection *selection) __asm__("FUN_0825d3bc");
void tmcInitialiseEvents(TmcEventQueue *events, TmcJobQueue *queue, TmcMessageStorage *storage) __asm__("FUN_0825e768");
void tmcInitialiseTuner(void *tuner, TmcJobQueue *queue) __asm__("FUN_08268534");
TmcMessageStorage *tmcStorage(void) __asm__("FUN_08258bdc");
int tmcMemoryLimit(void) __asm__("FUN_08258cc0");

TmcMessageStorage *tmcStorage(void)
{
    int hasHidden = 1;
    if (activeReceiver->m_state == 2)
        hasHidden = 0;
    if (!s_created) {
        tmcInitialiseStorage(&s_storage, hasHidden);
        s_created = 1;
        atexit(tmcDeleteStorage);
    }
    s_activeStorage = &s_storage;
    return &s_storage;
}

int tmcMemoryLimit(void)
{
    if (s_limits.m_mode == 1)
        return s_limits.m_memory;
    return 0;
}

void tmcInitialiseStorage(TmcMessageStorage *storage, int hasHidden)
{
    tmcInitialiseLists(storage, hasHidden ? 16 : 4);
    storage->m_reserved56 = 0;
    storage->m_mode = 0;
    storage->m_queue = &tmcQueue;
    storage->m_memory = 0;
    storage->m_size = 0;
    storage->m_path = 0;
    storage->m_offset = 0;
    storage->m_memoryName = 0;
    tmcInitialiseSelection(&storage->m_sources);
    storage->m_tablesSent = 0;
    storage->m_tablesVersion = 0;
    storage->m_language = 0;
    storage->m_routeId = 0;
    tmcInitialiseEvents(&storage->m_events, storage->m_queue, storage);
    storage->m_update.m_nextId = 0;
    storage->m_update.m_idsWrapped = 0;
    storage->m_update.m_changed = 0;
    storage->m_update.m_hasHidden = hasHidden;
    storage->m_update.m_sendTime = 0;
    storage->m_update.m_sentCount = 0;
    tmcInitialiseTuner(storage->m_reserved596, storage->m_queue);
    storage->m_changedSources = 0;
    storage->m_delayTime = 0;
}
