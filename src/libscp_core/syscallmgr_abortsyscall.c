#include "scp.h"

typedef struct CallInfo {
    void *a;
    const char *name;
} CallInfo;

typedef struct CallEntry {
    int id;
    CallInfo *info;
    int a8[2];
    int active;
} CallEntry;

typedef struct SysCallMgr {
    unsigned int count;
    int a4;
    StarRec_PAL_Mutex mutex;
    CallEntry *entries;
    void *disp;
} SysCallMgr;

int StarRec_PAL_sprintf(char *buf, const char *format, ...);
int StarRec_PAL_strcmp(const char *a, const char *b);
void *memset(void *s, int c, unsigned int n);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_FreeGCFStruct(void *gcf);
extern const char syscallEmptyText[] __attribute__((visibility("hidden")));
int SysCallMgr_CreateAbrtHeader(void *a, const char *b, int id, void **gcf);

int SysCallMgr_AbortSysCall(SysCallMgr *mgr, const char *name)
{
    int ret = 0;
    SysCallMgr *m = mgr;
    int rc;
    unsigned int i;

    if (m == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        ret = 1;
    } else {
        for (i = 0; i < m->count; i++) {
            CallEntry *e = &m->entries[i];

            if (e->active != 0 && (rc = StarRec_PAL_strcmp(e->info->name, name)) == 0) {
                char text[256];
                void *gcf;

                text[0] = syscallEmptyText[0];
                memset(text + 1, 0, 255);
                gcf = NULL;

                StarRec_PAL_sprintf(text, "SysCallMgr_AbortSysCall(), system call %s found, call ID=%d.", name, m->entries[i].id);
                CDispatcher_SendInfo2Router(m->disp, text);
                if (SysCallMgr_CreateAbrtHeader(m->entries[i].info->a, m->entries[i].info->name, m->entries[i].id, &gcf) != 0) {
                    ret = 1;
                } else if (CDispatcher_SendGCFStruct2Router(m->disp, gcf) != 0) {
                    GCFStruct_FreeGCFStruct(gcf);
                    ret = 1;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            ret = 1;
        }
    }
    return ret;
}
